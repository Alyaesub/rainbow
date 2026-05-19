#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sha256.h"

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

  /*on ouvre le fichier*/
  FILE *file = fopen(filepath, "rb"); /*mettre en rb */
  if (file == NULL)
  {
    fprintf(stderr, " Erreur: Impossible d'ouvrir '%s'\n", filepath);
    return 1;
  }

  printf("Fichier '%s' ouvert avec succès.\n", filepath);
  printf("Hashs à chercher :\n");

  char line[256];
  char hash[SHA256_HEX_LEN];
  int count = 0;

  /*boucle qui lis chauqe ligne et la met dans line, arrivé a null elle stop*/
  while (fgets(line, sizeof(line), file) != NULL)
  {

    /* supprimer le '\n' ou le \r si il y en a pour avoir le bon hash */
    line[strcspn(line, "\r\n")] = '\0';

    /* calculer le SHA256 */
    compute_sha256(line, hash);

    /* afficher les 5 premières lignes pour vérifier */
    if (count < 5)
    {
      printf("password: %-20s  sha256: %s\n", line, hash);
    }

    count++;
  }

  printf("\nTotal lu : %d mots de passe\n", count);

  /*on boucle sur les arguments*/
  for (int i = 2; i < argc; i++)
  {
    printf("  [%d] %s\n", i - 1, argv[i]);
  }

  fclose(file);

  return 0;
}