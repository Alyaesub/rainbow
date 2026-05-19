#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

/*fonction qui créé une liste de la taille de "list" avec malloc pour allouer uniquement la ram qu'on a besoin
on pointe avec * pour pointer l'emplacement mémoir et pas la liste elle méme
*/
List *list_create(void)
{
  List *list = malloc(sizeof(List));
  if (list == NULL) /* le if sert a vérifier si la ram peut stocker la list et si non renvoie null (gestion d'érreurs)*/
  {
    fprintf(stderr, "Erreur : malloc liste\n");
    return NULL;
  }

  list->head = NULL; /* pas encore de noeud liste vierge */
  list->tail = NULL;
  list->count = 0;

  return list;
}

/*fonction qui ajoute un noeud a la liste (tail)
créé un noeud, copie le hash et le mdp dedans et la met a la suite de la tail*/
void list_append(List *list, const char *password, const char *hash)
{
  /* on créer le nœud */
  Node *node = malloc(sizeof(Node));
  if (node == NULL) /*pareil que pour creat, verifie la place dans la ram */
  {
    fprintf(stderr, "Erreur : malloc node\n");
    return;
  }

  /* on copie password et hash */
  node->password = malloc(strlen(password) + 1); /*le +1 sert a stocke le /0 de fin de string*/
  node->hash = malloc(strlen(hash) + 1);

  if (node->password == NULL || node->hash == NULL) /* vérifie si il ya bien le mdp et le hash*/
  {
    fprintf(stderr, "Erreur : malloc string\n");
    free(node);
    return;
  }

  strcpy(node->password, password);
  strcpy(node->hash, hash);

  /* au départ le noeudd est seul */
  node->prev = NULL;
  node->next = NULL;

  /* Attache à la fin de la liste */
  if (list->tail == NULL)
  {
    /* si la liste est vide ce noeud est le head et la tail */
    list->head = node;
    list->tail = node;
  }
  else
  {
    /* si liste est non vide on accroche après tail */
    node->prev = list->tail;
    list->tail->next = node;
    list->tail = node;
  }

  list->count++;
}

/*fonction qui fait la recherche et la comparaison du hash dans la liste */
Node *list_search(List *list, const char *hash)
{
  /*commence par le début*/
  Node *current = list->head;

  while (current != NULL)
  {
    /* strcmp compare les string
    retourne 0 si elles sont identiques */
    if (strcmp(current->hash, hash) == 0)
    {
      return current; /* return un curent si trouvé et on le recupére dans main*/
    }
    current = current->next; /* noeud suivant */
  }

  return NULL; /* si il a pas trouvé */
}

/* fonctio qui libére l'éspace mémoire apres avoir fini*/
void list_free(List *list)
{
  if (list == NULL)
    return;

  Node *current = list->head;

  while (current != NULL)
  {
    Node *next = current->next; /* sauvegarder l'adresse du noeud suivant avant de free le noeud complet */

    free(current->password); /* libérer le contenu */
    free(current->hash);
    free(current); /* libérer et détruit le noeud */

    current = next; /* passer au suivant grace a la variable plus haut  */
  }

  free(list); /* libérer la liste entiere */
}