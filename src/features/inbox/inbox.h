#ifndef INBOX_H
#define INBOX_H

#include "../../modules/boolean.h"
#include "../../modules/ADT/Email/email.h"
#include "../../modules/ADT/MesinKata/mesinkata.h"
#include "../../modules/ADT/Pengguna/listpengguna.h"

/* Struktur untuk menyimpan daftar email dengan pagination */
typedef struct {
    Email *emails;  /* Array dinamis untuk menyimpan email */
    int neff;       /* Jumlah email yang efektif */
    int totalPage;  /* Total halaman */
    int currentPage;/* Halaman saat ini */
    int pageSize;   /* Jumlah email per halaman */
} Inbox;

/* ********* AKSES (Selektor) ********* */
/* Jika inbox adalah Inbox, maka akses elemen : */
#define INBOX_EMAILS(inbox) (inbox).emails
#define INBOX_NEFF(inbox) (inbox).neff
#define INBOX_TOTAL_PAGE(inbox) (inbox).totalPage
#define INBOX_CURRENT_PAGE(inbox) (inbox).currentPage
#define INBOX_PAGE_SIZE(inbox) (inbox).pageSize

/* *** KONSTRUKTOR *** */
/* Inisialisasi inbox dengan ukuran halaman tertentu */
/* I.S. inbox belum terinisialisasi, pageSize terdefinisi */ 
/* F.S. inbox terinisialisasi dengan kapasitas awal 10 email, halaman saat ini 1, dan ukuran halaman pageSize */
void CreateInbox(Inbox *inbox, int pageSize);

/* Menambahkan email ke dalam inbox */
/* I.S. inbox terdefinisi, email terdefinisi */
/* F.S. email ditambahkan ke dalam inbox, kapasitas array bertambah jika penuh */
void AddEmail(Inbox *inbox, Email email);

/* *** OPERATOR *** */
/* Menampilkan daftar email di inbox pada halaman saat ini */
/* I.S. inbox terdefinisi, halaman saat ini terdefinisi */
/* F.S. daftar email pada halaman saat ini ditampilkan ke layar */
void DisplayInbox(Inbox *inbox);

/* Menampilkan halaman berikutnya dari daftar email */
/* I.S. inbox terdefinisi, halaman saat ini terdefinisi */
/* F.S. halaman berikutnya ditampilkan jika ada, halaman saat ini bertambah 1 */
void NextPage(Inbox *inbox);

/* Menampilkan halaman sebelumnya dari daftar email */
/* I.S. inbox terdefinisi, halaman saat ini terdefinisi */
/* F.S. halaman sebelumnya ditampilkan jika ada, halaman saat ini berkurang 1 */
void PreviousPage(Inbox *inbox);

/* Membaca email berdasarkan ID dan menampilkan isinya */
/* I.S. inbox terdefinisi, emailID terdefinisi */
/* F.S. email dengan ID emailID ditampilkan ke layar, status email berubah menjadi "Read" */
void ReadEmail(Inbox *inbox, int emailID);

#endif // INBOX_H