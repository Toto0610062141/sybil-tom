/* Réseau embarqué : le moteur lit toujours la copie incluse dans le binaire.
 * Aucun fichier à côté n'est nécessaire (moteur importé seul dans une appli).
 * Branché à l'édition de liens par --wrap=fopen ; aucune source TOM modifiée. */
#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#define INCLURE(nom, fichier) \
  __asm__(".section .rodata\n.balign 16\n" #nom ":\n.incbin \"" fichier "\"\n" #nom "_fin:\n.byte 0\n.previous\n"); \
  extern const char nom[], nom##_fin[];
INCLURE(reseau_tom, "reseau_tom.bin")
#ifdef AVEC_NNUE_TXT
INCLURE(nnue_txt, "nnue_sybil.txt")
#endif
FILE *__real_fopen(const char *, const char *);
FILE *__wrap_fopen(const char *c, const char *m) {
  if (m[0] == 'r') {
    if (!strcmp(c, "reseau_tom.bin")) return fmemopen((void *)reseau_tom, (size_t)(reseau_tom_fin - reseau_tom), "rb");
#ifdef AVEC_NNUE_TXT
    if (!strcmp(c, "nnue_sybil.txt")) return fmemopen((void *)nnue_txt, (size_t)(nnue_txt_fin - nnue_txt), "rb");
#endif
  }
  return __real_fopen(c, m);
}
