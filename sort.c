#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "student.h"


void trie_alpha(etudiant *tab, size_t n) {
    if (n < 2) return;
    etudiant aux;
    for (size_t i = 0; i < n - 1; i++) {
        for (size_t j = 0; j < n - i - 1; j++) {
            if (strcasecmp(tab[j].nom, tab[j+1].nom) > 0) {
                aux      = tab[j+1];
                tab[j+1] = tab[j];
                tab[j]   = aux;
            }
        }
    }
}


void trie_moyenne(etudiant *tab, size_t n) {
    if (n < 2) return;
    size_t index_max;   
    size_t i, j;
    etudiant aux;
    for (i = 0; i < n - 1; i++) {
        index_max = i;
        for (j = i + 1; j < n; j++) { 
            if (tab[j].moyenne > tab[index_max].moyenne) {
                index_max = j;
            }
        }
        /* corrige: swap entre tab[i] et tab[index_max] */
        if (index_max != i) {
            aux            = tab[i];
            tab[i]         = tab[index_max];
            tab[index_max] = aux;
        }
    }
}
