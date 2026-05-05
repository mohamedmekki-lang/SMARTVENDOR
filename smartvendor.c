#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure Fournisseur (avec chaînage)
struct Fournisseur {
    int id;
    char nom[50];
    char adresse[100];
    struct Fournisseur* suivant;  // Pointeur vers le prochain fournisseur
};

// Structure Commande (avec chaînage)
struct Commande {
    int idCommande;
    int idFournisseur;
    int quantite;
    float prixUnitaire;
    int noteService;
    int notePrix;
    int retard;
    float score;
    struct Commande* suivant;  // Pointeur vers la prochaine commande
};

// Pointeurs vers la tête des listes
struct Fournisseur* teteFournisseur = NULL;
struct Commande* teteCommande = NULL;

// Compteurs pour les IDs
int nbF = 0;
int nbC = 0;

// ------------ FONCTION DE CALCUL ------------
float calculScore(int noteService, int notePrix, int retard) {
    return (noteService + notePrix) - retard;
}

// ------------ GESTION FOURNISSEURS ------------

// Ajouter un fournisseur (fin de liste)
void ajouterFournisseur() {
    struct Fournisseur* nouveau = (struct Fournisseur*)malloc(sizeof(struct Fournisseur));

    if (nouveau == NULL) {
        printf("Erreur mémoire !\n");
        return;
    }

    nouveau->id = ++nbF;

    printf("Nom: ");
    scanf(" %[^\n]", nouveau->nom);

    printf("Adresse: ");
    scanf(" %[^\n]", nouveau->adresse);

    nouveau->suivant = NULL;

    // Ajouter à la fin de la liste
    if (teteFournisseur == NULL) {
        teteFournisseur = nouveau;
    } else {
        struct Fournisseur* temp = teteFournisseur;
        while (temp->suivant != NULL) {
            temp = temp->suivant;
        }
        temp->suivant = nouveau;
    }

    printf("Fournisseur ajouté avec ID: %d\n", nouveau->id);
}

// Afficher tous les fournisseurs
void afficherFournisseurs() {
    if (teteFournisseur == NULL) {
        printf("Aucun fournisseur.\n");
        return;
    }

    printf("\n--- LISTE DES FOURNISSEURS ---\n");
    struct Fournisseur* courant = teteFournisseur;
    while (courant != NULL) {
        printf("ID: %d | Nom: %s | Adresse: %s\n",
               courant->id, courant->nom, courant->adresse);
        courant = courant->suivant;
    }
}

// Rechercher un fournisseur par ID
struct Fournisseur* rechercherFournisseur(int id) {
    struct Fournisseur* courant = teteFournisseur;
    while (courant != NULL) {
        if (courant->id == id) {
            return courant;
        }
        courant = courant->suivant;
    }
    return NULL;
}

// Modifier un fournisseur
void modifierFournisseur() {
    if (teteFournisseur == NULL) {
        printf("Aucun fournisseur à modifier.\n");
        return;
    }

    int id;
    printf("Entrez l'ID du fournisseur à modifier: ");
    scanf("%d", &id);

    struct Fournisseur* f = rechercherFournisseur(id);

    if (f == NULL) {
        printf("Fournisseur introuvable !\n");
        return;
    }

    printf("--- Modification du fournisseur %s ---\n", f->nom);
    printf("Nouveau nom: ");
    scanf(" %[^\n]", f->nom);
    printf("Nouvelle adresse: ");
    scanf(" %[^\n]", f->adresse);

    printf("Fournisseur modifié avec succès !\n");
}

// Supprimer un fournisseur
void supprimerFournisseur() {
    if (teteFournisseur == NULL) {
        printf("Aucun fournisseur à supprimer.\n");
        return;
    }

    int id;
    printf("Entrez l'ID du fournisseur à supprimer: ");
    scanf("%d", &id);

    // Vérifier si le fournisseur a des commandes
    struct Commande* cmd = teteCommande;
    while (cmd != NULL) {
        if (cmd->idFournisseur == id) {
            printf("Impossible : Ce fournisseur a des commandes !\n");
            return;
        }
        cmd = cmd->suivant;
    }

    // Rechercher et supprimer
    struct Fournisseur* courant = teteFournisseur;
    struct Fournisseur* precedent = NULL;

    while (courant != NULL && courant->id != id) {
        precedent = courant;
        courant = courant->suivant;
    }

    if (courant == NULL) {
        printf("Fournisseur introuvable !\n");
        return;
    }

    char confirmation;
    printf("Supprimer %s ? (o/n): ", courant->nom);
    scanf(" %c", &confirmation);

    if (confirmation != 'o' && confirmation != 'O') {
        printf("Suppression annulée.\n");
        return;
    }

    if (precedent == NULL) {
        // Supprimer la tête
        teteFournisseur = courant->suivant;
    } else {
        precedent->suivant = courant->suivant;
    }

    free(courant);
    printf("Fournisseur supprimé avec succès !\n");
}

// ------------ GESTION COMMANDES ------------

// Ajouter une commande
void ajouterCommande() {
    if (teteFournisseur == NULL) {
        printf("Aucun fournisseur. Ajoutez d'abord un fournisseur.\n");
        return;
    }

    struct Commande* nouveau = (struct Commande*)malloc(sizeof(struct Commande));

    if (nouveau == NULL) {
        printf("Erreur mémoire !\n");
        return;
    }

    nouveau->idCommande = ++nbC;

    printf("ID Fournisseur: ");
    scanf("%d", &nouveau->idFournisseur);

    // Vérifier si le fournisseur existe
    if (rechercherFournisseur(nouveau->idFournisseur) == NULL) {
        printf("Fournisseur inexistant !\n");
        free(nouveau);
        return;
    }

    printf("Quantite: ");
    scanf("%d", &nouveau->quantite);

    printf("Prix unitaire: ");
    scanf("%f", &nouveau->prixUnitaire);

    printf("Note Service (0-10): ");
    scanf("%d", &nouveau->noteService);

    printf("Note Prix (0-10): ");
    scanf("%d", &nouveau->notePrix);

    printf("Retard (jours): ");
    scanf("%d", &nouveau->retard);

    nouveau->score = calculScore(nouveau->noteService, nouveau->notePrix, nouveau->retard);
    nouveau->suivant = NULL;

    // Ajouter à la fin de la liste des commandes
    if (teteCommande == NULL) {
        teteCommande = nouveau;
    } else {
        struct Commande* temp = teteCommande;
        while (temp->suivant != NULL) {
            temp = temp->suivant;
        }
        temp->suivant = nouveau;
    }

    printf("Commande ajoutée avec succès ! Score: %.2f\n", nouveau->score);
}

// Afficher toutes les commandes
void afficherCommandes() {
    if (teteCommande == NULL) {
        printf("Aucune commande.\n");
        return;
    }

    printf("\n--- LISTE DES COMMANDES ---\n");
    struct Commande* courant = teteCommande;
    while (courant != NULL) {
        printf("Cmd #%d | Fournisseur ID: %d | Qte: %d | Score: %.2f\n",
               courant->idCommande, courant->idFournisseur,
               courant->quantite, courant->score);
        courant = courant->suivant;
    }
}

// ------------ DASHBOARD ------------

void meilleurFournisseur() {
    if (teteCommande == NULL) {
        printf("Aucune commande pour évaluer les fournisseurs.\n");
        return;
    }

    // Parcourir tous les fournisseurs
    struct Fournisseur* f = teteFournisseur;
    float meilleurScore = -1;
    struct Fournisseur* meilleur = NULL;

    while (f != NULL) {
        float sommeScores = 0;
        int nbCommandes = 0;

        // Calculer la moyenne des scores pour ce fournisseur
        struct Commande* c = teteCommande;
        while (c != NULL) {
            if (c->idFournisseur == f->id) {
                sommeScores += c->score;
                nbCommandes++;
            }
            c = c->suivant;
        }

        if (nbCommandes > 0) {
            float moyenne = sommeScores / nbCommandes;
            if (moyenne > meilleurScore) {
                meilleurScore = moyenne;
                meilleur = f;
            }
        }

        f = f->suivant;
    }

    if (meilleur != NULL) {
        printf("\n🏆 MEILLEUR FOURNISSEUR 🏆\n");
        printf("ID: %d | Nom: %s | Score moyen: %.2f\n",
               meilleur->id, meilleur->nom, meilleurScore);
    } else {
        printf("Aucune donnée disponible.\n");
    }
}

// Libérer la mémoire
void libererMemoire() {
    struct Fournisseur* f = teteFournisseur;
    while (f != NULL) {
        struct Fournisseur* temp = f;
        f = f->suivant;
        free(temp);
    }

    struct Commande* c = teteCommande;
    while (c != NULL) {
        struct Commande* temp = c;
        c = c->suivant;
        free(temp);
    }
}

// ------------ MENU PRINCIPAL ------------

int main() {
    int choix;

    do {
        printf("\n========================================\n");
        printf("        === SMARTVENDOR ===\n");
        printf("========================================\n");
        printf("1. Ajouter un fournisseur\n");
        printf("2. Afficher les fournisseurs\n");
        printf("3. MODIFIER un fournisseur (Admin)\n");
        printf("4. SUPPRIMER un fournisseur (Admin)\n");
        printf("5. Ajouter une commande\n");
        printf("6. Afficher les commandes\n");
        printf("7. Meilleur fournisseur\n");
        printf("0. Quitter\n");
        printf("----------------------------------------\n");
        printf("Votre choix: ");
        scanf("%d", &choix);

        switch(choix) {
            case 1: ajouterFournisseur(); break;
            case 2: afficherFournisseurs(); break;
            case 3: modifierFournisseur(); break;
            case 4: supprimerFournisseur(); break;
            case 5: ajouterCommande(); break;
            case 6: afficherCommandes(); break;
            case 7: meilleurFournisseur(); break;
            case 0:
                libererMemoire();
                printf("\nAu revoir !\n");
                break;
            default: printf("Choix invalide !\n");
        }

    } while(choix != 0);

    return 0;
}
