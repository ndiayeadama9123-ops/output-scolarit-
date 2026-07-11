#include <stdio.h>    // pour printf, scanf
#include <string.h>   // pour strcpy, strcmp, strncmp, strlen
#include<time.h>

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

/* ===================== TABLEAU STATIQUE (donnees globales) ===================== */

Etudiant classe[MAX_ETUDIANTS];  // tableau fixe
int nb_etudiants = 0;            // compteur

/* ===================== SAISIE ===================== */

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

/* ===================== AJOUT ===================== */

void ajouterEtudiant() {
    if (nb_etudiants >= MAX_ETUDIANTS) {
        printf("Tableau statique plein !\n");
        return;
    }

    classe[nb_etudiants] = creerEtudiant();
    nb_etudiants++;

    printf("Etudiant ajoute avec succes.\n");
}

/* ===================== AFFICHAGE ===================== */

void afficherEtudiants() {

    if (nb_etudiants == 0) {
        printf("\nAucun etudiant enregistre.\n");
        return;
    }

    printf("\n===== Liste des etudiants =====\n");

    for (int i = 0; i < nb_etudiants; i++) {

        printf("\nEtudiant %d\n", i + 1);
        printf("ID : %d\n", classe[i].idEtudiant);
        printf("Nom : %s\n", classe[i].nom);
        printf("Prenom : %s\n", classe[i].prenom);
        printf("Age : %d\n", classe[i].age);
        printf("Moyenne : %.2f\n", classe[i].moyenne);

        printf("Date naissance : %02d/%02d/%04d\n",
               classe[i].dateNaissance.jour,
               classe[i].dateNaissance.mois,
               classe[i].dateNaissance.annee);

        printf("ID Inscription : %d\n", classe[i].inscription.idInscription);
        printf("Filiere : %s\n", classe[i].inscription.filiere);
        printf("Annee universitaire : %d\n", classe[i].inscription.anneeUniversitaire);
        //mesure temps

clock_t debut, fin;

debut = clock();

/* opération */

fin = clock();

double temps = (double)(fin - debut) / CLOCKS_PER_SEC;
printf("Temps = %f secondes\n", temps);

    }
}

/* ===================== RECHERCHE PAR ID ===================== */

void rechercherParId(int id) {
    for (int i = 0; i < nb_etudiants; i++) {
        if (classe[i].idEtudiant == id) {
            printf("\nEtudiant trouve :\n");
            printf("%d %s %s %.2f\n",
                   classe[i].idEtudiant, classe[i].nom,
                   classe[i].prenom, classe[i].moyenne);
            return;
        }
    }
    printf("Etudiant introuvable.\n");
    //mesure temps

clock_t debut, fin;

debut = clock();

/* opération */

fin = clock();

double temps = (double)(fin - debut) / CLOCKS_PER_SEC;
printf("Temps = %f secondes\n", temps);

}

/* ===================== RECHERCHE PAR INTERVALLE DE MOYENNE ===================== */

void rechercherParIntervalle(float min, float max) {
    int trouve = 0;

    printf("\nEtudiants ayant une moyenne entre %.2f et %.2f\n", min, max);

    for (int i = 0; i < nb_etudiants; i++) {
        if (classe[i].moyenne >= min && classe[i].moyenne <= max) {
            printf("%d %s %s %.2f\n",
                   classe[i].idEtudiant, classe[i].nom,
                   classe[i].prenom, classe[i].moyenne);
            trouve = 1;
        }
    }

    if (!trouve)
        printf("Aucun etudiant trouve.\n");
    //mesure temps

clock_t debut, fin;

debut = clock();

/* opération */

fin = clock();

double temps = (double)(fin - debut) / CLOCKS_PER_SEC;
printf("Temps = %f secondes\n", temps);

}

/* ===================== RECHERCHE PAR PREFIXE DU NOM ===================== */

void rechercherParPrefixe(char prefixe[]) {
    int trouve = 0;
    int longueur = strlen(prefixe);

    printf("\nResultat :\n");

    for (int i = 0; i < nb_etudiants; i++) {
        if (strncmp(classe[i].nom, prefixe, longueur) == 0) {
            printf("%d %s %s %.2f\n",
                   classe[i].idEtudiant, classe[i].nom,
                   classe[i].prenom, classe[i].moyenne);
            trouve = 1;
        }
    }

    if (!trouve)
        printf("Aucun etudiant trouve.\n");
    //mesure temps

clock_t debut, fin;

debut = clock();

/* opération */

fin = clock();

double temps = (double)(fin - debut) / CLOCKS_PER_SEC;
printf("Temps = %f secondes\n", temps);

}

/* ===================== TRI PAR MOYENNE (bulle) ===================== */

void trierParMoyenne() {
    Etudiant temp;

    for (int i = 0; i < nb_etudiants - 1; i++) {
        for (int j = i + 1; j < nb_etudiants; j++) {
            if (classe[i].moyenne > classe[j].moyenne) {
                temp = classe[i];
                classe[i] = classe[j];
                classe[j] = temp;
            }
        }
    }

    printf("Tri effectue avec succes.\n");
    //mesure temps

clock_t debut, fin;

debut = clock();

/* opération */

fin = clock();

double temps = (double)(fin - debut) / CLOCKS_PER_SEC;
printf("Temps = %f secondes\n", temps);

}

/* ===================== SUPPRESSION PAR ID ===================== */

void supprimerEtudiant(int id) {
    int trouve = 0;

    for (int i = 0; i < nb_etudiants; i++) {
        if (classe[i].idEtudiant == id) {
            trouve = 1;

            for (int j = i; j < nb_etudiants - 1; j++) {
                classe[j] = classe[j + 1];
            }

            nb_etudiants--;
            printf("Etudiant supprime avec succes.\n");
            break;
        }
    }

    if (!trouve)
        printf("Etudiant introuvable.\n");
    //mesure temps

clock_t debut, fin;

debut = clock();

/* opération */

fin = clock();

double temps = (double)(fin - debut) / CLOCKS_PER_SEC;
printf("Temps = %f secondes\n", temps);

}

/* ===================== MAIN ===================== */

int main()
{
    int choix, id;
    float min, max;
    char prefixe[40];

    do
    {
        printf("\n===== TABLEAU STATIQUE =====\n");
        printf("1. Ajouter un etudiant\n");
        printf("2. Afficher les etudiants\n");
        printf("3. Rechercher par ID\n");
        printf("4. Rechercher par intervalle de moyenne\n");
        printf("5. Rechercher par prefixe\n");
        printf("6. Supprimer un etudiant\n");
        printf("7. Trier par moyenne\n");
        printf("0. Quitter\n");
        printf("Choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
        case 1:
            ajouterEtudiant();
            break;

        case 2:
            afficherEtudiants();
            break;

        case 3:
            printf("ID a rechercher : ");
            scanf("%d", &id);
            rechercherParId(id);
            break;

        case 4:
            printf("Moyenne min : ");
            scanf("%f", &min);
            printf("Moyenne max : ");
            scanf("%f", &max);
            rechercherParIntervalle(min, max);
            break;

        case 5:
            printf("Prefixe : ");
            scanf("%s", prefixe);
            rechercherParPrefixe(prefixe);
            break;

        case 6:
            printf("ID a supprimer : ");
            scanf("%d", &id);
            supprimerEtudiant(id);
            break;

        case 7:
            trierParMoyenne();
            break;

        case 0:
            printf("Fin du programme.\n");
            break;

        default:
            printf("Choix invalide.\n");
        }

    } while (choix != 0);

    return 0;
}