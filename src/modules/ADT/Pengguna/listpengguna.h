#ifndef ListPengguna_H
#define ListPengguna_H

#include "../../boolean.h"
#include "../MesinKata/mesinkata.h"
#include "../Email/email.h"

#define CAPACITY_STATIK 20
#define IDX_MIN_STATIK 0
#define IDX_UNDEF_STATIK -1
#define MARK_STATIK -6969
#define MAX_EMAIL_LENGTH 256
#define MAX_PASSWORD_LENGTH 21

typedef struct
{
       int id;                             // id pengguna
       char email[MAX_EMAIL_LENGTH];       // email pengguna
       char password[MAX_PASSWORD_LENGTH]; // nama pengguna
} User;

typedef int IdxType;
typedef struct
{
       User contents[CAPACITY_STATIK];
} ListPengguna;

/* ********** KONSTRUKTOR ********** */
/* Konstruktor : create List kosong  */
void CreateListPengguna(ListPengguna *l);
/* I.S. l sembarang */
/* F.S. Terbentuk List l kosong dengan kapasitas CAPACITY_STATIK */
/* Proses: Inisialisasi semua elemen List l dengan MARK_STATIK */

/* ********** SELEKTOR (TAMBAHAN) ********** */
/* *** Banyaknya elemen *** */
int ListPenggunaLength(ListPengguna l);
/* Mengirimkan banyaknya elemen efektif List */
/* Mengirimkan nol jika List kosong */

/* *** Selektor INDEKS *** */
IdxType getFirstIdxListPengguna(ListPengguna l);
/* Prekondisi : List l tidak kosong */
/* Mengirimkan indeks elemen l pertama */
IdxType getLastIdxListPengguna(ListPengguna l);
/* Prekondisi : List l tidak kosong */
/* Mengirimkan indeks elemen l terakhir */

/* ********** Test Indeks yang valid ********** */
boolean isIdxValidListPengguna(ListPengguna l, IdxType i);
/* Mengirimkan true jika i adalah indeks yang valid utk kapasitas List l */
/* yaitu antara indeks yang terdefinisi utk container*/
boolean isIdxEffListPengguna(ListPengguna l, IdxType i);
/* Mengirimkan true jika i adalah indeks yang terdefinisi utk List l */
/* yaitu antara 0..length(l)-1 */

/* ********** TEST KOSONG/PENUH ********** */
/* *** Test List kosong *** */
boolean isEmptyListPengguna(ListPengguna l);
/* Mengirimkan true jika List l kosong, mengirimkan false jika tidak */
/* *** Test List penuh *** */
boolean isFullListPengguna(ListPengguna l);
/* Mengirimkan true jika List l penuh, mengirimkan false jika tidak */

/* ********** BACA dan TULIS dengan INPUT/OUTPUT device ********** */
/* *** Mendefinisikan isi List dari pembacaan *** */
void readListPengguna(ListPengguna *l);
/* I.S. l sembarang */
/* F.S. List l terdefinisi */
/* Proses: membaca banyaknya elemen l dan mengisi nilainya */
/* 1. Baca banyaknya elemen diakhiri enter, misalnya n */
/*    Pembacaan diulangi sampai didapat n yang benar yaitu 0 <= n <= CAPACITY_STATIK */
/*    Jika n tidak valid, tidak diberikan pesan kesalahan */
/* 2. Jika 0 < n <= CAPACITY_STATIK; Lakukan n kali:
          Baca elemen mulai dari indeks 0 satu per satu diakhiri enter */
/*    Jika n = 0; hanya terbentuk List kosong */
void printListPengguna(ListPengguna l);
/* Proses : Menuliskan isi List dengan traversal, List ditulis di antara kurung
   siku; antara dua elemen dipisahkan dengan separator "koma", tanpa tambahan
   karakter di depan, di tengah, atau di belakang, termasuk spasi dan enter */
/* I.S. l boleh kosong */
/* F.S. Jika l tidak kosong: [e1,e2,...,en] */
/* Contoh : jika ada tiga elemen bernilai 1, 20, 30 akan dicetak: [1,20,30] */
/* Jika List kosong : menulis [] */

/* ********** SEARCHING ********** */
/* ***  Perhatian : List boleh kosong!! *** */
int indexOfListPengguna(ListPengguna l, User val);
/* Search apakah ada elemen List l yang bernilai val */
/* Jika ada, menghasilkan indeks i terkecil, dengan ELMT(l,i) = val */
/* Jika tidak ada atau jika l kosong, mengirimkan IDX_UNDEF_STATIK */
/* Skema Searching yang digunakan bebas */

/* ********** MENAMBAH ELEMEN ********** */
/* *** Menambahkan elemen terakhir *** */
void insertFirstListPengguna(ListPengguna *l, User val);
/* Proses: Menambahkan val sebagai elemen pertama List */
/* I.S. List l boleh kosong, tetapi tidak penuh */
/* F.S. val adalah elemen pertama l yang baru */
/* *** Menambahkan elemen pada index tertentu *** */
void insertAtListPengguna(ListPengguna *l, User val, IdxType idx);
/* Proses: Menambahkan val sebagai elemen pada index idx List */
/* I.S. List l tidak kosong dan tidak penuh, idx merupakan index yang valid di l */
/* F.S. val adalah elemen yang disisipkan pada index idx l */
/* *** Menambahkan elemen terakhir *** */
void insertLastListPengguna(ListPengguna *l, User val);
/* Proses: Menambahkan val sebagai elemen terakhir List */
/* I.S. List l boleh kosong, tetapi tidak penuh */
/* F.S. val adalah elemen terakhir l yang baru */

/* ********** MENGHAPUS ELEMEN ********** */
/* *** Menghapus elemen pertama *** */
void deleteFirstListPengguna(ListPengguna *l, User *val);
/* Proses : Menghapus elemen pertama List */
/* I.S. List tidak kosong */
/* F.S. val adalah nilai elemen pertama l sebelum penghapusan, */
/*      Banyaknya elemen List berkurang satu */
/*      List l mungkin menjadi kosong */
/* *** Menghapus elemen pada index tertentu *** */
void deleteAtListPengguna(ListPengguna *l, User *val, IdxType idx);
/* Proses : Menghapus elemen pada index idx List */
/* I.S. List tidak kosong, idx adalah index yang valid di l */
/* F.S. val adalah nilai elemen pada index idx l sebelum penghapusan, */
/*      Banyaknya elemen List berkurang satu */
/*      List l mungkin menjadi kosong */
/* *** Menghapus elemen terakhir *** */
void deleteLastListPengguna(ListPengguna *l, User *val);
/* Proses : Menghapus elemen terakhir List */
/* I.S. List tidak kosong */
/* F.S. val adalah nilai elemen terakhir l sebelum penghapusan, */
/*      Banyaknya elemen List berkurang satu */
/*      List l mungkin menjadi kosong */

boolean isUserAlreadyExist(ListPengguna l, Word username);
/* Mengecek apakah username/email sudah terdaftar dalam sistem
  I.S. : l terdefinisi, username terdefinisi
  F.S. : mengembalikan true jika username sudah ada dalam list l,
         false jika belum ada */

void findEmailID(Word emailInput, ListPengguna *l, int *userID, boolean *emailExist);
/* Mencari ID pengguna berdasarkan email
  I.S. : emailInput terdefinisi, l terdefinisi
  F.S. : userID berisi indeks pengguna jika ditemukan (IDX_UNDEF_STATIK jika tidak ditemukan)
         emailExist berisi true jika email ditemukan, false jika tidak */

boolean passwordChecker(int userID, ListPengguna l, Word passwordInput);
/* Memverifikasi password untuk user dengan ID tertentu
  I.S. : userID valid (ada dalam list), l terdefinisi, passwordInput terdefinisi
  F.S. : mengembalikan true jika password sesuai dengan yang tersimpan,
         false jika tidak sesuai */

boolean isValidEmailLength(char *email);
/* Mengecek apakah panjang email valid (kurang dari 255 karakter)
  I.S. : email terdefinisi
  F.S. : mengembalikan true jika panjang email valid (< 255 karakter),
         false jika tidak valid */

boolean isValidPasswordLength(char *password);
/* Mengecek apakah panjang password valid (kurang dari 20 karakter)
  I.S. : password terdefinisi
  F.S. : mengembalikan true jika panjang password valid (< 20 karakter),
         false jika tidak valid  */

boolean isValidEmailFormat(char *email);
/* Memvalidasi format email sesuai regex ^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$
  I.S. : email terdefinisi
  F.S. : mengembalikan true jika format email valid sesuai kriteria:
         - Local part (sebelum @) hanya boleh berisi huruf, angka, dan karakter ._%+-
         - Domain (antara @ dan .) hanya boleh berisi huruf, angka, dan hyphen (-)
         - TLD (setelah .) hanya boleh berisi huruf dan minimal 2 karakter
         - Tidak boleh ada bagian yang kosong
         mengembalikan false jika format tidak valid */

void intToUserID(int id, char *userID);
/* Mengubah ID pengguna dari integer menjadi string dengan format "USERXXX"
      dengan XXX adalah id dengan leading zeros
      contoh: id = 1 -> "USER001"
             id = 12 -> "USER012"
             id = 100 -> "USER100"
   I.S. id adalah bilangan integer positif antara 1..CAPACITY_STATIK,
        userID adalah array karakter dengan ukuran minimal 8
   F.S. userID berisi string dengan format "USERXXX" dimana XXX adalah
        id dengan leading zeros */

int emailToId(ListPengguna l, char *email);
/* Mengubah email menjadi ID pengguna
   I.S. l terdefinisi, email adalah string valid
   F.S. Mengembalikan ID pengguna jika email ditemukan,
        mengembalikan EMAIL_MARK jika tidak ditemukan */

void idToEmail(ListPengguna l, int id, char *email);
/* Mengubah ID menjadi email pengguna
   I.S. l terdefinisi, id valid, email adalah array karakter dengan ukuran cukup
   F.S. email berisi alamat email pengguna dengan id yang sesuai
        Jika id tidak ditemukan, email berisi string kosong */

void getUserEmail(ListPengguna l, int userId, char *email);
/* Mendapatkan email user berdasarkan ID
   I.S. l terdefinisi, userId valid, email adalah array char dengan ukuran cukup
   F.S. email berisi alamat email user dengan userId yang sesuai */

#endif