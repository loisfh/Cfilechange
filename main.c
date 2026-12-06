#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    FILE *fichier = fopen("test.txt", "r");
    if (fichier == NULL)
    {
        printf("Erreur lors de l'ouverture du fichier\n");
        return 1;
    }

    char *ligne = malloc(sizeof(char) * 256);
    if (ligne == NULL)
    {
        fclose(fichier);
        return 1;
    }

    char *total = NULL;       // Chaîne qui va accumuler tout le texte
    size_t taille_totale = 0; // Nombre de caractères déjà stockés (sans le '\0')

    while (fgets(ligne, 256, fichier) != NULL)
    {
        printf("%s", ligne);

        size_t len = strlen(ligne);

        // On agrandit 'total' pour accueillir la nouvelle ligne + le '\0' final
        char *temp = realloc(total, taille_totale + len + 1);
        if (temp == NULL)
        {
            printf("Erreur d'allocation mémoire\n");
            free(total);
            free(ligne);
            fclose(fichier);
            return 1;
        }
        total = temp;

        // On copie 'ligne' (y compris son '\0') juste après les caractères existants
        memcpy(total + taille_totale, ligne, len + 1);
        taille_totale += len;
    }

    printf("\n--- Contenu complet concaténé ---\n%s\n", total != NULL ? total : "");

    fclose(fichier);
    free(ligne);
    free(total); // Ne pas oublier de libérer 'total'
    return 0;
}
