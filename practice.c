#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct point 
{ 
    int x;  
    int y; 
    struct point *next;
}; 

void AddToHead(struct point **head, int x, int y) {
    if (!head) return;

    struct point *ptrIx = (struct point *)malloc(sizeof(struct point));
    if (!ptrIx) return;

    ptrIx->x = x;
    ptrIx->y = y;
    ptrIx->next = *head;
    *head = ptrIx;
}

struct point *addToTail(struct point **list, int x, int y)
{
    struct point *PtrIx = (struct point *)malloc(sizeof(struct point));
    if (PtrIx)
    {
        PtrIx->x = x;
        PtrIx->y = y;
        PtrIx->next = NULL;

        if (*list == NULL)
        {
            *list = PtrIx;
        }
        else
        {
            struct point *current = *list;
            while (current->next != NULL)
            {
                current = current->next;
            }
            current->next = PtrIx;
        }
        return PtrIx;
    }
    return NULL;
}

bool addAfter(struct point *list, int xx, int yy, int x, int y)
{
    struct point *current = list;
    while (current != NULL && (current->x != xx || current->y != yy))
    {
        current = current->next;
    }

    if (current == NULL)
        return false;

    struct point *PtrIx = (struct point *)malloc(sizeof(struct point));
    if (!PtrIx)
        return false;

    PtrIx->x = x;
    PtrIx->y = y;
    PtrIx->next = current->next;
    current->next = PtrIx;
    return true;
}

bool addBefore(struct point **list, int xx, int yy, int x, int y)
{
    if (!list || *list == NULL)
        return false;

    if ((*list)->x == xx && (*list)->y == yy)
    {
        AddToHead(list, x, y);
        return true;
    }

    struct point *current = *list;
    while (current->next != NULL &&
           (current->next->x != xx || current->next->y != yy))
    {
        current = current->next;
    }

    if (current->next == NULL)
        return false;

    struct point *PtrIx = (struct point *)malloc(sizeof(struct point));
    if (!PtrIx)
        return false;

    PtrIx->x = x;
    PtrIx->y = y;
    PtrIx->next = current->next;
    current->next = PtrIx;
    return true;
}

int main()
{
    struct point *head = NULL;
    struct point *el1 = (struct point*)malloc(sizeof(struct point));
    
    head = el1;
    el1->x = 1;
    el1->y = 2;
    el1->next = NULL;

    struct point *el2 = (struct point*)malloc(sizeof(struct point));
    el2->x = 4;
    el2->y = 5;
    el2->next = NULL;

    struct point *el3 = (struct point*)malloc(sizeof(struct point));
    el3->x = 3;
    el3->y = 6;
    el3->next = NULL;

    el1->next = el2;
    el2->next = el3;

    AddToHead(&head, 10, 20);
    addToTail(&head, 7, 8);
    addAfter(head, 4, 5, 99, 99);
    addBefore(&head, 3, 6, 88, 88);

    struct point *ptrIx = head;

    while (ptrIx){
        printf("point(%d, %d)\n", ptrIx->x, ptrIx->y);
        ptrIx = ptrIx->next;
    }

    return 0;
}