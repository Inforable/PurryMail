#ifndef INIT_H
#define INIT_H

#include "../../modules/ADT/MesinKata/mesinkata.h"
#include "../../modules/ADT/Pengguna/listpengguna.h"
#include "../../modules/ADT/Email/email.h"
#include "../../modules/ADT/User/user.h"
#include "../../modules/ADT/Tree/tree.h"
#include "../../modules/ADT/Matrix/matrix.h"
#include "../../features/notifikasi/notifikasi.h"
#include <stdio.h>
#include <sys/stat.h>

/* Helper Functions */
int wordToInt(Word w);
/* Mengubah Word menjadi integer */

void cutWord(Word w, char *res);
/* Mengambil string dari Word dan menyimpannya ke array of char */

/* Config Reading Functions */
void readUmumConfig(char *filename, int *pagination, int *important);
/* Membaca konfigurasi umum dari file */

void readPenggunaConfig(char *filename, ListPengguna *l);
/* Membaca konfigurasi pengguna dari file */

void readEmailConfig(char *filename, ListDinEmail *le, Tree *emailThread);
/* Membaca konfigurasi email dari file dan membangun tree email */

/* Config Saving Functions */
void saveUmumConfig(char *filename, int pagination, int important);
/* Menyimpan konfigurasi umum ke file */

void savePenggunaConfig(char *filename, ListPengguna l);
/* Menyimpan konfigurasi pengguna ke file */

void saveEmailConfig(char *filename, ListDinEmail le, Tree emailThread);
/* Menyimpan konfigurasi email dan tree ke file */

/* File System Functions */
boolean isExist(char* dirName);
/* Mengecek keberadaan direktori */

/* Main Save/Load Functions */
void saveAll(ListPengguna l, ListDinEmail le, Tree emailThread, Matrix importanceMatrix,
            NotificationManager nm, int pagination, int important);
/* Menyimpan seluruh state program ke file-file konfigurasi */

void loadAll(ListPengguna *l, ListDinEmail *le, Tree *emailThread, Matrix *importanceMatrix,
            NotificationManager *nm, int *pagination, int *important);
/* Memuat seluruh state program dari file-file konfigurasi */

#endif