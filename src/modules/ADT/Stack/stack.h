/* File: stack.h */
#ifndef STACK_H
#define STACK_H

#include "../../boolean.h"
#include "../Email/email.h"

#define IDX_UNDEF_STACK -1
#define STACK_CAPACITY 100

typedef Email StackElType;

typedef struct
{
    StackElType buffer[STACK_CAPACITY];
    int idxTop;
} Stack;

/* *** Konstruktor/Kreator *** */
void CreateStack(Stack *s);
/* I.S. sembarang; */
/* F.S. Membuat sebuah stack s kosong dengan kondisi sbb: */
/* - Index top bernilai IDX_UNDEF */
/* Proses : Melakukan alokasi dan membuat stack kosong */

/* *** Validator *** */
boolean isEmpty(Stack s);
/* Mengirim true jika s kosong: lihat definisi di atas */
boolean isFull(Stack s);
/* Mengirim true jika tabel penampung nilai s stack penuh */

/* *** Primitif Add/Delete *** */
void Push(Stack *s, StackElType val);
/* Menambahkan val sebagai elemen Stack s */
/* I.S. s mungkin kosong, tabel penampung elemen stack TIDAK penuh */
/* F.S. val menjadi TOP yang baru,IDX_TOP bertambah 1 */

boolean Pop(Stack *s, StackElType *val);
/* Menghapus val dari Stack s */
/* I.S. s tidak mungkin kosong */
/* F.S. val adalah nilai elemen TOP yang lama, IDX_TOP berkurang 1 */
/* Mengembalikan true jika berhasil pop, false jika stack kosong */

/* *** Operator Tambahan untuk UNDO/REDO *** */
boolean Peek(Stack s, StackElType *val);
/* Mengambil nilai TOP stack tanpa menghapusnya */
/* I.S. s tidak mungkin kosong */
/* F.S. val berisi nilai TOP stack */
/* Mengembalikan true jika berhasil, false jika stack kosong */

void clearStack(Stack *s);
/* Mengosongkan stack */
/* I.S. s terdefinisi */
/* F.S. s kosong, idxTop = IDX_UNDEF */

int stackLength(Stack s);
/* Mengembalikan jumlah elemen stack */
/* I.S. s terdefinisi */
/* F.S. mengembalikan jumlah elemen di stack */

#endif