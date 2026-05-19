/* pense béte :
Ajout en queue → on a tail donc on va direct au dernier nœud sans tout parcourir
Suppression → on peut relier le précédent et le suivant facilement
Libération mémoire → on peut parcourir à l'envers depuis tail jusqu'à head et free() chaque nœud
*/

#ifndef LIST_H
#define LIST_H

/* struct d'un noeud  */
typedef struct Node
{
  char *password;    /* le mot de passe en pointant avec * on point et utilise la place qui faut et pas les 256 octets*/
  char *hash;        /* son SHA256       */
  struct Node *prev; /* noeud précédent   */
  struct Node *next; /* noeud suivant     */
} Node;

/* struct de la téte de liste et qui point vers la list de noeud (1er et dernier noeud)*/
typedef struct
{
  Node *head; /* premier noeud */
  Node *tail; /* dernier noeud */
  int count;  /* nombre de noeud */
} List;

/* Les fonctions a implémenter */
List *list_create(void);
void list_append(List *list, const char *password, const char *hash);
Node *list_search(List *list, const char *hash);
void list_free(List *list);

#endif