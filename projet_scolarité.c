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
    if (nbEtudiants >= MAX_ETUDIANTS) {
        printf("Erreur : tableau plein.\n");
        return 0;
    }

    tableauEtudiants[nbEtudiants] = e;
    nbEtudiants++;

    return 1;
}

int rechercherEtudiant(int id) {
    for (int i = 0; i < nbEtudiants; i++) {
        if (tableauEtudiants[i].idEtudiant == id) {
            return i;
        }
    }

    return -1;
}

int supprimerEtudiant(int id) {
    int pos = rechercherEtudiant(id);

    if (pos == -1) {
        printf("Etudiant introuvable.\n");
        return 0;
    }

    for (int i = pos; i < nbEtudiants - 1; i++) {
        tableauEtudiants[i] = tableauEtudiants[i + 1];
    }

    nbEtudiants--;

    return 1;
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

/* ========================================================= */
/*               LISTE DOUBLEMENT CHAINEE                    */
/* ========================================================= */

// 1. Structure d'un Maillon (Noeud)
typedef struct NoeudEtudiant {
    Etudiant data;
    struct NoeudEtudiant *prev;
    struct NoeudEtudiant *next;
} NoeudEtudiant;

// 2. Structure de contr�le de la liste (T�te et Queue pour le O(1))
typedef struct {
    NoeudEtudiant *tete;
    NoeudEtudiant *queue;
    int taille;
} ListeDouble;

// Initialiser une liste vide
ListeDouble* initialiserListeDouble(void) {
    ListeDouble *liste = (ListeDouble*)malloc(sizeof(ListeDouble));
    if (liste == NULL) {
        printf("Erreur d'allocation pour la liste.\n");
        return NULL;
    }
    liste->tete = NULL;
    liste->queue = NULL;
    liste->taille = 0;
    return liste;
}

// Insertion en TETE en O(1) (Exigence du projet)
int insererEnTeteListe(ListeDouble *liste, Etudiant e) {
    if (liste == NULL) return 0;

    NoeudEtudiant *nouveau = (NoeudEtudiant*)malloc(sizeof(NoeudEtudiant));
    if (nouveau == NULL) return 0;

    nouveau->data = e;
    nouveau->prev = NULL;
    nouveau->next = liste->tete;

    if (liste->tete == NULL) { // Si la liste �tait vide
        liste->queue = nouveau;
    } else {
        liste->tete->prev = nouveau;
    }
    
    liste->tete = nouveau;
    liste->taille++;
    return 1;
}

// Insertion en QUEUE en O(1) (Exigence du projet)
int insererEnQueueListe(ListeDouble *liste, Etudiant e) {
    if (liste == NULL) return 0;

    NoeudEtudiant *nouveau = (NoeudEtudiant*)malloc(sizeof(NoeudEtudiant));
    if (nouveau == NULL) return 0;

    nouveau->data = e;
    nouveau->next = NULL;
    nouveau->prev = liste->queue;

    if (liste->queue == NULL) { // Si la liste �tait vide
        liste->tete = nouveau;
    } else {
        liste->queue->next = nouveau;
    }
    
    liste->queue = nouveau;
    liste->taille++;
    return 1;
}

// Affichage de la liste en r�utilisant ta fonction afficherUnEtudiant
void afficherListeDouble(ListeDouble *liste) {
    if (liste == NULL || liste->tete == NULL) {
        printf("La liste doublement chainee est vide.\n");
        return;
    }

    NoeudEtudiant *courant = liste->tete;
    while (courant != NULL) {
        afficherUnEtudiant(courant->data);
        courant = courant->next;
    }
}

// Recherche par ID en O(n)
NoeudEtudiant* rechercherDansListe(ListeDouble *liste, int id) {
    if (liste == NULL) return NULL;
    
    NoeudEtudiant *courant = liste->tete;
    while (courant != NULL) {
        if (courant->data.idEtudiant == id) {
            return courant;
        }
        courant = courant->next;
    }
    return NULL;
}

// Suppression par ID
int supprimerDansListe(ListeDouble *liste, int id) {
    if (liste == NULL) return 0;

    NoeudEtudiant *a_supprimer = rechercherDansListe(liste, id);
    if (a_supprimer == NULL) {
        printf("Etudiant introuvable dans la liste.\n");
        return 0;
    }

    // Si c'est le seul �l�ment
    if (a_supprimer == liste->tete && a_supprimer == liste->queue) {
        liste->tete = NULL;
        liste->queue = NULL;
    } 
    // Si c'est la t�te
    else if (a_supprimer == liste->tete) {
        liste->tete = a_supprimer->next;
        liste->tete->prev = NULL;
    } 
    // Si c'est la queue
    else if (a_supprimer == liste->queue) {
        liste->queue = a_supprimer->prev;
        liste->queue->next = NULL;
    } 
    // Si c'est au milieu
    else {
        a_supprimer->prev->next = a_supprimer->next;
        a_supprimer->next->prev = a_supprimer->prev;
    }

    free(a_supprimer);
    liste->taille--;
    return 1;
}

// Lib�rer toute la liste (Tr�s important pour l'�valuation m�moire)
void libererListeDouble(ListeDouble *liste) {
    if (liste == NULL) return;

    NoeudEtudiant *courant = liste->tete;
    NoeudEtudiant *suivant;

    while (courant != NULL) {
        suivant = courant->next;
        free(courant);
        courant = suivant;
    }
    free(liste);
}
Etudiant saisirEtudiant(void)
{
    Etudiant e;
    static Inscription inscription;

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

    printf("Jour de naissance : ");
    scanf("%d", &e.dateNaissance.jour);

    printf("Mois de naissance : ");
    scanf("%d", &e.dateNaissance.mois);

    printf("Annee de naissance : ");
    scanf("%d", &e.dateNaissance.annee);

    printf("ID inscription : ");
    scanf("%d", &inscription.idInscription);

    printf("Filiere : ");
    scanf("%s", inscription.filiere);

    printf("Annee universitaire : ");
    scanf("%s", inscription.anneeUniversitaire);

    e.inscription = &inscription;
    e.nbNotes = 0;

    return e;
}
clock_t debut, fin;
double temps;

debut = clock();

rechercherParID(500);

fin = clock();

temps = (double)(fin - debut) / CLOCKS_PER_SEC;

printf("Temps = %f secondes\n", temps);

/* ========================================================= */
/*                        MAIN TEST                          */
/* ========================================================= */

int main(void)
{
    int choix;
    int id;
    int position;
    Etudiant e;

    do
    {
        printf("\n=================================\n");
        printf(" GESTION DES ETUDIANTS\n");
        printf("=================================\n");
        printf("1. Ajouter un etudiant\n");
        printf("2. Afficher les etudiants\n");
        printf("3. Rechercher un etudiant\n");
        printf("4. Supprimer un etudiant\n");
        printf("5. Trier par moyenne\n");
        printf("6. Moyenne generale\n");
        printf("7. Moyenne maximale\n");
        printf("8. Moyenne minimale\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch(choix)
        {
            case 1:
                e = saisirEtudiant();
                ajouterEtudiant(e);
                printf("Etudiant ajoute avec succes.\n");
                break;

            case 2:
                afficherEtudiants();
                break;

            case 3:
                printf("ID a rechercher : ");
                scanf("%d", &id);

                position = rechercherEtudiant(id);

                if(position != -1)
                    afficherUnEtudiant(tableauEtudiants[position]);
                else
                    printf("Etudiant introuvable.\n");

                break;

            case 4:
                printf("ID a supprimer : ");
                scanf("%d", &id);

                if(supprimerEtudiant(id))
                    printf("Suppression reussie.\n");
                else
                    printf("Echec de suppression.\n");

                break;

            case 5:
                trierParMoyenne();
                printf("Tri effectue.\n");
                break;

            case 6:
                printf("Moyenne generale : %.2f\n",
                       moyenneGenerale());
                break;

            case 7:
                printf("Moyenne maximale : %.2f\n",
                       moyenneMax());
                break;

            case 8:
                printf("Moyenne minimale : %.2f\n",
                       moyenneMin());
                break;

            case 0:
                printf("Au revoir.\n");
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while(choix != 0);

    return 0;
}
