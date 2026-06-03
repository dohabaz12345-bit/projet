#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>              
#include "student.h"


etudiant* ajouter(etudiant *tab, size_t *n) {

    etudiant *tmp = realloc(tab, (*n + 1) * sizeof(etudiant));
    if (tmp == NULL) {
        fprintf(stderr, "erreur d'allocation\n");   
        return tab;
    }
    tab = tmp;

    do {
        printf("entrer le nom de l'etudiant:\n");
        fgets(tab[*n].nom, sizeof(tab[*n].nom), stdin);
        tab[*n].nom[strcspn(tab[*n].nom, "\n")] = '\0';
    } while (strlen(tab[*n].nom) < 2);

    
    do {
        printf("entrer le prenom de l'etudiant:\n");
        fgets(tab[*n].prenom, sizeof(tab[*n].prenom), stdin);
        tab[*n].prenom[strcspn(tab[*n].prenom, "\n")] = '\0';
    } while (strlen(tab[*n].prenom) < 2);

    
    int doublon;
    do {
        doublon = 0;
        printf("entrer le cne de l'etudiant:\n");
        fgets(tab[*n].cne, sizeof(tab[*n].cne), stdin);
        tab[*n].cne[strcspn(tab[*n].cne, "\n")] = '\0';
        if (strlen(tab[*n].cne) == 0) {
            printf("le CNE ne peut pas etre vide\n");
            doublon = 1;
            continue;
        }
        for (size_t i = 0; i < *n; i++) {
            if (strcasecmp(tab[*n].cne, tab[i].cne) == 0) {
                printf("le cne que tu as ecrite est deja existant\n");
                doublon = 1;
                break;
            }
        }
    } while (doublon);

    
    do {
        printf("entrer la filiere de l'etudiant:\n");
        fgets(tab[*n].filiere, sizeof(tab[*n].filiere), stdin);
        tab[*n].filiere[strcspn(tab[*n].filiere, "\n")] = '\0';
    } while (strlen(tab[*n].filiere) < 2);

   
    do {
        printf("entrer l'email de l'etudiant:\n");
        fgets(tab[*n].email, sizeof(tab[*n].email), stdin);
        tab[*n].email[strcspn(tab[*n].email, "\n")] = '\0';
        if (strchr(tab[*n].email, '@') == NULL)
            printf("email invalide : le caractere @ est obligatoire\n");
    } while (strchr(tab[*n].email, '@') == NULL);


    do {
        char _buf[32];
        printf("entrer la moyenne de l'etudiant:\n");
        fgets(_buf, sizeof(_buf), stdin);
        tab[*n].moyenne = (float)atof(_buf);
        if (tab[*n].moyenne < 0 || tab[*n].moyenne > 20)
            printf("moyenne invalide : doit etre entre 0 et 20\n");
    } while (tab[*n].moyenne < 0 || tab[*n].moyenne > 20);

    (*n)++;
    return tab;
}


void afficher(etudiant *tab, size_t n) {
    printf("------affichage du tableau------\n");
    for (size_t i = 0; i < n; i++) {
        printf("nom : %s\n",      tab[i].nom);
        printf("prenom : %s\n",   tab[i].prenom);
        printf("CNE: %s\n",       tab[i].cne);
        printf("filiere : %s\n",  tab[i].filiere);  
        printf("email : %s\n",    tab[i].email);
        printf("moyenne : %.2f\n",tab[i].moyenne);
        printf("------------------------------\n");
    }
}


void afficher_un(etudiant *tab, size_t i) {
    printf("nom : %s\n",      tab[i].nom);
    printf("prenom : %s\n",   tab[i].prenom);
    printf("CNE: %s\n",       tab[i].cne);
    printf("filiere : %s\n",  tab[i].filiere);
    printf("email : %s\n",    tab[i].email);
    printf("moyenne : %.2f\n",tab[i].moyenne);
    printf("------------------------------\n");
}
void afficher_etd(etudiant *tab,size_t n, size_t i) {
    if (i< n){
      i = n;
    }
    for(size_t j = 0;j<i;j++){ 
    printf("nom : %s\n",      tab[i].nom);
    printf("prenom : %s\n",   tab[i].prenom);
    printf("CNE: %s\n",       tab[i].cne);
    printf("filiere : %s\n",  tab[i].filiere);
    printf("email : %s\n",    tab[i].email);
    printf("moyenne : %.2f\n",tab[i].moyenne);
    printf("------------------------------\n");
    }
}

void rechercher(etudiant *tab, size_t n) {
    char cne[20];
    char nom[31];
    char prenom[31];
    char maniere[20];
    int trouve = 0;

    printf("De quelle maniere dois-tu faire la recherche (CNE / nom / partielle):\n");
    fgets(maniere, sizeof(maniere), stdin);
    maniere[strcspn(maniere, "\n")] = '\0';

    if (strcasecmp(maniere, "CNE") == 0) {
        printf("entrer le cne de l'etudiant:\n");
        fgets(cne, sizeof(cne), stdin);
        cne[strcspn(cne, "\n")] = '\0';
        for (size_t i = 0; i < n; i++) {
            if (strcasecmp(cne, tab[i].cne) == 0) {
                afficher_un(tab, i);    
                trouve = 1;
            }
        }
        if (trouve == 0)
            printf("Aucun etudiant n'est defini par ce CNE\n");

    } else if (strcasecmp(maniere, "nom") == 0) {
        printf("entrer le nom de l'etudiant:\n");
        fgets(nom, sizeof(nom), stdin);
        nom[strcspn(nom, "\n")] = '\0';
        for (size_t i = 0; i < n; i++) {
            if (strcasecmp(nom, tab[i].nom) == 0) {
                afficher_un(tab, i);    
                trouve = 1;
            }
        }
        if (trouve == 0)
            printf("Aucun etudiant n'est defini par ce nom\n");

    } else if (strcasecmp(maniere, "partielle") == 0) {
        
        char motcle[50];
        printf("entrer la sous-chaine a chercher:\n");
        fgets(motcle, sizeof(motcle), stdin);
        motcle[strcspn(motcle, "\n")] = '\0';
        for (size_t i = 0; i < n; i++) {
           
            if (strcasestr(tab[i].nom,    motcle) != NULL ||
                strcasestr(tab[i].prenom, motcle) != NULL) {
                afficher_un(tab, i);
                trouve = 1;
            }
        }
        if (trouve == 0)
            printf("Aucun etudiant ne correspond a cette sous-chaine\n");

    } else if (strcasecmp(maniere, "nom_complet") == 0 ||
               strcasecmp(maniere, "nom_prenom")  == 0) {
        printf("entrer le nom:\n");
        fgets(nom, sizeof(nom), stdin);
        nom[strcspn(nom, "\n")] = '\0';
        printf("entrer le prenom:\n");
        fgets(prenom, sizeof(prenom), stdin);
        prenom[strcspn(prenom, "\n")] = '\0';
        for (size_t i = 0; i < n; i++) {
  
            if (strcasecmp(prenom, tab[i].prenom) == 0 &&
                strcasecmp(nom,    tab[i].nom)    == 0) {
                afficher_un(tab, i);
                trouve = 1;
            }
        }
        if (trouve == 0)
            printf("Aucun etudiant n'est defini par ce nom et prenom\n");

    } else {
        printf("Il n'y a aucune maniere de faire qui porte ce nom\n");
    }
}


void supprimer(etudiant *tab, size_t *n) {
    char cne[20];
    int trouve = 0;
    printf("Entrez le CNE de l'etudiant dont vous voulez supprimer les informations\n");
    if(fgets(cne, sizeof(cne), stdin)==NULL){
        fprintf(stderr,"ereur de lecture");
    }
    cne[strcspn(cne, "\n")] = '\0';
    for (size_t i = 0; i < *n; i++) {
        if (strcasecmp(cne, tab[i].cne) == 0) {
            trouve = 1;
            for (size_t j = i; j < *n - 1; j++) {
                tab[j] = tab[j + 1];
            }
            (*n)--;
            i--;   
        }
    }
    if (trouve == 0)
        printf("Aucun etudiant n'est defini par ce CNE\n");
    else
        printf("etudiant supprime avec succes\n");
}


void modifier(etudiant *tab, size_t n) {
    char champ[20];
    char cne[20];
    int trouve = 0;

    printf("Qu'est-ce que tu veux modifier (nom/prenom/cne/filiere/email/moyenne):\n");
    fgets(champ, sizeof(champ), stdin);
    champ[strcspn(champ, "\n")] = '\0';

    if (strcasecmp(champ, "nom") == 0) {
        trouve = 0;
        printf("de quel etudiant ? entrer le cne de l'etudiant:\n");
        fgets(cne, sizeof(cne), stdin);
        cne[strcspn(cne, "\n")] = '\0';
        for (size_t i = 0; i < n; i++) {
            if (strcmp(cne, tab[i].cne) == 0) {
                printf("entrer le nouveau nom:\n");
                fgets(tab[i].nom, sizeof(tab[i].nom), stdin);
                tab[i].nom[strcspn(tab[i].nom, "\n")] = '\0';
                trouve = 1;
            }
        }
        if (trouve == 0) printf("Aucun cne n'est defini par ce nom\n");

    } else if (strcasecmp(champ, "prenom") == 0) {
        trouve = 0;
        printf("de quel etudiant ? (entrer le cne de l'etudiant):\n");
        fgets(cne, sizeof(cne), stdin);
        cne[strcspn(cne, "\n")] = '\0';
        for (size_t i = 0; i < n; i++) {
            if (strcmp(cne, tab[i].cne) == 0) {
                printf("entrer le nouveau prenom:\n");
                fgets(tab[i].prenom, sizeof(tab[i].prenom), stdin);
                tab[i].prenom[strcspn(tab[i].prenom, "\n")] = '\0';
                trouve = 1;
            }
        }
        if (trouve == 0) printf("Aucun cne n'est defini par ce nom\n");

    } else if (strcasecmp(champ, "cne") == 0) {
        trouve = 0;
        printf("de quel etudiant ? (entrer le cne de l'etudiant):\n");
        fgets(cne, sizeof(cne), stdin);
        cne[strcspn(cne, "\n")] = '\0';
        for (size_t i = 0; i < n; i++) {
            if (strcmp(cne, tab[i].cne) == 0) {
                printf("entrer le nouveau CNE:\n");
                fgets(tab[i].cne, sizeof(tab[i].cne), stdin);
                tab[i].cne[strcspn(tab[i].cne, "\n")] = '\0';
                trouve = 1;
            }
        }
        if (trouve == 0) printf("Aucun cne n'est defini par ce nom\n");

    } else if (strcasecmp(champ, "filiere") == 0) {
        trouve = 0;
        printf("de quel etudiant ? (entrer le cne de l'etudiant):\n");
        fgets(cne, sizeof(cne), stdin);
        cne[strcspn(cne, "\n")] = '\0';
        for (size_t i = 0; i < n; i++) {
            if (strcmp(cne, tab[i].cne) == 0) {
                printf("entrer la nouvelle filiere:\n");
                fgets(tab[i].filiere, sizeof(tab[i].filiere), stdin);
                tab[i].filiere[strcspn(tab[i].filiere, "\n")] = '\0'; /* corrige: fillier -> filiere */
                trouve = 1;
            }
        }
        if (trouve == 0) printf("Aucun cne n'est defini par ce nom\n");

    } else if (strcasecmp(champ, "email") == 0) {
        trouve = 0;
        printf("de quel etudiant ? (entrer le cne de l'etudiant):\n");
        fgets(cne, sizeof(cne), stdin);
        cne[strcspn(cne, "\n")] = '\0';
        for (size_t i = 0; i < n; i++) {
            if (strcmp(cne, tab[i].cne) == 0) {
                
                do {
                    printf("entrer le nouvel email:\n");
                    fgets(tab[i].email, sizeof(tab[i].email), stdin);
                    tab[i].email[strcspn(tab[i].email, "\n")] = '\0';
                    if (strchr(tab[i].email, '@') == NULL)
                        printf("email invalide : le caractere @ est obligatoire\n");
                } while (strchr(tab[i].email, '@') == NULL);
                trouve = 1;
            }
        }
        if (trouve == 0) printf("Aucun cne n'est defini par ce nom\n");

    } else if (strcasecmp(champ, "moyenne") == 0) {
        trouve = 0;
        printf("de quel etudiant ? (entrer le cne de l'etudiant):\n");
        fgets(cne, sizeof(cne), stdin);
        cne[strcspn(cne, "\n")] = '\0';
        for (size_t i = 0; i < n; i++) {
            if (strcmp(cne, tab[i].cne) == 0) {
              
                do {
                    char _buf[32];
                    printf("entrer la nouvelle moyenne:\n");
                    fgets(_buf, sizeof(_buf), stdin);
                    tab[i].moyenne = (float)atof(_buf);
                    if (tab[i].moyenne < 0 || tab[i].moyenne > 20)
                        printf("moyenne invalide : doit etre entre 0 et 20\n");
                } while (tab[i].moyenne < 0 || tab[i].moyenne > 20);
                trouve = 1;
            }
        }
        if (trouve == 0) printf("Aucun cne n'est defini par ce nom\n");

    } else {
        printf("Aucun champ existant de ce type\n");
    }
}
