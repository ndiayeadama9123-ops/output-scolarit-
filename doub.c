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
    printf("\n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");
printf("                INSERER ETUDIANT                    \n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");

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
printf("\n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");
printf("                RECHERCHE PAR ID                    \n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");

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


printf("\n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");
printf("                SUPPRIMER PAR ID                    \n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");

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
printf("\n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");
printf("                LIBERER TABLEAU                     \n");
printf("====================================================\n");
printf("====================================================\n");
printf("====================================================\n");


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