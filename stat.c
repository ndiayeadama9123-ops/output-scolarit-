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
/*              TABLEAU STATIQUE DE STRUCTURES               */
/* ========================================================= */

Etudiant tableauEtudiants[MAX_ETUDIANTS];
int nbEtudiants = 0;


int ajouterEtudiant(Etudiant e) {

printf("\n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");
printf("             AJOUT ETUDIANT                         \n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");

    if (nbEtudiants >= MAX_ETUDIANTS) {
        printf("Erreur : tableau plein.\n");
        return 0;
    }

    tableauEtudiants[nbEtudiants] = e;
    nbEtudiants++;
    clock_t debut, fin;

debut = clock();

/* opération */

fin = clock();
double temps = (double)(fin - debut) / CLOCKS_PER_SEC;
printf("Temps = %f secondes\n", temps);

    return 1;
    

}

int rechercherEtudiant(int id) {

    printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");
printf("                RECHERCHE ETUDIANT                  \n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");


    for (int i = 0; i < nbEtudiants; i++) {
        if (tableauEtudiants[i].idEtudiant == id) {
            return i;
        }
    }
    clock_t debut, fin;

debut = clock();

/* opération */

fin = clock();

double temps = (double)(fin - debut) / CLOCKS_PER_SEC;
printf("Temps = %f secondes\n", temps);


    return -1;
    
}
 


int supprimerEtudiant(int id) {
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");
printf("                 SUPPRIMER ETUDIANT                 \n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");

    int pos = rechercherEtudiant(id);

    if (pos == -1) {
        printf("Etudiant introuvable.\n");
        return 0;
    }

    for (int i = pos; i < nbEtudiants - 1; i++) {
        tableauEtudiants[i] = tableauEtudiants[i + 1];
    }

    nbEtudiants--;
clock_t debut, fin;

debut = clock();

/* opération */

fin = clock();

    return 1;
    
double temps = (double)(fin - debut) / CLOCKS_PER_SEC;
printf("Temps = %f secondes\n", temps);

}

void afficherEtudiants(void) {
    if (nbEtudiants == 0) {
        printf("Aucun etudiant dans le tableau statique.\n");
        return;
    }

    for (int i = 0; i < nbEtudiants; i++) {
        afficherUnEtudiant(tableauEtudiants[i]);
    }
}


void trierParMoyenne(void) {

printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");
printf("                TRIE PAR MOYENNE                    \n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");

    Etudiant temp;

    for (int i = 0; i < nbEtudiants - 1; i++) {
        for (int j = i + 1; j < nbEtudiants; j++) {
            if (tableauEtudiants[i].moyenne > tableauEtudiants[j].moyenne) {
                temp = tableauEtudiants[i];
                tableauEtudiants[i] = tableauEtudiants[j];
                tableauEtudiants[j] = temp;
            }
        }
    }
}

float moyenneGenerale(void) {
    float somme = 0.0f;

    if (nbEtudiants == 0) {
        return 0.0f;
    }

    for (int i = 0; i < nbEtudiants; i++) {
        somme += tableauEtudiants[i].moyenne;
    }

    return somme / nbEtudiants;
}

float moyenneMax(void) {
    if (nbEtudiants == 0) {
        return 0.0f;
    }

    float max = tableauEtudiants[0].moyenne;

    for (int i = 1; i < nbEtudiants; i++) {
        if (tableauEtudiants[i].moyenne > max) {
            max = tableauEtudiants[i].moyenne;
        }
    }

    return max;
}

float moyenneMin(void) {
    if (nbEtudiants == 0) {
        return 0.0f;
    }

    float min = tableauEtudiants[0].moyenne;

    for (int i = 1; i < nbEtudiants; i++) {
        if (tableauEtudiants[i].moyenne < min) {
            min = tableauEtudiants[i].moyenne;
        }
    }

    return min;
}
