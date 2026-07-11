#include <stdio.h>    // pour printf, scanf
#include <stdlib.h>   // pour malloc, free
#include <string.h>   // pour strcmp, strncmp, strlen
#include <time.h>     // pour clock (mesure de temps, optionnel)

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

/* ================================================= */
/*                    SAISIE                        */
/*=================================================*/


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


/* ===================== LISTE DOUBLEMENT CHAINEE ===================== */

// Noeud de la liste doublement chainee
typedef struct Noeud {
    Etudiant donnee;
    struct Noeud *precedent;
    struct Noeud *suivant;
} Noeud;

// Liste : on garde tete, queue et une taille pour simplifier
Noeud *tete = NULL;
Noeud *queue = NULL;
int taille = 0;

// Insertion en fin de liste
void insererListe(Etudiant e) {
    Noeud *nouveau = malloc(sizeof(Noeud));
    if (nouveau == NULL) {
        printf("Erreur d'allocation memoire.\n");
        return;
    }

    nouveau->donnee = e;
    nouveau->suivant = NULL;
    nouveau->precedent = queue;

    if (queue != NULL) {
        queue->suivant = nouveau;
    } else {
        tete = nouveau;  // liste vide, premier element
    }

    queue = nouveau;
    taille++;
    //mesure temps

clock_t debut, fin;

debut = clock();

/* opération */

fin = clock();

double temps = (double)(fin - debut) / CLOCKS_PER_SEC;
printf("Temps = %f secondes\n", temps);

}

// Ajout : saisit un etudiant puis l'insere en fin de liste
void ajouterEtudiant() {
    Etudiant e = creerEtudiant();
    insererListe(e);
    printf("Etudiant ajoute avec succes.\n");
}

// Affichage
void afficherListe() {
    if (tete == NULL) {
        printf("\nAucun etudiant enregistre.\n");
        return;
    }

    printf("\n===== Liste des etudiants =====\n");

    int i = 1;
    for (Noeud *p = tete; p != NULL; p = p->suivant, i++) {
        printf("\nEtudiant %d\n", i);
        printf("ID : %d\n", p->donnee.idEtudiant);
        printf("Nom : %s\n", p->donnee.nom);
        printf("Prenom : %s\n", p->donnee.prenom);
        printf("Age : %d\n", p->donnee.age);
        printf("Moyenne : %.2f\n", p->donnee.moyenne);

        printf("Date naissance : %02d/%02d/%04d\n",
               p->donnee.dateNaissance.jour,
               p->donnee.dateNaissance.mois,
               p->donnee.dateNaissance.annee);

        printf("ID Inscription : %d\n", p->donnee.inscription.idInscription);
        printf("Filiere : %s\n", p->donnee.inscription.filiere);
        printf("Annee universitaire : %d\n", p->donnee.inscription.anneeUniversitaire);
    }
}

// Recherche par cle primaire (ID)
Noeud *rechercheIDListe(int id) {
    for (Noeud *p = tete; p != NULL; p = p->suivant) {
        if (p->donnee.idEtudiant == id)
            return p;
    }
    return NULL;
}

// Recherche par ID, pour affichage direct depuis le menu
void rechercherParId(int id) {
    Noeud *p = rechercheIDListe(id);
    if (p == NULL) {
        printf("Etudiant introuvable.\n");
        return;
    }
    printf("\nEtudiant trouve :\n");
    printf("ID : %d\n", p->donnee.idEtudiant);
    printf("Nom : %s\n", p->donnee.nom);
    printf("Prenom : %s\n", p->donnee.prenom);
    printf("Moyenne : %.2f\n", p->donnee.moyenne);
    //mesure temps

clock_t debut, fin;

debut = clock();

/* opération */

fin = clock();

double temps = (double)(fin - debut) / CLOCKS_PER_SEC;
printf("Temps = %f secondes\n", temps);

}

// Recherche par intervalle de moyenne
void rechercherParIntervalle(float min, float max) {
    int trouve = 0;

    printf("\nEtudiants ayant une moyenne entre %.2f et %.2f\n", min, max);

    for (Noeud *p = tete; p != NULL; p = p->suivant) {
        if (p->donnee.moyenne >= min && p->donnee.moyenne <= max) {
            printf("%d %s %s %.2f\n",
                   p->donnee.idEtudiant, p->donnee.nom,
                   p->donnee.prenom, p->donnee.moyenne);
            trouve = 1;
        }
    }

    if (!trouve)
        printf("Aucun etudiant trouve.\n");
}

// Recherche par prefixe du nom
void rechercherParPrefixe(char prefixe[]) {
    int trouve = 0;
    int longueur = strlen(prefixe);

    printf("\nResultat :\n");

    for (Noeud *p = tete; p != NULL; p = p->suivant) {
        if (strncmp(p->donnee.nom, prefixe, longueur) == 0) {
            printf("%d %s %s %.2f\n",
                   p->donnee.idEtudiant, p->donnee.nom,
                   p->donnee.prenom, p->donnee.moyenne);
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

// Tri par moyenne (on echange les donnees des noeuds, pas les liens)
void trierParMoyenne() {
    if (tete == NULL) return;

    int echange;
    do {
        echange = 0;
        for (Noeud *p = tete; p != NULL && p->suivant != NULL; p = p->suivant) {
            if (p->donnee.moyenne > p->suivant->donnee.moyenne) {
                Etudiant temp = p->donnee;
                p->donnee = p->suivant->donnee;
                p->suivant->donnee = temp;
                echange = 1;
            }
        }
    } while (echange);

    printf("Tri effectue avec succes.\n");
}

// Suppression par ID
void supprimerEtudiant(int id) {
    Noeud *p = rechercheIDListe(id);

    if (p == NULL) {
        printf("Etudiant introuvable.\n");
        return;
    }

    if (p->precedent != NULL)
        p->precedent->suivant = p->suivant;
    else
        tete = p->suivant;  // on supprime la tete

    if (p->suivant != NULL)
        p->suivant->precedent = p->precedent;
    else
        queue = p->precedent;  // on supprime la queue

    free(p);
    taille--;

    printf("Etudiant supprime avec succes.\n");
}

// Liberation de la liste
void libererListe() {
    Noeud *p = tete;

    while (p != NULL) {
        Noeud *suivant = p->suivant;
        free(p);
        p = suivant;
    }

    tete = NULL;
    queue = NULL;
    taille = 0;

    printf("Liste liberee avec succes.\n");
}

/* ===================== MAIN ===================== */

int main()
{
    int choix, id;
    float min, max;
    char prefixe[40];

    do
    {
        printf("\n===== LISTE DOUBLEMENT CHAINEE =====\n");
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
            afficherListe();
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

    libererListe();

    return 0;
}
