#ifndef STACK_H
#define STACK_H

#include "../../boolean.h"
#include "../Email/email.h"

typedef struct
{
    Email info;
} StackElType;

typedef struct node *Address;
typedef struct node
{
    StackElType info;
    Address next;
} Node;

typedef struct
{
    Address top;
} Stack;

/* *** Konstruktor/Kreator *** */
void CreateStack(Stack *s);
/* I.S. sembarang */
/* F.S. Membuat sebuah stack s kosong dengan kondisi sbb: */
/* - top bernilai NULL */

/* *** Predikat Untuk test keadaan KOLEKSI *** */
boolean isStackEmpty(Stack s);
/* Mengirim true jika Stack kosong*/

/* *** Operator untuk mengakses Top Stack *** */
StackElType getTop(Stack s);
/* Mengembalikan nilai top stack s */

/* *** Menambahkan sebuah elemen ke Stack *** */
void push(Stack *s, StackElType x);
/* Menambahkan x sebagai elemen Stack s */
/* I.S. s mungkin kosong, x terdefinisi */
/* F.S. x menjadi Top yang baru, jika alokasi berhasil */
/* Pada dasarnya adalah operasi insertFirst */

/* *** Menghapus sebuah elemen Stack *** */
void pop(Stack *s, StackElType *x);
/* Menghapus Top Stack s */
/* I.S. s tidak kosong */
/* F.S. x adalah nilai elemen Top yang lama, top berkurang */
/* Pada dasarnya adalah operasi deleteFirst */

#endif