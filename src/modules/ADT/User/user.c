/* File: user.c */
#include <stdio.h>
#include "../Email/email.h"
#include "../Pengguna/listpengguna.h"
#include "user.h"

// Definisi variabel global

/* ********** HANDLER LOGIN/REGISTER ********** */
boolean handleRegister(ListPengguna *l, NotificationManager *nm)
{
    // Validasi state awal
    if (isLoggedIn())
    {
        displayAlreadyLoggedInError();
        return false;
    }

    // Input dan validasi email
    Word emailInput = getEmailInput();
    char email[MAX_EMAIL_LENGTH];
    cutWord(emailInput, email);

    if (!validateEmail(l, email, emailInput))
    {
        return false;
    }

    // Input dan validasi password
    Word passwordInput = getPasswordInput();
    char password[MAX_PASSWORD_LENGTH];
    cutWord(passwordInput, password);

    if (!validatePassword(password))
    {
        return false;
    }

    // Buat dan simpan user baru
    if (createAndSaveUser(l, email, password))
    {
        // Inisialisasi notifikasi untuk user baru
        int newUserId = ListPenggunaLength(*l);
        printf("Creating notification queue for new user ID: %d\n", newUserId);
        addUserNotifications(nm, newUserId);

        displayRegisterSuccess(email);
        return true;
    }

    displayRegisterError();
    return false;
}

/* ********** FUNGSI HELPER ********** */
Word getEmailInput()
{
    printf("Masukkan email address:\n>> ");
    return ReadWord();
}

Word getPasswordInput()
{
    printf("Masukkan kata sandi:\n>> ");
    return ReadWord();
}

boolean validateEmail(ListPengguna *l, char *email, Word emailWord)
{
    if (!isValidEmailLength(email))
    {
        printf("\nPanjang email tidak boleh lebih dari %d karakter.\n", MAX_EMAIL_LENGTH - 1);
        return false;
    }

    if (!isValidEmailFormat(email))
    {
        printf("\nFormat email tidak valid.\n");
        return false;
    }

    if (isUserAlreadyExist(*l, emailWord))
    {
        printf("\nMaaf, email address %s sudah terdaftar :(. Harap pilih email address yang lain.\n", email);
        return false;
    }

    return true;
}

boolean validatePassword(char *password)
{
    if (!isValidPasswordLength(password))
    {
        printf("\nPanjang password tidak boleh lebih dari %d karakter.\n", MAX_PASSWORD_LENGTH - 1);
        return false;
    }
    return true;
}

boolean validateCredentials(ListPengguna *l, boolean emailExist, int userID, Word passwordInput)
{
    return emailExist && passwordChecker(userID - 1, *l, passwordInput);
}

boolean createAndSaveUser(ListPengguna *l, char *email, char *password)
{
    if (isFullListPengguna(*l))
    {
        printf("\nMaaf, jumlah pengguna sudah maksimal\n");
        return false;
    }

    // Membuat user baru
    User newUser;
    newUser.id = ListPenggunaLength(*l) + 1;

    // Copy email dengan null terminator
    int i;
    for (i = 0; i < stringLength(email); i++)
    {
        newUser.email[i] = email[i];
    }
    newUser.email[i] = '\0';

    // Copy password dengan null terminator
    for (i = 0; i < stringLength(password); i++)
    {
        newUser.password[i] = password[i];
    }
    newUser.password[i] = '\0';

    // Tambahkan ke list
    insertLastListPengguna(l, newUser);
    return true;
}

/* ********** VALIDASI STATE ********** */

boolean canAccessCommand(Word command)
{
    if (wordStringCompare(command, "REGISTER") ||
        wordStringCompare(command, "LOGIN") ||
        wordStringCompare(command, "QUIT"))
    {
        return !isLoggedIn();
    }
    return isLoggedIn();
}

/* ********** FUNGSI DISPLAY ********** */
void displayLoginSuccess()
{
    printf("\nLogin berhasil, selamat datang di PurryMail!\n");
}

void displayLoginError()
{
    printf("\nEmail atau password yang dimasukkan tidak valid.\n");
}

void displayLogoutSuccess()
{
    printf("\nTerima kasih telah menggunakan PurryMail!\n");
}

void displayRegisterSuccess(char *email)
{
    printf("\nAkun dengan email address %s berhasil didaftarkan! Silahkan gunakan perintah LOGIN untuk mengakses fitur-fitur PurryMail\n", email);
}

void displayRegisterError()
{
    printf("\nRegistrasi gagal. Silakan coba lagi.\n");
}

void displayNotLoggedInError()
{
    printf("\nAnda belum login sehingga tidak bisa melakukan logout. Login dulu yuuuuu :3\n");
}

void CreateNotificationManager(NotificationManager *nm)
{
    nm->neff = 0;
    for (int i = 0; i < CAPACITY_STATIK; i++)
    {
        nm->notifData[i].userId = -1;
        CreateNotifikasi(&(nm->notifData[i].notifications));
    }
}

void addUserNotifications(NotificationManager *nm, int userId)
{
    if (nm->neff < CAPACITY_STATIK)
    {
        nm->notifData[nm->neff].userId = userId;
        CreateNotifikasi(&(nm->notifData[nm->neff].notifications));
        nm->neff++;
    }
}

Notifikasi *getUserNotifications(NotificationManager *nm, int userId)
{
    for (int i = 0; i < nm->neff; i++)
    {
        if (nm->notifData[i].userId == userId)
        {
            return &(nm->notifData[i].notifications);
        }
    }
    return NULL;
}

void displayUserNotifications(Notifikasi notif)
{
    if (isNotifikasiEmpty(notif))
    {
        printf("\nTidak ada notifikasi.\n");
        return;
    }

    printf("\nNotifikasi:\n");

    // Buat temporary notifikasi untuk menampilkan
    Notifikasi tempNotif = notif;
    while (!isNotifikasiEmpty(tempNotif))
    {
        Notification currentNotif;
        dequeueNotifikasi(&tempNotif, &currentNotif);

        // Gunakan DATETIME yang sudah ada
        DATETIME notifTime;
        GetCurrentDATETIME(&notifTime); // Untuk timestamp saat ini

        // Format waktu
        printf("%04d-%02d-%02d %02d:%02d:%02d ",
               GetYear(notifTime),
               GetMonth(notifTime),
               GetDay(notifTime),
               GetHour(notifTime),
               GetMinute(notifTime),
               GetSecond(notifTime));

        // Tampilkan tag [IMPORTANT] jika importance melebihi threshold
        if (currentNotif.importance >= MIN_INTERACTION_THRESHOLD)
        {
            printf("[IMPORTANT] ");
        }

        // Tampilkan subject
        printf("%s\n", currentNotif.subject);
    }
}

/* *** HELPER FUNCTIONS IMPLEMENTATION *** */
void cleanupOldNotifications(Notifikasi *notif, int maxAge)
{
    if (isNotifikasiEmpty(*notif))
    {
        return;
    }

    time_t currentTime = time(NULL);
    Notifikasi tempNotif;
    CreateNotifikasi(&tempNotif);

    // Pindahkan semua notifikasi yang masih valid ke tempNotif
    while (!isNotifikasiEmpty(*notif))
    {
        Notification currentNotif;
        dequeueNotifikasi(notif, &currentNotif);

        // Cek umur notifikasi
        if (currentTime - currentNotif.time <= maxAge)
        {
            enqueueNotifikasi(&tempNotif, currentNotif);
        }
    }

    // Kembalikan notifikasi valid ke notif asli
    while (!isNotifikasiEmpty(tempNotif))
    {
        Notification currentNotif;
        dequeueNotifikasi(&tempNotif, &currentNotif);
        enqueueNotifikasi(notif, currentNotif);
    }
}