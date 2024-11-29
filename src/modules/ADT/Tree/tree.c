#include <stdio.h>
#include <stdlib.h>
#include "tree.h"

/* *** Konstruktor *** */
void CreateTree(Tree *t) {
    *t = NULL;
}

Address newNode(Email val) {
    Address p = (Address)malloc(sizeof(Node));
    if (p != NULL) {
        p->info = val;
        p->firstChild = NULL;
        p->nextSibling = NULL;
    }
    return p;
}

/* *** Primitif-primitif *** */
boolean isTreeEmpty(Tree t) {
    return t == NULL;
}