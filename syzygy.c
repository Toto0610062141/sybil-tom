/* syzygy.c — compagnon Syzygy pour SYBIL TOM (Fathom, MIT — voir
 * LICENSE-fathom.txt ; sources tbprobe.c/tbchess.c de Ronald de Man,
 * portage Fathom de Jon Dart).
 *
 * Marche 1 : sondage a la racine seulement. tb_probe_root n'est pas
 * thread-safe : il n'est appele que depuis le fil principal, une fois
 * par recherche, quand la position tient dans les tables.
 *
 * Le chemin des tables arrive octet par octet depuis TOM (meme patron
 * que les lignes d'arret.c) : aucun passage de chaine par la FFI.
 */
#include <stdint.h>
#include <string.h>
#include "tbconfig.h" /* inclus d'abord : tbprobe.h le demande en <...> */
#include "tbprobe.h"

static char chemin[4096];
static long chemin_len = 0;
static int prets = 0;
static unsigned racine_result = 0; /* TB_RESULT brut du dernier sondage */

long syzygy_chemin_debut(void) {
    chemin_len = 0;
    chemin[0] = '\0';
    return 0;
}

long syzygy_chemin_octet(long b) {
    if (chemin_len < 4095) {
        chemin[chemin_len++] = (char)b;
        chemin[chemin_len] = '\0';
    }
    return 0;
}

/* Ouvre les tables du chemin courant. Renvoie le nombre maximal de
 * pieces couvert (TB_LARGEST), 0 si l'ouverture a echoue. */
long syzygy_ouvrir(void) {
    prets = tb_init(chemin) ? 1 : 0;
    return prets ? (long)TB_LARGEST : 0;
}

long syzygy_actif(void) {
    return prets ? (long)TB_LARGEST : 0;
}

/* Sondage racine. Les plans de bits sont au format Fathom (a1 = bit 0).
 * Renvoie le WDL du camp au trait (0 perte, 1 perte sauvee par la regle
 * des 50 coups, 2 nulle, 3 gain maudit, 4 gain) ou -1 si le sondage ne
 * s'applique pas (tables absentes, droits de roque, position terminale
 * mat/pat — la recherche ordinaire s'en charge). Le coup conseille est
 * conserve pour les accesseurs ci-dessous. */
long syzygy_racine(long w, long b, long k, long q, long r, long f, long c,
                   long p, long regle50, long roques, long ep, long trait) {
    if (!prets)
        return -1;
    unsigned res = tb_probe_root((uint64_t)w, (uint64_t)b, (uint64_t)k,
                                 (uint64_t)q, (uint64_t)r, (uint64_t)f,
                                 (uint64_t)c, (uint64_t)p,
                                 (unsigned)regle50, (unsigned)roques,
                                 (unsigned)ep, trait != 0, NULL);
    if (res == TB_RESULT_FAILED)
        return -1;
    /* Les sentinelles mat/pat portent un coup nul (dep == arr) : aucun
     * coup legal ne fait dep == arr, on les ecarte de la meme facon. */
    if (TB_GET_FROM(res) == TB_GET_TO(res))
        return -1;
    racine_result = res;
    return (long)TB_GET_WDL(res);
}

long syzygy_coup_dep(void)   { return (long)TB_GET_FROM(racine_result); }
long syzygy_coup_arr(void)   { return (long)TB_GET_TO(racine_result); }
long syzygy_coup_promo(void) { return (long)TB_GET_PROMOTES(racine_result); }
long syzygy_coup_dtz(void)   { return (long)TB_GET_DTZ(racine_result); }
