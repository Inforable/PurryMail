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

Address findEmailNode(Tree t, int emailId);
/* Mencari node dengan email.id = emailId */
/* Mengembalikan address node jika ditemukan, NULL jika tidak */

void addReply(Tree *t, Email reply, int parentId);
/* Menambahkan reply sebagai anak dari email dengan id parentId */
/* I.S. Tree t terdefinisi, parentId valid, reply terdefinisi */
/* F.S. reply ditambahkan sebagai anak dari email dengan id parentId */

void collectThread(Tree t, ListDinEmail *thread);
/* Mengumpulkan semua email dalam satu thread ke dalam list */
/* I.S. t terdefinisi, thread sudah diinisialisasi */
/* F.S. thread berisi daftar email dalam urutan DFS */

void getEmailThread(Tree t, int emailId, ListDinEmail *thread);
/* Mendapatkan thread email (email beserta balasan-balasannya) */
/* I.S. Tree t terdefinisi, emailId valid */
/* F.S. thread berisi daftar email dalam satu thread, terurut dari parent ke child */

void displayEmailThread(Tree t, int emailId);
/* Menampilkan thread email dengan format sesuai spesifikasi */
/* I.S. Tree t terdefinisi, emailId valid */
/* F.S. Thread email ditampilkan ke layar */

int countReplies(Tree t, int emailId);
/* Menghitung jumlah balasan dari sebuah email */

int getThreadDepth(Tree t, int emailId);
/* Menghitung kedalaman thread dari sebuah email */
/* Email original memiliki depth 1, balasan pertama depth 2, dst */

void deallocTree(Tree *t);
/* Menghapus semua node pada tree */
/* I.S. Tree t terdefinisi */
/* F.S. Semua node pada tree dihapus dan dikembalikan ke sistem */

#endif