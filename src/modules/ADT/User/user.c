/* File: user.c */
#include <stdio.h>
#include "user.h"
#include "../../features/Init/init.h"

// Definisi variabel global
User* currentUser = NULL;

/* ********** HANDLER LOGIN/REGISTER ********** */
boolean handleRegister(ListPengguna *l)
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

    // Membuat dan menyimpan user baru
    if (createAndSaveUser(l, email, password)) {
        displayRegisterSuccess(email);
        return true;
    }

    displayRegisterError();
    return false;
}

boolean handleLogin(ListPengguna *l)
{
    // Validasi state awal
    if (isLoggedIn())
    {
        displayAlreadyLoggedInError();
        return false;
    }

    // Input email dan password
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

    // Set current user dan tampilkan pesan sukses
    setCurrentUser(l, userID);
    displayLoginSuccess();
    return true;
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