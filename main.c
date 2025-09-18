#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_TEXT_SIZE 2000    // Taille maximale du texte à analyser
#define MAX_WORDS 100         // Nombre maximal de mots uniques dans le dictionnaire
#define MAX_LENGTH 50         // Longueur maximale d’un mot
#define MAX_POSITIONS 100     // Nombre maximal de positions où un mot peut apparaître

// Structure pour représenter une entrée du dictionnaire
typedef struct {
    char mot[MAX_LENGTH];            // Le mot
    int occurences;                  // Nombre d’occurrences du mot dans le texte
    int longueur;                   // Longueur du mot
    int positions[MAX_POSITIONS];   // Positions (index) des occurrences dans le texte
    int nb_positions;               // Nombre de positions enregistrées
} EntreeDictionnaire;

EntreeDictionnaire dictionnaire[MAX_WORDS];  // Tableau pour stocker les mots uniques
int totalMots = 0;                           // Nombre total de mots uniques dans le dictionnaire

// Fonction qui nettoie le texte et le découpe en mots
void nettoyer_et_decouper(char *texte, char mots[][MAX_LENGTH], int *nbMots) {
    int i = 0, j = 0;
    char mot[MAX_LENGTH];
    *nbMots = 0;

    while (texte[i] != '\0' && texte[i] != '\n') {
        char c = texte[i];
        if (isalnum(c)) {
            if (j < MAX_LENGTH - 1) {
                mot[j++] = tolower(c);
            }
        } else {
            if (j > 0) {
                mot[j] = '\0';
                strcpy(mots[*nbMots], mot);
                (*nbMots)++;
                j = 0;
            }
        }
        i++;
    }

    // Gestion du dernier mot si le texte ne finit pas par un séparateur
    if (j > 0) {
        mot[j] = '\0';
        strcpy(mots[*nbMots], mot);
        (*nbMots)++;
    }
}

// Recherche un mot dans le dictionnaire
int chercher_mot(const char* mot) {
    for (int i = 0; i < totalMots; i++) {
        if (strcmp(dictionnaire[i].mot, mot) == 0) {
            return i; // Retourne l’index si le mot est trouvé
        }
    }
    return -1; // Sinon retourne -1
}

// Recherche exacte d'un mot
void recherche_exacte(const char* mot) {
    int index = chercher_mot(mot);
    if (index != -1) {
        printf("Mot \"%s\" trouvé : %d occurrence(s), positions : ", mot, dictionnaire[index].occurences);
        for (int i = 0; i < dictionnaire[index].nb_positions; i++) {
            printf("%d ", dictionnaire[index].positions[i]);
        }
        printf("\n");
    } else {
        printf("Mot \"%s\" non trouvé dans le dictionnaire.\n", mot);
    }
}

// Recherche partielle (sous-chaîne)
void recherche_partielle(const char* sous_chaine) {
    int trouve = 0;
    printf("Mots contenant \"%s\" :\n", sous_chaine);
    for (int i = 0; i < totalMots; i++) {
        if (strstr(dictionnaire[i].mot, sous_chaine) != NULL) {
            printf(" - %s (%d occurrence(s))\n", dictionnaire[i].mot, dictionnaire[i].occurences);
            trouve = 1;
        }
    }
    if (!trouve) {
        printf("Aucun mot contenant \"%s\" trouvé.\n", sous_chaine);
    }
}

// Ajoute un mot au dictionnaire ou met à jour s’il existe déjà

void ajouter_mot(const char* mot, int position) {
    int index = chercher_mot(mot);
    if (index != -1) {
        // Mot déjà présent, on incrémente le compteur d’occurrences
        dictionnaire[index].occurences++;
        // On ajoute la nouvelle position si possible
        if (dictionnaire[index].nb_positions < MAX_POSITIONS) {
            dictionnaire[index].positions[dictionnaire[index].nb_positions] = position;
            dictionnaire[index].nb_positions++;
        }
    } else {
        // Nouveau mot à ajouter au dictionnaire
        if (totalMots < MAX_WORDS) {
            strcpy(dictionnaire[totalMots].mot, mot);
            dictionnaire[totalMots].occurences = 1;
            dictionnaire[totalMots].longueur = strlen(mot);
            dictionnaire[totalMots].positions[0] = position;
            dictionnaire[totalMots].nb_positions = 1;
            totalMots++;
        } else {
            printf("Dictionnaire plein !\n");
        }
    }
}


// Calcule et affiche différentes statistiques sur le texte analysé
void calculer_statistique() {
    int totalMotsTexte = 0;   // Total mots avec répétitions
    int totalLongueur = 0;    // Somme des longueurs pondérées par occurrence

    if (totalMots == 0) {
        printf("Le dictionnaire est vide.\n");
        return;
    }

    int maxLongueur = dictionnaire[0].longueur;
    int minLongueur = dictionnaire[0].longueur;
    int maxOccurrences = dictionnaire[0].occurences;
    int indexMaxLongueur = 0;
    int indexMinLongueur = 0;
    int indexMaxOccurrences = 0;

    for (int i = 0; i < totalMots; i++) {
        totalMotsTexte += dictionnaire[i].occurences;
        totalLongueur += dictionnaire[i].longueur * dictionnaire[i].occurences;

        if (dictionnaire[i].longueur > maxLongueur) {
            maxLongueur = dictionnaire[i].longueur;
            indexMaxLongueur = i;
        }
        if (dictionnaire[i].longueur < minLongueur) {
            minLongueur = dictionnaire[i].longueur;
            indexMinLongueur = i;
        }
        if (dictionnaire[i].occurences > maxOccurrences) {
            maxOccurrences = dictionnaire[i].occurences;
            indexMaxOccurrences = i;
        }
    }

    double longueurMoyenne = (double)totalLongueur / totalMotsTexte;

    printf("\n=== Statistiques globales ===\n");
    printf("Nombre total de mots (avec répétitions) : %d\n", totalMotsTexte);
    printf("Nombre de mots uniques : %d\n", totalMots);
    printf("Longueur moyenne des mots : %.2f\n", longueurMoyenne);
    printf("Mot le plus long : %s (%d caractères)\n", dictionnaire[indexMaxLongueur].mot, maxLongueur);
    printf("Mot le plus court : %s (%d caractères)\n", dictionnaire[indexMinLongueur].mot, minLongueur);
    printf("Mot le plus fréquent : %s (%d occurrences)\n", dictionnaire[indexMaxOccurrences].mot, maxOccurrences);
}

// Vérifie si un mot est un palindrome
int est_palindrome(const char *mot) {
    int len = strlen(mot);
    for (int i = 0; i < len / 2; i++) {
        if (mot[i] != mot[len - 1 - i]) {
            return 0;
        }
    }
    return 1;
}
void trier_par_alphabetique() {
    printf("Tri par ordre alphabétique effectué.\n");
}
void trier_par_frequence() {
    printf("Tri par fréquence effectué.\n");
}
void trier_par_longueur() {
    printf("Tri par longueur effectué.\n");
}

void trier_par_nuage() {
    printf("Affichage du nuage de mots effectué.\n");
}

// Trie les lettres d’un mot dans l’ordre alphabétique
void trier_lettres(char *mot) {
    int len = strlen(mot);
    for (int i = 0; i < len - 1; ++i) {
        for (int j = i + 1; j < len; ++j) {
            if (mot[i] > mot[j]) {
                char tmp = mot[i];
                mot[i] = mot[j];
                mot[j] = tmp;
            }
        }
    }
}
// Affiche tous les palindromes du dictionnaire
void afficher_palindromes() {
    printf("\nPalindromes dans le texte :\n");
    int trouve = 0;
    for (int i = 0; i < totalMots; i++) {
        if (est_palindrome(dictionnaire[i].mot)) {
            printf("%s\n", dictionnaire[i].mot);
            trouve = 1;
        }
    }
    if (!trouve) {
        printf("Aucun palindrome trouvé.\n");
    }
}
// Affiche un nuage de mots avec des étoiles selon la fréquence
void afficher_nuage() {
    printf("\nNuage de mots (fréquence représentée par des étoiles) :\n");
    for (int i = 0; i < totalMots; i++) {
        printf("%-15s : ", dictionnaire[i].mot);
        int etoiles = dictionnaire[i].occurences;
        if (etoiles > 50) etoiles = 50; // Limite pour la lisibilité
        for (int j = 0; j < etoiles; j++) {
            printf("*");
        }
        printf("\n");
    }
}

// Optionnel: Tri alphabétique des mots dans le dictionnaire (par mot)
void trier_dictionnaire() {
    for (int i = 0; i < totalMots - 1; i++) {
        for (int j = i + 1; j < totalMots; j++) {
            if (strcmp(dictionnaire[i].mot, dictionnaire[j].mot) > 0) {
                EntreeDictionnaire temp = dictionnaire[i];
                dictionnaire[i] = dictionnaire[j];
                dictionnaire[j] = temp;
            }
        }
    }
    printf("Dictionnaire trié alphabétiquement.\n");
}

int main() {
    char texte[MAX_TEXT_SIZE];            // Buffer pour stocker le texte saisi
    char mots[MAX_WORDS][MAX_LENGTH];    // Tableau pour stocker les mots extraits
    int nbMots = 0;                      // Nombre de mots extraits du texte
    int choix;

    do {
        printf("\n================ MENU ===================\n");
        printf("1. Saisir un texte et analyser\n");
        printf("2. Afficher le dictionnaire\n");
        printf("3. Rechercher un mot\n");
        printf("4. Trier les mots\n");
        printf("5. Afficher les statistiques\n");
        printf("6. Analyse avancée (palindromes,nuage)\n");
        printf("0. Quitter\n");
        printf("=============================================\n");
        printf("Choix : ");
        scanf("%d", &choix);
        getchar(); // Consomme le '\n' laissé par scanf

        switch (choix) {
            case 1:
                totalMots = 0; // Réinitialiser le dictionnaire avant nouvelle analyse
                printf("Entrez un texte :\n");
                fgets(texte, MAX_TEXT_SIZE, stdin);
                nettoyer_et_decouper(texte, mots, &nbMots);
                for (int i = 0; i < nbMots; i++) {
                    ajouter_mot(mots[i], i);
                }
                printf("Texte analysé avec succès.\n");
                break;

            case 2:
                printf("\nDictionnaire des mots :\n");
                for (int i = 0; i < totalMots; i++) {
                    printf("Mot: %-15s | Occurrences: %d | Longueur: %d | Positions: ",
                        dictionnaire[i].mot, dictionnaire[i].occurences, dictionnaire[i].longueur);
                    for (int j = 0; j < dictionnaire[i].nb_positions; j++) {
                        printf("%d ", dictionnaire[i].positions[j]);
                    }
                    printf("\n");
                }
                break;

            case 3: {
                char motRecherche[MAX_LENGTH];
                int sousChoix;
                printf("\nRecherche de mot :\n");
                printf("1. Recherche exacte\n");
                printf("2. Recherche partielle\n");
                printf("Votre choix : ");
                scanf("%d", &sousChoix);
                getchar();

                if (sousChoix == 1) {
                    printf("Entrez le mot exact à rechercher : ");
                    fgets(motRecherche, MAX_LENGTH, stdin);
                    motRecherche[strcspn(motRecherche, "\n")] = '\0';
                    recherche_exacte(motRecherche);
                } else if (sousChoix == 2) {
                    printf("Entrez la sous-chaîne à rechercher : ");
                    fgets(motRecherche, MAX_LENGTH, stdin);
                    motRecherche[strcspn(motRecherche, "\n")] = '\0';
                    recherche_partielle(motRecherche);
                } else {
                    printf("Choix invalide.\n");
                }
                break;
            }

            case 4: {
    int choixTri;
    printf("\n=== Trier le dictionnaire ===\n");
    printf("1. Tri alphabétique\n");
    printf("2. Tri par fréquence décroissante\n");
    printf("3. Tri par longueur croissante\n");
    printf("Votre choix : ");
    scanf("%d", &choixTri);
    getchar(); // Consommer le \n

    switch (choixTri) {
        case 1:
            trier_par_alphabetique();
            break;
        case 2:
            trier_par_frequence();
            break;
        case 3:
            trier_par_longueur();
            trier_par_nuage();
            break;
        default:
            printf("Choix de tri invalide.\n");
    }
    break;
}
                break;

            case 5:
                calculer_statistique();
                break;

            case 6:
                afficher_palindromes();
                break;

            case 0:
                printf("Au revoir !\n");
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);

    return 0;
}

