/* File: tree.h */
#ifndef TREE_H
#define TREE_H

#include "../boolean.h"
#include "../ADT/Email/email.h"

typedef struct tNode* Address;
typedef struct tNode {
    Email info;
    Address firstChild;
    Address nextSibling;
} Node;

typedef Address Tree;

/* *** Konstruktor *** */
void CreateTree(Tree *t);
/* I.S. sembarang */
/* F.S. Menghasilkan pohon kosong */

Address newNode(Email val);
/* Menghasilkan address hasil alokasi sebuah node dengan info val */
/* Jika alokasi berhasil, maka address tidak NULL */
/* Jika alokasi gagal, mengembalikan NULL */

/* *** Primitif-primitif yang harus direalisasikan *** */
boolean isTreeEmpty(Tree t);
/* Mengembalikan true jika pohon kosong */

#endif