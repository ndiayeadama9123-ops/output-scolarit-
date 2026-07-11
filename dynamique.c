#include <stdio.h>    // pour printf, scanf
#include <string.h>   // pour strcpy, strcmp, strncmp, strlen
#include <stdlib.h>   // pour malloc, realloc, free
#include <time.h>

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

/* ===================== TABLEAU DYNAMIQUE ===================== */

Etudiant *tab_dyn = NULL;  // tableau alloue dynamiquement
int nb_dyn = 0;            // compteur d'etudiants

// Ajout : agrandit le tableau de 1 puis saisit un etudiant complet
void ajouterEtudiant() {
    Etudiant *tmp = realloc(tab_dyn, (nb_dyn + 1) * sizeof(Etudiant));
    if (tmp == NULL) {
        printf("Erreur d'allocation memoire.\n");
        return;
    }
    tab_dyn = tmp;

    tab_dyn[nb_dyn] = creerEtudiant();
    nb_dyn++;

    printf("Etudiant ajoute avec succes.\n");
}

// Affichage de tous les etudiants
void afficherEtudiants() {
    if (nb_dyn == 0) {
        printf("\nAucun etudiant enregistre.\n");
        return;
    }

    printf("\n===== Liste des etudiants =====\n");

    for (int i = 0; i < nb_dyn; i++) {
        printf("\nEtudiant %d\n", i + 1);
        printf("ID : %d\n", tab_dyn[i].idEtudiant);
        printf("Nom : %s\n", tab_dyn[i].nom);
        printf("Prenom : %s\n", tab_dyn[i].prenom);
        printf("Age : %d\n", tab_dyn[i].age);
        printf("Moyenne : %.2f\n", tab_dyn[i].moyenne);

        printf("Date naissance : %02d/%02d/%04d\n",
               tab_dyn[i].dateNaissance.jour,
               tab_dyn[i].dateNaissance.mois,
               tab_dyn[i].dateNaissance.annee);

        printf("ID Inscription : %d\n", tab_dyn[i].inscription.idInscription);
        printf("Filiere : %s\n", tab_dyn[i].inscription.filiere);
        printf("Annee universitaire : %d\n", tab_dyn[i].inscription.anneeUniversitaire);
    }
}

// Recherche par cle primaire (ID)
void rechercherParId(int id) {
    for (int i = 0; i < nb_dyn; i++) {
        if (tab_dyn[i].idEtudiant == id) {
            printf("\nEtudiant trouve :\n");
            printf("ID : %d\n", tab_dyn[i].idEtudiant);
            printf("Nom : %s\n", tab_dyn[i].nom);
            printf("Prenom : %s\n", tab_dyn[i].prenom);
            printf("Moyenne : %.2f\n", tab_dyn[i].moyenne);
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

// Recherche par critere secondaire : intervalle de moyenne
void rechercherParIntervalle(float min, float max) {
    int trouve = 0;

    printf("\nEtudiants ayant une moyenne entre %.2f et %.2f\n", min, max);

    for (int i = 0; i < nb_dyn; i++) {
        if (tab_dyn[i].moyenne >= min && tab_dyn[i].moyenne <= max) {
            printf("%d %s %s %.2f\n",
                   tab_dyn[i].idEtudiant, tab_dyn[i].nom,
                   tab_dyn[i].prenom, tab_dyn[i].moyenne);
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

// Recherche par prefixe du nom
void rechercherParPrefixe(char prefixe[]) {
    int taille = strlen(prefixe);
    int trouve = 0;

    printf("\nResultat :\n");

    for (int i = 0; i < nb_dyn; i++) {
        if (strncmp(tab_dyn[i].nom, prefixe, taille) == 0) {
            printf("%d %s %s %.2f\n",
                   tab_dyn[i].idEtudiant, tab_dyn[i].nom,
                   tab_dyn[i].prenom, tab_dyn[i].moyenne);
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

// Suppression par ID (retasse le tableau puis le retaille)
void supprimerEtudiant(int id) {
    for (int i = 0; i < nb_dyn; i++) {
        if (tab_dyn[i].idEtudiant == id) {

            for (int j = i; j < nb_dyn - 1; j++) {
                tab_dyn[j] = tab_dyn[j + 1];
            }

            nb_dyn--;

            if (nb_dyn > 0) {
                Etudiant *tmp = realloc(tab_dyn, nb_dyn * sizeof(Etudiant));
                if (tmp != NULL) tab_dyn = tmp;
            } else {
                free(tab_dyn);
                tab_dyn = NULL;
            }

            printf("Suppression reussie.\n");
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

// Tri par moyenne (bulle)
void trierParMoyenne() {
    Etudiant temp;

    for (int i = 0; i < nb_dyn - 1; i++) {
        for (int j = i + 1; j < nb_dyn; j++) {
            if (tab_dyn[i].moyenne > tab_dyn[j].moyenne) {
                temp = tab_dyn[i];
                tab_dyn[i] = tab_dyn[j];
                tab_dyn[j] = temp;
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

// Liberation du tableau dynamique
void libererTableau() {
    if (tab_dyn != NULL) {
        free(tab_dyn);
        tab_dyn = NULL;
    }
    nb_dyn = 0;
    printf("Tableau dynamique libere avec succes.\n");
}


/* ===================== MAIN ===================== */

int main()
{
    int choix, id;
    float min, max;
    char prefixe[40];

    do
    {
        printf("\n===== TABLEAU DYNAMIQUE =====\n");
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

    libererTableau();

    return 0;
}
