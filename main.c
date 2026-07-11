
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ETUDIANTS 1000
#define MAX_NOTES 10
#define CAPACITE_INITIALE 10




int main(void)
{
    int choix;
    int id;
    int position;
    Etudiant e;

    do
    {
        
        printf("\n=================================\n");
        printf("\n=================================\n");
        printf("\n=================================\n");
        printf("      GESTION DES ETUDIANTS        \n");
        printf("===================================\n");
        printf("\n=================================\n");
        printf("\n=================================\n");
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