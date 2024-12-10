#ifndef TREE_H
#define TREE_H

#include "../../boolean.h"
#include "../Email/email.h"
#include "../Matrix/matrix.h"
#include "../Tree/tree.h"
#include "../../../features/notifikasi/notifikasi.h"
#include "../../../features/statusKepentingan/statusKepentingan.h"

typedef struct tNode *Address;
typedef struct tNode
{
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

/* *** Additional Helper Functions *** */
void updateThreadImportance(Tree t, Matrix *importanceMatrix);
/* Mengupdate importance level untuk semua email dalam thread */
/* I.S. Tree t terdefinisi, importanceMatrix terdefinisi */
/* F.S. Importance values diupdate berdasarkan interaksi dalam thread */

boolean isUserInThread(Tree t, int userId);
/* Mengecek apakah user terlibat dalam thread */
/* Mengembalikan true jika user adalah pengirim/penerima dalam thread */

/* *** Fungsi Thread dengan Notifikasi *** */
void addReplyWithNotification(Tree *t, Email reply, int parentId, 
    Matrix *importanceMatrix, NotificationManager *nm);
/* Menambahkan reply sebagai anak dari email dengan id parentId dan membuat notifikasi */
/* I.S. Tree t terdefinisi, parentId valid, reply terdefinisi */
/* F.S. Reply ditambahkan sebagai anak dan notifikasi dibuat jika perlu */

void notifyThreadParticipants(Tree t, Email newEmail, Matrix *importanceMatrix, 
    NotificationManager *nm);
/* Membuat notifikasi untuk semua partisipan dalam thread */
/* I.S. Tree t terdefinisi, newEmail adalah email baru dalam thread */
/* F.S. Notifikasi dibuat untuk semua partisipan yang relevan */

/* *** Fungsi Thread Info untuk Notifikasi *** */
int getThreadDepthForNotification(Tree t, int emailId);
/* Menghitung kedalaman thread untuk format notifikasi */
/* Mengembalikan kedalaman email dalam thread (1 untuk root) */

void collectThreadParticipants(Tree t, int participants[], int *count);
/* Mengumpulkan semua ID pengguna yang terlibat dalam thread */
/* I.S. participants array kosong, count = 0 */
/* F.S. participants berisi unique user IDs, count = jumlah partisipan */


#endif