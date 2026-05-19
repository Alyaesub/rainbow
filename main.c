#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sha256.h"
#include "list.h"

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

  /*Créé la liste*/
  List *list = list_create();
  if (list == NULL)
  {
    return 1;
  }

  printf("Chargement de %s...\n", filepath);

  /*Lire et remplire la liste
  variable créé pour la liste
  */
  char line[256];
  char hash[SHA256_HEX_LEN];

  /*boucle qui lis chauqe ligne et la met dans line, arrivé a null elle stop*/
  while (fgets(line, sizeof(line), file) != NULL)
  {
    /* supprimer le '\n' ou le \r si il y en a pour avoir le bon hash */
    line[strcspn(line, "\r\n")] = '\0';
    /* calculer le SHA256 */
    compute_sha256(line, hash);
    /*créé le noeud*/
    list_append(list, line, hash);
  }

  printf("Total chargé : %d mots de passe\n\n", list->count);
  fclose(file);

  /*on boucle sur les arguments pour cherhcer le hash donné en cli*/
  for (int i = 2; i < argc; i++)
  {
    printf("  [%d] %s\n", i - 1, argv[i]);

    Node *result = list_search(list, argv[i]);

    if (result != NULL)
    {
      printf("  ✅ Trouvé : %s\n\n", result->password);
    }
    else
    {
      printf("  ❌ Non trouvé\n\n");
    }
  }

  /* libére la mémoire*/
  list_free(list);

  return 0;
}