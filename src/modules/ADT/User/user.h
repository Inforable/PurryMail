/* File: user.h */
#ifndef USER_H
#define USER_H

#include "../../boolean.h"
#include "../MesinKata/mesinkata.h"
#include "../Pengguna/listpengguna.h"
#include "../Tree/tree.h"
#include "../../../features/Init/init.h"
#include "../../../features/notifikasi/notifikasi.h"

extern User *currentUser;
#define CAPACITY_STATIK_U 20

typedef struct
{
   int userId;
   Notifikasi notifications;
} UserNotifications;

typedef struct
{
   UserNotifications notifData[CAPACITY_STATIK_U];
   int neff;
} NotificationManager;

/* *** HANDLER LOGIN/REGISTER dengan NOTIFIKASI *** */
boolean handleLogin(ListPengguna *l, NotificationManager *nm);
/* Menangani proses login dengan tambahan menampilkan notifikasi
   I.S. l dan nm terdefinisi
   F.S. - jika login berhasil: currentUser terisi dan notifikasi ditampilkan
        - jika gagal: mengembalikan false */

boolean handleRegister(ListPengguna *l, NotificationManager *nm);
/* Menangani proses registrasi dengan inisialisasi notifikasi
   I.S. l dan nm terdefinisi
   F.S. - jika registrasi berhasil: user baru ditambahkan dan storage notifikasi diinisialisasi
        - jika gagal: mengembalikan false */

void handleLogout();
/* Menangani proses logout
   I.S. sembarang
   F.S. currentUser = NULL */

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

/* *** NOTIFICATION MANAGER *** */
void CreateNotificationManager(NotificationManager *nm);
/* I.S. nm sembarang
   F.S. Membuat notification manager kosong */

void addUserNotifications(NotificationManager *nm, int userId);
/* I.S. nm terdefinisi
   F.S. Menambahkan storage notifikasi untuk user baru */

Notifikasi *getUserNotifications(NotificationManager *nm, int userId);
/* Mengembalikan pointer ke notifikasi milik userId, NULL jika tidak ditemukan */

/* *** DISPLAY FUNCTIONS *** */
void displayUserNotifications(Notifikasi notif);
/* Menampilkan notifikasi user yang sedang login
   I.S. notif terdefinisi
   F.S. Notifikasi ditampilkan sesuai format */

/* ... (fungsi-fungsi lain yang sudah ada sebelumnya) ... */

/* *** HELPER FUNCTIONS *** */
void cleanupOldNotifications(Notifikasi *notif, int maxAge);
/* Membersihkan notifikasi yang lebih lama dari maxAge (dalam detik)
   I.S. notif terdefinisi
   F.S. Notifikasi lama dihapus dari queue */

#endif