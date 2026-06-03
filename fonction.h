#ifndef fonction_h
#define fonction_h
#include "student.h"
#include <stdio.h>
#include <stdlib.h>

etudiant* ajouter(etudiant *tab, size_t *n);
void afficher(etudiant *tab, size_t n);
void afficher_un(etudiant *tab, size_t i);   
void rechercher(etudiant *tab, size_t n);
void supprimer(etudiant *tab, size_t *n);
void modifier(etudiant *tab, size_t n);
void trie_moyenne(etudiant *tab, size_t n);
void trie_alpha(etudiant *tab, size_t n);
void export_fichier(etudiant *tab, size_t n, const char *nom_fichier);
void import_fichier(etudiant **tab, size_t *n, const char *nom_fichier);
void afficher_etd(etudiant *tab,size_t n , size_t i);

#endif
