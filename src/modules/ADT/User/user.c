/* File: user.c */
#include <stdio.h>
#include "../Pengguna/listpengguna.h"
#include "user.h"


// Definisi variabel global
User* currentUser = NULL;

/* ********** HANDLER LOGIN/REGISTER ********** */
boolean handleLogin(ListPengguna *l, NotificationManager *nm) {
    // Validasi state awal
    if (isLoggedIn()) {
        displayAlreadyLoggedInError();
        return false;
    }

    // Input dan validasi email dan password
    Word emailInput = getEmailInput();
    Word passwordInput = getPasswordInput();

    // Validasi kredensial
    int userID;
    boolean emailExist;
    findEmailID(emailInput, l, &userID, &emailExist);

    if (!validateCredentials(l, emailExist, userID, passwordInput)) {
        displayLoginError();
        return false;
    }

    // Set current user
    setCurrentUser(l, userID);

    // Tampilkan pesan sukses login
    displayLoginSuccess();

    // Dapatkan dan tampilkan notifikasi user
    Notifikasi* userNotif = getUserNotifications(nm, userID);
    if (userNotif != NULL) {
        // Bersihkan notifikasi lama (lebih dari 7 hari)
        cleanupOldNotifications(userNotif, 7 * 24 * 3600);
        
        // Tampilkan notifikasi
        displayUserNotifications(*userNotif);
    }

    return true;
}

boolean handleRegister(ListPengguna *l, NotificationManager *nm) {
    // Validasi state awal
    if (isLoggedIn()) {
        displayAlreadyLoggedInError();
        return false;
    }

    // Input dan validasi email
    Word emailInput = getEmailInput();
    char email[MAX_EMAIL_LENGTH];
    cutWord(emailInput, email);
    
    if (!validateEmail(l, email, emailInput)) {
        return false;
    }

    // Input dan validasi password
    Word passwordInput = getPasswordInput();
    char password[MAX_PASSWORD_LENGTH];
    cutWord(passwordInput, password);

    if (!validatePassword(password)) {
        return false;
    }

    // Buat dan simpan user baru
    if (createAndSaveUser(l, email, password)) {
        // Inisialisasi notifikasi untuk user baru
        addUserNotifications(nm, ListPenggunaLength(*l));
        
        displayRegisterSuccess(email);
        return true;
    }

    displayRegisterError();
    return false;
}

void handleLogout()
{
    if (!isLoggedIn())
    {
        displayNotLoggedInError();
        return;
    }
    
    currentUser = NULL;
    displayLogoutSuccess();
}

/* ********** FUNGSI HELPER ********** */
Word getEmailInput() {
    printf("Masukkan email address:\n>> ");
    return ReadWord();
}

Word getPasswordInput() {
    printf("Masukkan kata sandi:\n>> ");
    return ReadWord();
}

boolean validateEmail(ListPengguna *l, char *email, Word emailWord) {
    if (!isValidEmailLength(email)) {
        printf("\nPanjang email tidak boleh lebih dari %d karakter.\n", MAX_EMAIL_LENGTH - 1);
        return false;
    }
    
    if (!isValidEmailFormat(email)) {
        printf("\nFormat email tidak valid.\n");
        return false;
    }
    
    if (isUserAlreadyExist(*l, emailWord)) {
        printf("\nMaaf, email address %s sudah terdaftar :(. Harap pilih email address yang lain.\n", email);
        return false;
    }
    
    return true;
}

boolean validatePassword(char *password) {
    if (!isValidPasswordLength(password)) {
        printf("\nPanjang password tidak boleh lebih dari %d karakter.\n", MAX_PASSWORD_LENGTH - 1);
        return false;
    }
    return true;
}

boolean validateCredentials(ListPengguna *l, boolean emailExist, int userID, Word passwordInput) {
    return emailExist && passwordChecker(userID - 1, *l, passwordInput);
}

boolean createAndSaveUser(ListPengguna *l, char *email, char *password) {
    if (isFullListPengguna(*l)) {
        printf("\nMaaf, jumlah pengguna sudah maksimal\n");
        return false;
    }
    
    // Membuat user baru
    User newUser;
    newUser.id = ListPenggunaLength(*l) + 1;
    
    // Copy email dengan null terminator
    int i;
    for (i = 0; i < stringLength(email); i++) {
        newUser.email[i] = email[i];
    }
    newUser.email[i] = '\0';
    
    // Copy password dengan null terminator
    for (i = 0; i < stringLength(password); i++) {
        newUser.password[i] = password[i];
    }
    newUser.password[i] = '\0';
    
    // Tambahkan ke list
    insertLastListPengguna(l, newUser);
    return true;
}

void setCurrentUser(ListPengguna *l, int userID) {
    currentUser = &(l->contents[userID - 1]);
}

/* ********** VALIDASI STATE ********** */
boolean isLoggedIn()
{
    return currentUser != NULL;
}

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

void displayAlreadyLoggedInError()
{
    printf("\nAnda tidak dapat melakukan registrasi karena telah login sebagai %s\n", currentUser->email);
}

void CreateNotificationManager(NotificationManager *nm) {
    nm->neff = 0;
    for (int i = 0; i < CAPACITY_STATIK; i++) {
        nm->notifData[i].userId = -1;
        CreateNotifikasi(&(nm->notifData[i].notifications));
    }
}

void addUserNotifications(NotificationManager *nm, int userId) {
    if (nm->neff < CAPACITY_STATIK) {
        nm->notifData[nm->neff].userId = userId;
        CreateNotifikasi(&(nm->notifData[nm->neff].notifications));
        nm->neff++;
    }
}

Notifikasi* getUserNotifications(NotificationManager *nm, int userId) {
    for (int i = 0; i < nm->neff; i++) {
        if (nm->notifData[i].userId == userId) {
            return &(nm->notifData[i].notifications);
        }
    }
    return NULL;
}

void displayUserNotifications(Notifikasi notif) {
    if (isNotifikasiEmpty(notif)) {
        printf("\nTidak ada notifikasi.\n");
        return;
    }

    printf("\nNotifikasi:\n");
    
    // Buat temporary notifikasi untuk menampilkan
    Notifikasi tempNotif = notif;
    while (!isNotifikasiEmpty(tempNotif)) {
        Notification currentNotif;
        dequeueNotifikasi(&tempNotif, &currentNotif);
        
        // Convert timestamp ke format yang readable
        time_t timestamp = (time_t)currentNotif.time;
        struct tm* timeinfo = localtime(&timestamp);
        char timeStr[20];
        strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", timeinfo);
        
        // Tampilkan notifikasi
        printf("%s %s%s\n", 
            timeStr,
            currentNotif.importance ? "[IMPORTANT] " : "",
            currentNotif.subject);
    }
}

/* *** HELPER FUNCTIONS IMPLEMENTATION *** */
void cleanupOldNotifications(Notifikasi *notif, int maxAge) {
    if (isNotifikasiEmpty(*notif)) {
        return;
    }

    time_t currentTime = time(NULL);
    Notifikasi tempNotif;
    CreateNotifikasi(&tempNotif);

    // Pindahkan semua notifikasi yang masih valid ke tempNotif
    while (!isNotifikasiEmpty(*notif)) {
        Notification currentNotif;
        dequeueNotifikasi(notif, &currentNotif);

        // Cek umur notifikasi
        if (currentTime - currentNotif.time <= maxAge) {
            enqueueNotifikasi(&tempNotif, currentNotif);
        }
    }

    // Kembalikan notifikasi valid ke notif asli
    while (!isNotifikasiEmpty(tempNotif)) {
        Notification currentNotif;
        dequeueNotifikasi(&tempNotif, &currentNotif);
        enqueueNotifikasi(notif, currentNotif);
    }
}