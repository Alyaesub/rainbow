#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{

  /* argc = nombre d'arguments nom du programme compris */
  /* argv = tableau de pointeur vers les string*/

  /* on verifie qu'il y a bien les 3 arguments pour lancer le programme*/
  if (argc < 3)
  {
    fprintf(stderr, "Usage: %s <fichier> <hash1> [hash2]...\n", argv[0]);
    return 1;
  }

  const char *filepath = argv[1];

  FILE *file = fopen(filepath, "r");
  if (file == NULL)
  {
    fprintf(stderr, " Erreur: Impossible d'ouvrir '%s'\n", filepath);
    return 1;
  }

  printf("Fichier '%s' ouvert avec succès.\n", filepath);
  printf("Hashs à chercher :\n");

  for (int i = 2; i < argc; i++)
  {
    printf("  [%d] %s\n", i - 1, argv[i]);
  }

  fclose(file);

  return 0;
}