#include <stdio.h>    pour printf, scanf
#include <stdlib.h>   pour malloc, realloc, free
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

/* ===================== TABLEAU STATIQUE ===================== */

Etudiant classe[MAX_ETUDIANTS];  tableau fixe
int nb_etudiants = 0;            compteur

 Insertion dans le tableau statique (a partir de valeurs deja connues)
void insererStatique(int id, char nom[], char prenom[], int annee, float moyenne) {
    if (nb_etudiants < MAX_ETUDIANTS) {
        classe[nb_etudiants].idEtudiant = id;
        strcpy(classe[nb_etudiants].nom, nom);
        strcpy(classe[nb_etudiants].prenom, prenom);
        classe[nb_etudiants].inscription.anneeUniversitaire = annee;
        classe[nb_etudiants].moyenne = moyenne;
        nb_etudiants++;
    } else {
        printf("Tableau statique plein !\n");
    }
}

// Affichage des étudiants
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
    }
}

 //Recherche par intervalle de moyenne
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
}

 //Recherche par préfixe du nom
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
}

// Tri par moyenne (bulle simple)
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
}

 //Suppression par ID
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
}

/* ===================== TABLEAU DYNAMIQUE ===================== */

 //Etudiant *tab_dyn = NULL;  tableau alloue dynamiquement
 int nb_dyn = 0;

  Insertion (saisie clavier), agrandit le tableau de 1
 void insererDyn() {
     tab_dyn = realloc(tab_dyn, (nb_dyn + 1) * sizeof(Etudiant));
     if (tab_dyn == NULL) {
         printf("Erreur d'allocation memoire.\n");
         return;
     }

     Etudiant *e = &tab_dyn[nb_dyn];

     printf("ID : ");
     scanf("%d", &e->idEtudiant);

     printf("Nom : ");
     scanf("%s", e->nom);

     printf("Prenom : ");
     scanf("%s", e->prenom);

     printf("Moyenne : ");
     scanf("%f", &e->moyenne);

     nb_dyn++;
 }

  //Recherche par cle primaire (ID)
 Etudiant *rechercheID(Etudiant *tab, int n, int id) {
     for (Etudiant *p = tab; p < tab + n; p++) {
         if (p->idEtudiant == id)
             return p;
     }
     return NULL;
 }

  //Recherche par critere secondaire : intervalle de moyenne
 void rechercheIntervalle(Etudiant *tab, int n, float min, float max) {
     int trouve = 0;

     for (Etudiant *p = tab; p < tab + n; p++) {
         if (p->moyenne >= min && p->moyenne <= max) {
             printf("\nID : %d", p->idEtudiant);
             printf("\nNom : %s", p->nom);
             printf("\nPrenom : %s", p->prenom);
             printf("\nMoyenne : %.2f\n", p->moyenne);
             trouve = 1;
         }
     }

     if (!trouve)
         printf("\nAucun etudiant trouve.\n");
 }

 //Recherche par prefixe du nom
 void recherchePrefixe(Etudiant *tab, int n, char prefixe[]) {
     int taille = strlen(prefixe);
     int trouve = 0;

     for (Etudiant *p = tab; p < tab + n; p++) {
         if (strncmp(p->nom, prefixe, taille) == 0) {
             printf("\nID : %d", p->idEtudiant);
             printf("\nNom : %s", p->nom);
             printf("\nPrenom : %s", p->prenom);
             printf("\nMoyenne : %.2f\n", p->moyenne);
             trouve = 1;
         }
     }

     if (!trouve)
         printf("\nAucun etudiant trouve.\n");
 }

  //Suppression par ID (tab passe par adresse pour pouvoir le realloc)
 void supprimerDyn(Etudiant **tab, int *n, int id) {
     for (int i = 0; i < *n; i++) {
         if ((*tab)[i].idEtudiant == id) {

             for (int j = i; j < *n - 1; j++) {
                 (*tab)[j] = (*tab)[j + 1];
             }

             (*n)--;

             if (*n > 0) {
                 *tab = realloc(*tab, (*n) * sizeof(Etudiant));
             } else {
                 free(*tab);
                 *tab = NULL;
             }

             printf("Suppression reussie.\n");
             return;
         }
     }

     printf("Etudiant introuvable.\n");
 }

 // Tri par moyenne
 void trierMoyenne(Etudiant *tab, int n) {
     Etudiant temp;

     for (int i = 0; i < n - 1; i++) {
         for (int j = i + 1; j < n; j++) {
             if (tab[i].moyenne > tab[j].moyenne) {
                 temp = tab[i];
                 tab[i] = tab[j];
                 tab[j] = temp;
             }
         }
     }
 }

 // Liberation du tableau dynamique
 void libererTableau(Etudiant **tab, int *n) {
     if (*tab != NULL) {
         free(*tab);
         *tab = NULL;
         *n = 0;
     }
     printf("Tableau dynamique libere avec succes.\n");
 }

 /* ===================== LISTE DOUBLEMENT CHAINEE ===================== */

  Noeud de la liste doublement chainee
 typedef struct Noeud {
     Etudiant donnee;
     struct Noeud *precedent;
     struct Noeud *suivant;
 } Noeud;

 // Liste : on garde tete, queue et une taille pour simplifier
 Noeud *tete = NULL;
 Noeud *queue = NULL;
 int taille = 0;

  Insertion (fin de liste)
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
         tete = nouveau;  liste vide, premier element
     }

     queue = nouveau;
     taille++;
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

 // Recherche par cle primaire (ID) -- renommee pour eviter le conflit avec la version tableau
 Noeud *rechercheIDListe(int id) {
     for (Noeud *p = tete; p != NULL; p = p->suivant) {
         if (p->donnee.idEtudiant == id)
             return p;
     }
     return NULL;
 }

 // Recherche par intervalle de moyenne -- renommee (conflit avec la version tableau statique)
 void rechercherParIntervalleListe(float min, float max) {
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

 // Recherche par prefixe du nom -- renommee
 void rechercherParPrefixeListe(char prefixe[]) {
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
 }

 // Tri par moyenne -- renomme (on echange les donnees des noeuds, pas les liens)
 void trierParMoyenneListe() {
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

 // Suppression par ID -- renommee
 void supprimerEtudiantListe(int id) {
     Noeud *p = rechercheIDListe(id);

     if (p == NULL) {
         printf("Etudiant introuvable.\n");
         return;
     }

     if (p->precedent != NULL)
         p->precedent->suivant = p->suivant;
     else
         tete = p->suivant;  on supprime la tete

     if (p->suivant != NULL)
         p->suivant->precedent = p->precedent;
     else
         queue = p->precedent;  on supprime la queue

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

 /* ===================== SOUS-MENUS ===================== */

 void menuStatique() {
     int choix;
     do {
         printf("\n--- Tableau statique ---\n");
         printf("1. Ajouter un etudiant\n");
         printf("2. Afficher les etudiants\n");
         printf("3. Rechercher par intervalle de moyenne\n");
         printf("4. Rechercher par prefixe du nom\n");
         printf("5. Trier par moyenne\n");
         printf("6. Supprimer un etudiant par ID\n");
         printf("0. Retour au menu principal\n");
         printf("Choix : ");
         scanf("%d", &choix);

         switch (choix) {
             case 1: {
                 Etudiant e = creerEtudiant();
                 insererStatique(e.idEtudiant, e.nom, e.prenom,
                                  e.inscription.anneeUniversitaire, e.moyenne);
                 break;
             }
             case 2:
                 afficherEtudiants();
                 break;
             case 3: {
                 float min, max;
                 printf("Moyenne min : ");
                 scanf("%f", &min);
                 printf("Moyenne max : ");
                 scanf("%f", &max);
                 rechercherParIntervalle(min, max);
                 break;
             }
             case 4: {
                 char prefixe[40];
                 printf("Prefixe : ");
                 scanf("%s", prefixe);
                 rechercherParPrefixe(prefixe);
                 break;
             }
             case 5:
                 trierParMoyenne();
                 break;
             case 6: {
                 int id;
                 printf("ID a supprimer : ");
                 scanf("%d", &id);
                 supprimerEtudiant(id);
                 break;
             }
             case 0:
                 break;
             default:
                 printf("Choix invalide.\n");
         }
     } while (choix != 0);
 }

 void menuDynamique() {
     int choix;
     do {
         printf("\n--- Tableau dynamique ---\n");
         printf("1. Ajouter un etudiant\n");
         printf("2. Rechercher par ID\n");
         printf("3. Rechercher par intervalle de moyenne\n");
         printf("4. Rechercher par prefixe du nom\n");
         printf("5. Trier par moyenne\n");
         printf("6. Supprimer un etudiant par ID\n");
         printf("7. Liberer le tableau\n");
         printf("0. Retour au menu principal\n");
         printf("Choix : ");
         scanf("%d", &choix);

         switch (choix) {
             case 1:
                 insererDyn();
                 break;
             case 2: {
                 int id;
                 printf("ID : ");
                 scanf("%d", &id);
                 Etudiant *e = rechercheID(tab_dyn, nb_dyn, id);
                 if (e != NULL)
                     printf("Trouve : %s %s (%.2f)\n", e->nom, e->prenom, e->moyenne);
                 else
                     printf("Introuvable.\n");
                 break;
             }
             case 3: {
                 float min, max;
                 printf("Moyenne min : ");
                 scanf("%f", &min);
                 printf("Moyenne max : ");
                 scanf("%f", &max);
                 rechercheIntervalle(tab_dyn, nb_dyn, min, max);
                 break;
             }
             case 4: {
                 char prefixe[40];
                 printf("Prefixe : ");
                 scanf("%s", prefixe);
                 recherchePrefixe(tab_dyn, nb_dyn, prefixe);
                 break;
             }
             case 5:
                 trierMoyenne(tab_dyn, nb_dyn);
                 printf("Tri effectue avec succes.\n");
                 break;
             case 6: {
                 int id;
                 printf("ID a supprimer : ");
                 scanf("%d", &id);
                 supprimerDyn(&tab_dyn, &nb_dyn, id);
                 break;
             }
             case 7:
                 libererTableau(&tab_dyn, &nb_dyn);
                 break;
             case 0:
                 break;
             default:
                 printf("Choix invalide.\n");
         }
     } while (choix != 0);
 }

 void menuListe() {
     int choix;
     do {
         printf("\n--- Liste doublement chainee ---\n");
         printf("1. Ajouter un etudiant\n");
         printf("2. Afficher les etudiants\n");
         printf("3. Rechercher par intervalle de moyenne\n");
         printf("4. Rechercher par prefixe du nom\n");
         printf("5. Trier par moyenne\n");
         printf("6. Supprimer un etudiant par ID\n");
         printf("7. Liberer la liste\n");
         printf("0. Retour au menu principal\n");
         printf("Choix : ");
         scanf("%d", &choix);

         switch (choix) {
             case 1: {
                 Etudiant e = creerEtudiant();
                 insererListe(e);
                 break;
             }
             case 2:
                 afficherListe();
                 break;
             case 3: {
                 float min, max;
                 printf("Moyenne min : ");
                 scanf("%f", &min);
                 printf("Moyenne max : ");
                 scanf("%f", &max);
                 rechercherParIntervalleListe(min, max);
                 break;
             }
             case 4: {
                 char prefixe[40];
                 printf("Prefixe : ");
                 scanf("%s", prefixe);
                 rechercherParPrefixeListe(prefixe);
                 break;
             }
             case 5:
                 trierParMoyenneListe();
                 break;
             case 6: {
                 int id;
                 printf("ID a supprimer : ");
                 scanf("%d", &id);
                 supprimerEtudiantListe(id);
                 break;
             }
             case 7:
                 libererListe();
                 break;
             case 0:
                 break;
             default:
                 printf("Choix invalide.\n");
         }
     } while (choix != 0);
 }

 /* ===================== MAIN (menu principal) ===================== */

 int main() {
     int choix;

     do {
         printf("\n===== MENU PRINCIPAL =====\n");
         printf("1. Tableau statique\n");
         printf("2. Tableau dynamique\n");
         printf("3. Liste doublement chainee\n");
         printf("0. Quitter\n");
         printf("Choix : ");
         scanf("%d", &choix);

         switch (choix) {
             case 1:
                 menuStatique();
                 break;
             case 2:
                 menuDynamique();
                 break;
             case 3:
                 menuListe();
                 break;
             case 0:
                 printf("Au revoir.\n");
                 break;
             default:
                 printf("Choix invalide.\n");
         }
     } while (choix != 0);

      Securite en cas d'oubli de liberation
     libererTableau(&tab_dyn, &nb_dyn);
     libererListe();

     return 0;
}
