# Annuaire Etudiant Intelligent en C

**Module C avancé** — DUT IDSD 1ère année, EST Essaouira  
**Encadrant :** Pr. Elmahdi Erraji

## Compilation

```bash
make
```

## Exécution

```bash
./annuaire <flag> [options]
```

## Tableau de correspondance des flags

| Capacité imposée   | Flag(s) choisi(s)                                                     |
|--------------------|-----------------------------------------------------------------------|
| Aide               | `-aide`                                                               |
| Fichier d'entrée   | `-import <fichier.csv>`                                               |
| Fichier de sortie  | `-export <fichier.csv>`                                               |
| Action             | `-ajouter` / `-afficher` / `-supprimer` / `-rechercher` / `-modifier` / `-trier` |
| Données étudiant   | Saisies interactivement via stdin après le flag                       |
| Recherche          | Champ demandé interactivement : `CNE`, `nom`, `partielle`            |
| Tri                | Critère passé en argument : `-trier alpha` ou `-trier moyenne`        |

## Comportement des erreurs

- Flag inconnu → message sur `stderr` + aide + code retour 1  
- Argument manquant → message sur `stderr` + code retour 1  
- Fichier introuvable → `perror` sur `stderr`  
- Action incohérente → refus + code retour 1  

## Organisation

```
annuaire/
├── main.c        # Point d'entrée, gestion des flags CLI
├── student.h     # Structure etudiant
├── student.c     # CRUD + validations
├── sort.c        # Bubble Sort (alpha) + Selection Sort (moyenne)
├── io.c          # Lecture/écriture CSV
├── fonction.h    # Déclarations de toutes les fonctions
├── Makefile
├── tests/
│   ├── sample.csv
│   └── commands.txt
└── output/
```

## 10 commandes de test CLI

Voir `tests/commands.txt`.
