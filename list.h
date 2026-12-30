#ifndef LIST_H
#define LIST_H
#include <stdbool.h>
struct listitem
{
    int number;
    char name[80];
    struct listitem *next;
    char author[100];
};
typedef struct listitem *List;
void initlist(List *head);
bool isempty(List *head);
int length(List head);
List getitem(List head, int val);
List getname(List head, const char *s);
void insertfront(List *head, int val);
void insertback(List *head, int val);
void frontname(List *head, const char *s);
void backname(List *head, const char *s);
void destroyItem(List *head, List node);
#endif
