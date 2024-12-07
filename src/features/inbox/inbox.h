/* File: inbox.h */
#ifndef INBOX_H
#define INBOX_H

#include "../../modules/boolean.h"
#include "../../modules/ADT/Email/email.h"
#include "../../modules/ADT/MesinKata/mesinkata.h"
#include "../../modules/ADT/Tree/tree.h"
#include "../../modules/ADT/Matrix/matrix.h"
#include "../../modules/ADT/DateTime/datetime.h"
#include "../../modules/ADT/Pengguna/listpengguna.h"

#define DEFAULT_PAGE_SIZE 5
#define MAX_EMAILS 1000

/* Struktur untuk menyimpan daftar email dengan pagination */
typedef struct
{
    Email *emails;   /* Array dinamis untuk menyimpan email */
    int neff;        /* Jumlah email yang efektif */
    int pageSize;    /* Jumlah email per halaman */
    int currentPage; /* Halaman saat ini */
} Inbox;

/* *** SELEKTOR *** */
#define INBOX_EMAILS(i) (i).emails
#define INBOX_NEFF(i) (i).neff
#define INBOX_PAGE_SIZE(i) (i).pageSize
#define INBOX_CURRENT_PAGE(i) (i).currentPage

/* *** KONSTRUKTOR & DESTRUKTOR *** */
void CreateInbox(Inbox *inbox, int pageSize);
/* I.S. inbox belum terinisialisasi, pageSize terdefinisi */
/* F.S. inbox terinisialisasi dengan pageSize yang valid */

void DestroyInbox(Inbox *inbox);
/* I.S. inbox terdefinisi */
/* F.S. semua memori yang dialokasikan untuk inbox dibebaskan */

/* *** OPERASI DASAR INBOX *** */
void AddEmail(Inbox *inbox, Email email);
/* I.S. inbox terdefinisi, email terdefinisi */
/* F.S. email ditambahkan ke inbox, diurutkan berdasarkan timestamp */

void ReadEmail(Inbox *inbox, int emailId, Tree emailThread, Matrix *importanceMatrix, ListPengguna l);
/* I.S. inbox, emailThread, importanceMatrix, dan l terdefinisi, emailId valid */
/* F.S. email ditampilkan dan status read diupdate */

/* *** DISPLAY & NAVIGASI *** */
void DisplayInbox(Inbox *inbox, ListPengguna l);
/* I.S. inbox dan l terdefinisi */
/* F.S. menampilkan daftar email pada halaman saat ini dengan format sesuai spesifikasi */

void DisplayEmptyInbox();
/* I.S. - */
/* F.S. menampilkan pesan inbox kosong sesuai format spesifikasi */

boolean NextPage(Inbox *inbox);
/* Menuju halaman berikutnya jika ada */
/* Mengembalikan true jika berhasil pindah halaman */

boolean PreviousPage(Inbox *inbox);
/* Menuju halaman sebelumnya jika ada */
/* Mengembalikan true jika berhasil pindah halaman */

/* *** UTILITY FUNCTIONS *** */
void sortInboxByTimestamp(Inbox *inbox);
/* I.S. inbox terdefinisi */
/* F.S. email dalam inbox terurut berdasarkan timestamp (terbaru ke terlama) */

boolean validateEmailId(int emailId, Inbox *inbox);
/* Mengembalikan true jika emailId valid untuk inbox yang diberikan */

void getUnreadEmails(Inbox *inbox, Inbox *unread);
/* I.S. inbox terdefinisi, unread belum terdefinisi */
/* F.S. unread berisi email yang belum dibaca dari inbox */

void incrementImportance(Matrix *importanceMatrix, int senderId, int recipientId);
/* Menambah nilai kepentingan antara dua pengguna dalam matriks kepentingan */
/* I.S. : m terdefinisi, fromUser dan toUser adalah ID pengguna yang valid (1..jumlah_pengguna) */
/* F.S. : Nilai kepentingan dari fromUser ke toUser dalam matriks m bertambah 1.
          Jika indeks tidak valid, matriks tidak berubah */

boolean isDatetimeLess(DATETIME dt1, DATETIME dt2);
/* Mengembalikan true jika dt1 lebih kecil dari dt2 */


#endif