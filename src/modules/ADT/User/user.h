/* File: user.h */
#ifndef USER_H
#define USER_H

#include "../ADT/MesinKata/mesinkata.h"
#include "../ADT/Pengguna/listpengguna.h"
#include "../../boolean.h"
#include "../../features/Init/init.h"

extern User *currentUser;

/* ********** HANDLER LOGIN/REGISTER ********** */
boolean handleRegister(ListPengguna *l);
/* Menangani proses registrasi dari input pengguna
   I.S. l terdefinisi
   F.S. - jika registrasi berhasil:
          * pengguna baru ditambahkan ke l
          * mengembalikan true
          - jika gagal: mengembalikan false
   Proses:
   1. Meminta input email dan password
   2. Validasi:
      - Email belum terdaftar
      - Format email valid
      - Panjang email valid
      - Panjang password valid
   3. Jika valid, tambahkan pengguna baru ke list */

boolean handleLogin(ListPengguna *l);
/* Menangani proses login dari input pengguna
   I.S. l terdefinisi
   F.S. - jika login berhasil:
          * currentUser terisi dengan user yang login
          * mengembalikan true
          - jika gagal: mengembalikan false
   Proses:
   1. Meminta input email dan password
   2. Validasi:
      - Email terdaftar
      - Password sesuai
   3. Jika valid, set currentUser */

void handleLogout();
/* Menangani proses logout pengguna
   I.S. sembarang
   F.S. - jika berhasil: currentUser = NULL
        - jika gagal: tampilkan pesan error */

/* ********** FUNGSI HELPER ********** */
Word getEmailInput();
/* Meminta input email dari pengguna
   I.S. sembarang
   F.S. mengembalikan Word berisi email yang diinput */

Word getPasswordInput();
/* Meminta input password dari pengguna
   I.S. sembarang
   F.S. mengembalikan Word berisi password yang diinput */

boolean validateEmail(ListPengguna *l, char *email, Word emailWord);
/* Memvalidasi email yang diinput
   I.S. l terdefinisi, email dan emailWord terdefinisi
   F.S. mengembalikan true jika email valid:
        - Format sesuai (menggunakan isValidEmailFormat)
        - Panjang sesuai (menggunakan isValidEmailLength)
        - Belum terdaftar (menggunakan isUserAlreadyExist)
        mengembalikan false jika tidak valid */

boolean validatePassword(char *password);
/* Memvalidasi password yang diinput
   I.S. password terdefinisi
   F.S. mengembalikan true jika password valid:
        - Panjang sesuai (menggunakan isValidPasswordLength)
        mengembalikan false jika tidak valid */

boolean validateCredentials(ListPengguna *l, boolean emailExist, int userID, Word passwordInput);
/* Memvalidasi kredensial login
   I.S. l terdefinisi, emailExist, userID, dan passwordInput terdefinisi
   F.S. mengembalikan true jika kredensial valid:
        - Email ada (emailExist true)
        - Password sesuai (menggunakan passwordChecker)
        mengembalikan false jika tidak valid */

boolean createAndSaveUser(ListPengguna *l, char *email, char *password);
/* Membuat dan menyimpan user baru ke dalam list
   I.S. l terdefinisi, email dan password valid
   F.S. - User baru ditambahkan ke l
        - Mengembalikan true jika berhasil
        - Mengembalikan false jika gagal */

void setCurrentUser(ListPengguna *l, int userID);
/* Mengatur user yang sedang login
   I.S. l terdefinisi, userID valid
   F.S. currentUser menunjuk ke user dengan ID yang sesuai */

/* ********** VALIDASI STATE ********** */
boolean isLoggedIn();
/* Mengecek apakah ada user yang sedang login
   Mengembalikan true jika ada (currentUser != NULL)
   Mengembalikan false jika tidak ada */

boolean canAccessCommand(Word command);
/* Mengecek apakah command dapat diakses dalam state saat ini
   I.S. command terdefinisi
   F.S. mengembalikan true jika command dapat diakses:
        - Untuk REGISTER, LOGIN, QUIT: hanya jika tidak ada user login
        - Untuk command lain: hanya jika ada user login */

/* ********** FUNGSI DISPLAY ********** */
void displayLoginSuccess();
/* Menampilkan pesan sukses login
   I.S. sembarang
   F.S. Pesan sukses login ditampilkan ke layar */

void displayLoginError();
/* Menampilkan pesan error login
   I.S. sembarang
   F.S. Pesan error login ditampilkan ke layar */

void displayLogoutSuccess();
/* Menampilkan pesan sukses logout
   I.S. sembarang
   F.S. Pesan sukses logout ditampilkan ke layar */

void displayRegisterSuccess(char *email);
/* Menampilkan pesan sukses registrasi
   I.S. email terdefinisi
   F.S. Pesan sukses registrasi ditampilkan ke layar */

void displayRegisterError();
/* Menampilkan pesan error registrasi
   I.S. sembarang
   F.S. Pesan error registrasi ditampilkan ke layar */

void displayNotLoggedInError();
/* Menampilkan pesan error ketika mencoba mengakses fitur tanpa login
   I.S. sembarang
   F.S. Pesan error tidak login ditampilkan ke layar */

void displayAlreadyLoggedInError();
/* Menampilkan pesan error ketika mencoba login/register saat sudah login
   I.S. sembarang
   F.S. Pesan error sudah login ditampilkan ke layar */

#endif