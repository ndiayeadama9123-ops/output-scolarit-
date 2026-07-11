#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ETUDIANTS 1000
#define MAX_NOTES 10
#define CAPACITE_INITIALE 10

typedef struct {
    int jour;
    int mois;
    int annee;
} Date;

typedef struct {
    int idInscription;
    char filiere[50];
    char anneeUniversitaire[50];
} Inscription;

typedef struct {
    int idEtudiant;
    char nom[50];
    char prenom[50];
    int age;
    float moyenne;
    Date dateNaissance;
    Inscription *inscription;
    float notes[MAX_NOTES];
    int nbNotes;
} Etudiant;

/* ========================================================= */
/*                  FONCTIONS ETUDIANT                       */
/* ========================================================= */

Etudiant creerEtudiant(
    int id,
    const char *nom,
    const char *prenom,
    int age,
    float moyenne,
    Date dateNaissance,
    Inscription *inscription
) {
    Etudiant e;

    e.idEtudiant = id;

    strcpy(e.nom, nom);
    strcpy(e.prenom, prenom);

    e.age = age;
    e.moyenne = moyenne;
    e.dateNaissance = dateNaissance;
    e.inscription = inscription;

    e.nbNotes = 0;

    for (int i = 0; i < MAX_NOTES; i++) {
        e.notes[i] = 0.0f;
    }

    return e;
}

void afficherUnEtudiant(Etudiant e) {
    printf("ID : %d\n", e.idEtudiant);
    printf("Nom : %s\n", e.nom);
    printf("Prenom : %s\n", e.prenom);
    printf("Age : %d\n", e.age);
    printf("Moyenne : %.2f\n", e.moyenne);

    printf("Date de naissance : %02d/%02d/%04d\n",
           e.dateNaissance.jour,
           e.dateNaissance.mois,
           e.dateNaissance.annee);

    if (e.inscription != NULL) {
        printf("Filiere : %s\n", e.inscription->filiere);
        printf("Annee universitaire : %s\n", e.inscription->anneeUniversitaire);
    }

    printf("-----------------------------\n");
}

int ajouterNote(Etudiant *e, float note) {
    if (e == NULL) {
        return 0;
    }

    if (e->nbNotes >= MAX_NOTES) {
        return 0;
    }

    e->notes[e->nbNotes] = note;
    e->nbNotes++;

    return 1;
}
/* ========================================================= */
/*          TABLEAU DYNAMIQUE DE POINTEURS                   */
/* ========================================================= */

Etudiant **tableauDynamique = NULL;
int capacite = 0;
int nbEtudiantsDyn = 0;

int initialiserTableauDynamique(void) {
    capacite = CAPACITE_INITIALE;
    nbEtudiantsDyn = 0;

    tableauDynamique = malloc(capacite * sizeof(Etudiant *));

    if (tableauDynamique == NULL) {
        printf("Erreur d'allocation memoire.\n");
        return 0;
    }

    return 1;
}

int agrandirTableauDynamique(void) {
printf("\n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");
printf("                AGRANDIR TABLEAU                    \n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");


    int nouvelleCapacite = capacite * 2;

    Etudiant **tmp = realloc(tableauDynamique, nouvelleCapacite * sizeof(Etudiant *));

    if (tmp == NULL) {
        printf("Erreur realloc.\n");
        return 0;
    }

    tableauDynamique = tmp;
    capacite = nouvelleCapacite;

    return 1;
}

int ajouterEtudiantDynamique(Etudiant *e) {

printf("\n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");
printf("                AJOUT ETUDIANT                      \n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");

    if (e == NULL) {
        return 0;
    }

    if (nbEtudiantsDyn == capacite) {
        if (!agrandirTableauDynamique()) {
            return 0;
        }
    }

    tableauDynamique[nbEtudiantsDyn] = e;
    nbEtudiantsDyn++;

    return 1;
}

Etudiant *rechercherEtudiantDynamique(int id) {

printf("\n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");
printf("                RECHERCHE ETUDIANT                  \n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");

    for (int i = 0; i < nbEtudiantsDyn; i++) {
        if (tableauDynamique[i]->idEtudiant == id) {
            return tableauDynamique[i];
        }
    }

    return NULL;
}

int supprimerEtudiantDynamique(int id) {
    int pos = -1;

    for (int i = 0; i < nbEtudiantsDyn; i++) {
        if (tableauDynamique[i]->idEtudiant == id) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("Etudiant introuvable dans le tableau dynamique.\n");
        return 0;
    }

    for (int i = pos; i < nbEtudiantsDyn - 1; i++) {
        tableauDynamique[i] = tableauDynamique[i + 1];
    }

    nbEtudiantsDyn--;

    return 1;
}

void afficherEtudiantsDynamique(void) {
    if (nbEtudiantsDyn == 0) {
        printf("Aucun etudiant dans le tableau dynamique.\n");
        return;
    }

    for (int i = 0; i < nbEtudiantsDyn; i++) {
        afficherUnEtudiant(*tableauDynamique[i]);
    }
}

void trierDynamiqueParMoyenne(void) {
printf("\n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");
printf("                TRIER DYNAMIQUE                     \n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");

    Etudiant *temp;

    for (int i = 0; i < nbEtudiantsDyn - 1; i++) {
        for (int j = i + 1; j < nbEtudiantsDyn; j++) {
            if (tableauDynamique[i]->moyenne > tableauDynamique[j]->moyenne) {
                temp = tableauDynamique[i];
                tableauDynamique[i] = tableauDynamique[j];
                tableauDynamique[j] = temp;
            }
        }
    }
}

float moyenneGeneraleDynamique(void) {
    float somme = 0.0f;

    if (nbEtudiantsDyn == 0) {
        return 0.0f;
    }

    for (int i = 0; i < nbEtudiantsDyn; i++) {
        somme += tableauDynamique[i]->moyenne;
    }

    return somme / nbEtudiantsDyn;
}

float moyenneMaxDynamique(void) {
    if (nbEtudiantsDyn == 0) {
        return 0.0f;
    }

    float max = tableauDynamique[0]->moyenne;

    for (int i = 1; i < nbEtudiantsDyn; i++) {
        if (tableauDynamique[i]->moyenne > max) {
            max = tableauDynamique[i]->moyenne;
        }
    }

    return max;
}

float moyenneMinDynamique(void) {
    if (nbEtudiantsDyn == 0) {
        return 0.0f;
    }

    float min = tableauDynamique[0]->moyenne;

    for (int i = 1; i < nbEtudiantsDyn; i++) {
        if (tableauDynamique[i]->moyenne < min) {
            min = tableauDynamique[i]->moyenne;
        }
    }

    return min;
}