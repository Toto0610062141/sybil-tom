/* arret.c — canal d'arrêt UCI pour les moteurs TOM.
 *
 * Un fil lecteur possède l'entrée standard : il lit les lignes et les met
 * en file. Le programme principal consomme les lignes depuis la file
 * (arret_ligne_suivante / arret_ligne_octet) au lieu de lire stdin lui-même.
 * Une ligne « stop » ou « quit » lève en plus un drapeau que la recherche
 * consulte à intervalles réguliers (arret_stop_demande) : la recherche
 * peut alors s'interrompre proprement et rendre son meilleur coup.
 * « ponderhit » lève un drapeau DISTINCT (arret_ponderhit_demande) : en
 * mode ponder, il ne doit pas arrêter la recherche mais la convertir en
 * recherche normale (correctif protocole du 2e tri d'audits, 1er janv.
 * 2027 ; avant, ponderhit levait le drapeau d'arrêt comme stop).
 * La fin du flux (EOF) lève aussi le drapeau d'arrêt.
 *
 * Fonctions appelées depuis TOM via la FFI (module arret.tom) ; seuls des
 * entiers traversent la frontière. Aucune dépendance hors libc/pthread.
 */
#define _GNU_SOURCE
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARRET_MAXL 256
#define ARRET_TAMPON 8192

static pthread_mutex_t arret_verrou = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t arret_cond = PTHREAD_COND_INITIALIZER;
static char *arret_file[ARRET_MAXL];
static int arret_tete = 0;
static int arret_nb = 0;
static int arret_drapeau_stop = 0;
static int arret_drapeau_ponderhit = 0;
static int arret_flux_fini = 0;
static int arret_installe = 0;
static char arret_tampon[ARRET_TAMPON];
static long arret_tampon_len = -1;

static int commence_par(const char *l, const char *mot) {
    size_t n = strlen(mot);
    if (strncmp(l, mot, n) != 0) return 0;
    return l[n] == '\0' || l[n] == ' ' || l[n] == '\t' || l[n] == '\r';
}

static void *arret_lecteur(void *inutile) {
    (void)inutile;
    char *ligne = NULL;
    size_t cap = 0;
    ssize_t n;
    while ((n = getline(&ligne, &cap, stdin)) >= 0) {
        while (n > 0 && (ligne[n - 1] == '\n' || ligne[n - 1] == '\r')) ligne[--n] = '\0';
        char *copie = (char *)malloc((size_t)n + 1);
        if (!copie) continue;
        memcpy(copie, ligne, (size_t)n + 1);
        pthread_mutex_lock(&arret_verrou);
        if (commence_par(copie, "go")) {
            arret_drapeau_stop = 0;
            arret_drapeau_ponderhit = 0;
        }
        int fin = commence_par(copie, "quit");
        if (commence_par(copie, "stop") || commence_par(copie, "quit"))
            arret_drapeau_stop = 1;
        if (commence_par(copie, "ponderhit"))
            arret_drapeau_ponderhit = 1;
        if (arret_nb < ARRET_MAXL) {
            arret_file[(arret_tete + arret_nb) % ARRET_MAXL] = copie;
            arret_nb++;
        } else {
            free(copie);
        }
        pthread_cond_broadcast(&arret_cond);
        pthread_mutex_unlock(&arret_verrou);
        if (fin) break;
    }
    free(ligne);
    pthread_mutex_lock(&arret_verrou);
    arret_flux_fini = 1;
    arret_drapeau_stop = 1;
    pthread_cond_broadcast(&arret_cond);
    pthread_mutex_unlock(&arret_verrou);
    return NULL;
}

long arret_installer(void) {
    pthread_mutex_lock(&arret_verrou);
    if (!arret_installe) {
        pthread_t fil;
        arret_installe = 1;
        if (pthread_create(&fil, NULL, arret_lecteur, NULL) == 0)
            pthread_detach(fil);
    }
    pthread_mutex_unlock(&arret_verrou);
    return 0;
}

long arret_reinitialiser(void) {
    return 0; /* le drapeau est baisse par le fil lecteur a la lecture de "go" */
}

long arret_stop_demande(void) {
    /* La recherche appelle cette fonction régulièrement : on en profite
     * pour vider la sortie standard (les lignes info/bestmove partent
     * aussitôt). Le vidage avant lecture était autrefois assuré par la
     * lecture bloquante du moteur d'exécution TOM, que ce canal remplace. */
    fflush(stdout);
    pthread_mutex_lock(&arret_verrou);
    long v = arret_drapeau_stop;
    pthread_mutex_unlock(&arret_verrou);
    return v;
}

long arret_ponderhit_demande(void) {
    pthread_mutex_lock(&arret_verrou);
    long v = arret_drapeau_ponderhit;
    pthread_mutex_unlock(&arret_verrou);
    return v;
}

/* Bloque jusqu'à la prochaine ligne ; rend sa longueur, ou -1 si le flux
 * est terminé et la file vide. La ligne est copiée dans le tampon interne,
 * lisible par arret_ligne_octet. */
long arret_ligne_suivante(void) {
    fflush(stdout);
    pthread_mutex_lock(&arret_verrou);
    while (arret_nb == 0 && !arret_flux_fini)
        pthread_cond_wait(&arret_cond, &arret_verrou);
    if (arret_nb == 0) {
        arret_tampon_len = -1;
        pthread_mutex_unlock(&arret_verrou);
        return -1;
    }
    char *l = arret_file[arret_tete];
    arret_tete = (arret_tete + 1) % ARRET_MAXL;
    arret_nb--;
    pthread_mutex_unlock(&arret_verrou);
    size_t n = strlen(l);
    if (n >= ARRET_TAMPON) n = ARRET_TAMPON - 1;
    memcpy(arret_tampon, l, n);
    arret_tampon[n] = '\0';
    arret_tampon_len = (long)n;
    free(l);
    return (long)n;
}

long arret_ligne_octet(long i) {
    if (i < 0 || i >= arret_tampon_len) return -1;
    return (long)(unsigned char)arret_tampon[i];
}
