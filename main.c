#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"
#include "fonction.h"
#include <strings.h>

#define FICHIER_DEFAULT "etudiants.csv"   

void afficher_aide() {
    printf("--------------------------------\n");
    printf("Usage: ./annuaire <flag> [options]\n");
    printf("\n");
    printf("Flags disponibles:\n");
    printf("  -ajouter                                Ajouter un etudiant\n");
    printf("  -afficher                               Afficher tous les etudiants\n");
    printf("  -supprimer                              Supprimer un etudiant par CNE\n");
    printf("  -afficher_etd <nbr des etudiants>        Afficher un  etudiant\n");
    printf("  -rechercher                             Rechercher un etudiant\n");
    printf("  -modifier                               Modifier les infos d'un etudiant\n");
    printf("  -trier alpha                            Trier par ordre alphabetique\n");
    printf("  -trier moyenne                          Trier par moyenne decroissante\n");
    printf("  -export <fichier>                       Exporter la liste vers un fichier CSV\n");
    printf("  -import <fichier>                       Importer une liste depuis un fichier CSV\n");
    printf("  -aide                                   Afficher cette aide\n");
    printf("------------------------------------\n");
    printf("\nTableau des flags:\n");
    printf("  Aide           : -aide\n");
    printf("  Fichier entree : -import <fichier>\n");
    printf("  Fichier sortie : -export <fichier>\n");
    printf("  Action         : -ajouter/-afficher/-supprimer/-rechercher/-modifier/-trier\n");
    printf("  Donnees        : saisies interactivement\n");
    printf("  Recherche      : champ demande interactivement (CNE/nom/partielle)\n");
    printf("  Tri            : critere en argument (alpha ou moyenne)\n");
    printf("------------------------------------\n");
}

int main(int argc, char *argv[]) {

    etudiant *tab = NULL;
    size_t n = 0;
    size_t nbr;

    if (argc < 2) {
        fprintf(stderr, "erreur : aucun flag fourni\n"); 
        afficher_aide();
        return 1;
    }

    
    if (strcasecmp(argv[1], "-import") != 0 && strcasecmp(argv[1], "-aide") != 0) {
        import_fichier(&tab, &n, FICHIER_DEFAULT);
    }

    if (strcasecmp(argv[1], "-ajouter") == 0) {
        tab = ajouter(tab, &n);
        export_fichier(tab, n, FICHIER_DEFAULT); 

    } else if (strcasecmp(argv[1], "-afficher") == 0) {
        if (n == 0) {
            printf("La liste est vide.\n");
        } else {
            afficher(tab, n);
        }
    } else if (strcasecmp(argv[1], "-afficher_etd") == 0 ) {
        if ( n == 0){
           printf("la liste est vide \n");
        }
       if(argc < 3){
            fprintf(stderr,"Erreur : valeur manquante apres -afficher_etd \n");
            afficher_aide();
       }else{
           nbr = atoi(argv[2]);
           afficher_etd(tab, n, nbr);
       }
        } else if (strcasecmp(argv[1], "-supprimer") == 0) {
        if (n == 0) {
            printf("La liste est vide.\n");
        } else {
            supprimer(tab, &n);
            export_fichier(tab, n, FICHIER_DEFAULT); 
        }

    } else if (strcasecmp(argv[1], "-rechercher") == 0) {
        if (n == 0) {
            printf("La liste est vide.\n");
        } else {
            rechercher(tab, n);
        }

    } else if (strcasecmp(argv[1], "-modifier") == 0) {
        if (n == 0) {
            printf("La liste est vide.\n");
        } else {
            modifier(tab, n);
            export_fichier(tab, n, FICHIER_DEFAULT); 
        }

    } else if (strcasecmp(argv[1], "-trier") == 0) {
        if (argc < 3) {
            fprintf(stderr, "erreur : precisez alpha ou moyenne\n"); 
            afficher_aide();
            free(tab);
            return 1;
        }
        if (n == 0) {
            printf("La liste est vide.\n");
        } else if (strcasecmp(argv[2], "alpha") == 0) {
            trie_alpha(tab, n);
            printf("Liste triee alphabetiquement.\n");
            afficher(tab, n);
        } else if (strcasecmp(argv[2], "moyenne") == 0) {
            trie_moyenne(tab, n);
            printf("Liste triee par moyenne.\n");
            afficher(tab, n);
        } else {
            fprintf(stderr, "Option de tri inconnue: '%s'. Utilisez 'alpha' ou 'moyenne'.\n", argv[2]);
            free(tab);
            return 1;
        }

    } else if (strcasecmp(argv[1], "-export") == 0) {
        if (argc < 3) {
            fprintf(stderr, "erreur : precisez un nom de fichier: -export <fichier.csv>\n");
            free(tab);
            return 1;
        }
        export_fichier(tab, n, argv[2]);
        printf("Liste exportee vers '%s'.\n", argv[2]);

    } else if (strcasecmp(argv[1], "-import") == 0) {
        if (argc < 3) {
            fprintf(stderr, "erreur : precisez un nom de fichier: -import <fichier.csv>\n");
            free(tab);
            return 1;
        }
        import_fichier(&tab, &n, argv[2]);
        printf("Import termine. %zu etudiant(s) charge(s).\n", n);
        afficher(tab, n);

    } else if (strcasecmp(argv[1], "-aide") == 0) {
        afficher_aide();

    } else {
        fprintf(stderr, "Flag inconnu: '%s'\n", argv[1]); 
        afficher_aide();
        free(tab);
        return 1;
    }

    free(tab);
    return 0;
}
