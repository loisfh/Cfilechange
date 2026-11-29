#include <stdlib.h>
#include <stdio.h>
#include <string.h>
void main()
{
    FILE *fichier = NULL;
    fichier = fopen("test.txt", "r");
    char *ligne = NULL;
    ligne = malloc(sizeof(char) *256);
    if(fichier == NULL)
    {
        printf("Erreur lors de l'ouverture du fichier\n");
        return;
    }
    else{
        while (fgets(ligne, 256,fichier) != NULL)
        {
            printf("%s", ligne);
        }
        
        
    }
    fclose(fichier);
    free(ligne);
}