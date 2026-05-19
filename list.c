#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

/*fonction qui créé une liste de la taille de "list" avec malloc pour allouer uniquement la ram qu'on a besoin
on pointe avec * pour pointer l'emplacement mémoir et pas la liste elle méme
*/
List *list_create(void)
{
  List *list = malloc(sizeof(list));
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