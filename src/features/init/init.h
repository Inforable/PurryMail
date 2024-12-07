#include "../../modules/ADT/MesinKata/mesinkata.h"
#include "../../modules/ADT/Pengguna/listpengguna.h"
#include "../../modules/ADT/Email/email.h"
#include "../../modules/ADT/User/user.h"
#include <stdio.h>
#include <sys/stat.h>

int wordToInt(Word w);
/* Mengubah Word menjadi integer
   I.S. w terdefinisi dan berisi string yang merepresentasikan bilangan integer,
        dapat diawali dengan tanda '-' untuk bilangan negatif
   F.S. Mengembalikan nilai integer hasil konversi dari Word w
   Proses:
   - Jika karakter pertama adalah '-', set sign = -1
   - Untuk setiap digit, kalikan hasil sebelumnya dengan 10 dan tambahkan nilai digit
   - Kalikan dengan sign di akhir untuk menangani bilangan negatif */

void cutWord(Word w, char *res);
/* Mengambil string dari Word dan menyimpannya ke array of char
   I.S. w terdefinisi, res adalah array karakter dengan ukuran minimal w.Length + 1
   F.S. res berisi string yang disalin dari w.TabWord dan diakhiri dengan null terminator
        Jika w kosong (w.Length = 0), res berisi string kosong ("") */

void readUmumConfig(char *filename, int *pagination, int *important);
/* Membaca konfigurasi umum dari file
   I.S. filename terdefinisi dan merujuk ke file konfigurasi yang valid,
        pagination dan important sudah dialokasi
   F.S. pagination berisi jumlah maksimum data per halaman
        important berisi jumlah minimal interaksi untuk dianggap penting
        File konfigurasi sudah selesai dibaca
   Proses: Membaca dua baris dari file:
   - Baris pertama untuk nilai pagination
   - Baris kedua untuk nilai important */

void readPenggunaConfig(char *filename, ListPengguna *l);
/* Membaca konfigurasi pengguna dari file
   I.S. filename terdefinisi dan merujuk ke file konfigurasi yang valid,
        l adalah ListPengguna kosong yang sudah diinisialisasi
   F.S. l terisi dengan data pengguna dari file konfigurasi
        Setiap pengguna memiliki:
        - ID (integer)
        - Email (string)
        - Password (string)
   Proses:
   - Baca jumlah pengguna (n) dari baris pertama
   - Untuk setiap pengguna (sebanyak n):
     * Baca ID
     * Baca email
     * Baca password
     * Masukkan ke dalam ListPengguna l */

void readEmailConfig(char *filename, ListDinEmail *le);

void saveUmumConfig(char *filename, int pagination, int important);

void savePenggunaConfig(char *filename, ListPengguna l);

void saveEmailConfig(char *filename, ListDinEmail le);

boolean isExist(char* dirName);

void saveAll(ListPengguna l, ListDinEmail le, int pagination, int important);

void loadAll(ListPengguna *l, ListDinEmail *le, int *pagination, int *important);