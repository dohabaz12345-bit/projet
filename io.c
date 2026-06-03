#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"


void export_fichier(etudiant *tab, size_t n, const char *nom_fichier) {
    FILE *f = fopen(nom_fichier, "w");
    if (f == NULL) {
        perror("erreur d'ouverture");
        return;
    }
    if (n == 0) {
        printf("le tableau est vide\n");
        fclose(f);
        return;
    }

    fprintf(f, "nom,prenom,cne,filiere,email,moyenne\n");
    for (size_t i = 0; i < n; i++) {
        if (fprintf(f, "%s,%s,%s,%s,%s,%.2f\n",
                    tab[i].nom, tab[i].prenom, tab[i].cne,
                    tab[i].filiere, tab[i].email, tab[i].moyenne) < 0) {
            perror("erreur d'ecriture sur le fichier");
        }
    }
    if (fclose(f) == EOF) {   
        perror("erreur de fermeture");
    }
}


void import_fichier(etudiant **tab, size_t *n, const char *nom_fichier) {
    FILE *f = fopen(nom_fichier, "r");
    if (f == NULL) {
        fprintf(stderr, "erreur : impossible d'ouvrir '%s'\n", nom_fichier);
        return;
    }
    char ligne[300];
    int premiere_ligne = 1;

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        if (premiere_ligne) { 
            premiere_ligne = 0;
             continue; 
            }
        ligne[strcspn(ligne, "\n")] = '\0';
        if (strlen(ligne) == 0) continue;

        etudiant *tmp = realloc(*tab, (*n + 1) * sizeof(etudiant));
        if (tmp == NULL) { 
            perror("erreur allocation");
             break;
             }
        *tab = tmp;
        etudiant *e = &(*tab)[*n];

       
        char *tok = strtok(ligne, ",");
        if (tok) strncpy(e->nom,     tok, sizeof(e->nom)     - 1);
        tok = strtok(NULL, ",");
        if (tok) strncpy(e->prenom,  tok, sizeof(e->prenom)  - 1);
        tok = strtok(NULL, ",");
        if (tok) strncpy(e->cne,     tok, sizeof(e->cne)     - 1);
        tok = strtok(NULL, ",");
        if (tok) strncpy(e->filiere, tok, sizeof(e->filiere) - 1); /* corrige: fillier */
        tok = strtok(NULL, ",");
        if (tok) strncpy(e->email,   tok, sizeof(e->email)   - 1);
        tok = strtok(NULL, ",");
        if (tok) e->moyenne = (float)atof(tok);

        (*n)++;
    }
    fclose(f);
}
