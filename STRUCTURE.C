#include <stdio.h>    pour printf, scanf
#include <string.h>   pour strcpy, strcmp, strncmp, strlen

#define MAX_ETUDIANTS 100

/* ===================== STRUCTURES ===================== */

typedef struct {
    int jour;
    int mois;
    int annee;
} Date;

typedef struct {
    int idNote;
    float valeur;
    Date dateEval;
} Note;

typedef struct {
    int idInscription;
    char filiere[40];
    int anneeUniversitaire;
} Inscription;

typedef struct {
    int idEtudiant;
    char nom[40];
    char prenom[50];
    int age;
    float moyenne;
    Date dateNaissance;
    Inscription inscription;
} Etudiant;
/* ===================== SAISIE (commune aux 3 structures) ===================== */

Etudiant creerEtudiant() {
    Etudiant e;

    printf("\n===== Creation d'un etudiant =====\n");

    printf("ID : ");
    scanf("%d", &e.idEtudiant);

    printf("Nom : ");
    scanf("%s", e.nom);

    printf("Prenom : ");
    scanf("%s", e.prenom);

    printf("Age : ");
    scanf("%d", &e.age);

    printf("Moyenne : ");
    scanf("%f", &e.moyenne);

    printf("Date de naissance (jour mois annee) : ");
    scanf("%d %d %d",
          &e.dateNaissance.jour,
          &e.dateNaissance.mois,
          &e.dateNaissance.annee);

    printf("ID Inscription : ");
    scanf("%d", &e.inscription.idInscription);

    printf("Filiere : ");
    scanf("%s", e.inscription.filiere);

    printf("Annee universitaire : ");
    scanf("%d", &e.inscription.anneeUniversitaire);

    return e;
}
