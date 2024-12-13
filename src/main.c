#include <stdio.h>
#include <stdlib.h>
#include "modules/boolean.h"
#include "modules/ADT/MesinKata/mesinkata.h"
#include "modules/ADT/Datetime/datetime.h"
#include "modules/ADT/types.h"
#include "modules/ADT/Matrix/matrix.h"
#include "modules/ADT/Stack/stack.h"
#include "modules/ADT/Tree/tree.h"
#include "modules/ADT/User/user.h"
#include "modules/ADT/Email/email.h"
#include "modules/ADT/Draft/draft.h"
#include "modules/ADT/Pengguna/listpengguna.h"
#include "features/init/init.h"
#include "features/inbox/inbox.h"
#include "features/notifikasi/notifikasi.h"
#include "features/statusKepentingan/statusKepentingan.h"

#ifdef _WIN32
#define CLEAR_SCREEN "cls"
#else
#define CLEAR_SCREEN "clear"
#endif

// Global state
extern User *currentUser;
ListPengguna userList;
ListDinEmail emailList;
Tree emailThread;
Matrix importanceMatrix;
NotificationManager notifManager;
Draft currentDraft;
Draft deleteDraft;
int paginationSize;
int importanceThreshold;
Inbox userInbox;

void PurryMailDisplay()
{
    printf("[----------------------------------------------------------------------------]\n");
    printf("[-------------- ___                        __  __        _  _ ---------------]\n");
    printf("[--------------| _ \\ _  _  _ _  _ _  _  _ |  \\/  | __ _ (_)| |---------------]\n");
    printf("[--------------|  _/| || || '_|| '_|| || || |\\/| |/ _` || || |---------------]\n");
    printf("[--------------|_|   \\_,_||_|  |_|   \\_, ||_|  |_|\\__,_||_||_|---------------]\n");
    printf("[------------------------------------|__/------------------------------------]\n");
    printf("[----------------------------------------------------------------------------]\n");
}

void handleDraftCommand()
{
    system(CLEAR_SCREEN);
    PurryMailDisplay();
    if (!isLoggedIn())
    {
        printf("Anda belum login! Silakan login terlebih dahulu.\n");
        return;
    }

    currentDraft = deleteDraft; // mendelete draft sebelumnya (temporary solution)
    printf("\nMasukkan Email Penerima: ");
    Word recipientEmail = ReadWord(); // Read until ;
    if (!isValidDraftRecipient(userList, recipientEmail))
    {
        return;
    }

    printf("Masukkan Penerima CC: ");
    Word ccEmail = ReadWord(); // Read until ;
    if (ccEmail.Length > 0 && !isValidDraftCc(userList, ccEmail))
    {
        return;
    }

    printf("Masukkan Subjek: ");
    Word subject = ReadWord(); // Read until ;
    if (!isValidDraftSubject(subject))
    {
        return;
    }

    printf("Masukkan Body:\n");
    Word body = ReadWord(); // Read until ;
    if (!isValidDraftBody(body))
    {
        return;
    }

    if (isDraftActive(currentDraft))
    {
        Push(&currentDraft.undoStack, currentDraft.content);
        clearStack(&currentDraft.redoStack); // Clear redo stack karena ada perubahan baru
    }

    if (createNewDraftWithNotification(&currentDraft, userList, currentUser->id,
                                       recipientEmail, ccEmail, subject, body, &importanceMatrix))
    {
        system(CLEAR_SCREEN);
        PurryMailDisplay();
        printf("\nDraft berhasil dibuat\n");
    }
}

void handleReplyInput(Draft *draft, ListPengguna userList, Tree emailThread)
{
    printf("Masukkan Email Penerima: ");
    Word recipientEmail = ReadWord();

    printf("Masukkan Penerima CC: ");
    Word ccEmail = ReadWord();

    // Set subject secara otomatis
    int depth = getEmailDepth(emailThread, draft->content.replyToId) + 1;
    char subjectStr[MAX_SUBJECT_LENGTH + 20]; // Tambahkan buffer untuk "Re[i]: "
    sprintf(subjectStr, "Re[%d]: %s", depth, draft->content.subject);
    stringCopy(draft->content.subject, subjectStr);
    printf("Subjek: %s\n", draft->content.subject);

    printf("Masukkan Body:\n");
    Word body = ReadWord();

    // Validasi dan set penerima
    if (isValidDraftRecipient(userList, recipientEmail))
    {
        char recipientStr[255];
        cutWord(recipientEmail, recipientStr);
        int recipientId;
        boolean emailExists;
        findEmailID(recipientEmail, &userList, &recipientId, &emailExists);
        draft->content.recipientId = recipientId;
    }
    else
    {
        printf("Penerima tidak valid.\n");
        return;
    }

    // Validasi dan set CC jika ada
    if (ccEmail.Length > 0)
    {
        if (isValidDraftCc(userList, ccEmail))
        {
            char ccStr[255];
            cutWord(ccEmail, ccStr);
            int ccId;
            boolean emailExists;
            findEmailID(ccEmail, &userList, &ccId, &emailExists);
            draft->content.ccRecipientId = ccId;
        }
        else
        {
            printf("Penerima CC tidak valid.\n");
            return;
        }
    }
    else
    {
        draft->content.ccRecipientId = EMAIL_MARK;
    }

    // Set body
    char bodyStr[MAX_BODY_LENGTH];
    cutWord(body, bodyStr);
    stringCopy(draft->content.body, bodyStr);
}

void handleDraftMenu()
{
    boolean inDraftMode = true;

    while (inDraftMode) {
        printf("Menu yang dapat digunakan:\n");
        printf("1. KIRIM_DRAFT\n2. LIHAT_DRAFT\n3. UBAH_DRAFT\n4. BATAL\n5. UNDO\n6. REDO\n");
        printf(">> ");
        Word command = ReadWord();

        if (wordStringCompare(command, "KIRIM_DRAFT"))
        {
            printf("Checking notification queue for recipient ID: %d\n", currentDraft.content.recipientId);
            Notifikasi *recipientNotif = getUserNotifications(&notifManager, currentDraft.content.recipientId);
            if (recipientNotif == NULL)
            {
                printf("Warning: Notification queue not found for recipient\n");
                addUserNotifications(&notifManager, currentDraft.content.recipientId);
                recipientNotif = getUserNotifications(&notifManager, currentDraft.content.recipientId);
            }
            if (sendDraftWithNotification(&currentDraft, &emailList, &importanceMatrix, &notifManager))
            {
                if (currentDraft.content.replyToId != EMAIL_MARK)
                {
                    handleReplyNotification(currentDraft.content, &emailThread, &importanceMatrix, &notifManager);
                }
                incrementImportance(&importanceMatrix, currentDraft.content.senderId, currentDraft.content.recipientId);
                clearStack(&currentDraft.undoStack);
                clearStack(&currentDraft.redoStack);
                printf("\nDraft Email berhasil dikirim!\n");
                inDraftMode = false;
            }
        }
        else if (wordStringCompare(command, "LIHAT_DRAFT"))
        {
            system(CLEAR_SCREEN);
            PurryMailDisplay();
            displayDraft(currentDraft, userList);
        }
        else if (wordStringCompare(command, "UBAH_DRAFT"))
        {
            system(CLEAR_SCREEN);
            PurryMailDisplay();
            handleDraftCommand();
        }
        else if (wordStringCompare(command, "BATAL"))
        {
            system(CLEAR_SCREEN);
            PurryMailDisplay();
            clearStack(&currentDraft.undoStack);
            clearStack(&currentDraft.redoStack);
            printf("\nDraft email berhasil dibatalkan!\n");
            inDraftMode = false;
        }
        else if (wordStringCompare(command, "UNDO"))
        {
            system(CLEAR_SCREEN);
            PurryMailDisplay();
            undoDraft(&currentDraft);
        }
        else if (wordStringCompare(command, "REDO"))
        {
            system(CLEAR_SCREEN);
            PurryMailDisplay();
            redoDraft(&currentDraft);
        }
    }
}

void handleInboxCommand()
{
    if (!isLoggedIn())
    {
        printf("Anda belum login! Silakan login terlebih dahulu.\n");
        return;
    }

    boolean inInboxMode = true;
    while (inInboxMode) {
        printf("Anda berada di Mode Inbox:\n");
        printf("Menu yang dapat digunakan:\n");
        printf("1. DAFTAR_INBOX\n2. BACA_PESAN\n3. BALAS_PESAN\n4. LANJUT\n5. SEBELUM\n6. KELUAR\n");
        printf("\n>> ");
        Word command = ReadWord();

        if (wordStringCompare(command, "DAFTAR_INBOX"))
        {
            system(CLEAR_SCREEN);
            PurryMailDisplay();
            DisplayInbox(&userInbox, userList);
        }
        // Ini belum sesuai format BACA_PESAN <ID_EMAIL>
        else if (wordStringCompare(command, "BACA_PESAN"))
        {
            system(CLEAR_SCREEN);
            PurryMailDisplay();
            Word emailIdWord = ReadWord();
            char emailIdStr[10];
            cutWord(emailIdWord, emailIdStr);
            int emailId = atoi(emailIdStr);
            ReadEmail(&userInbox, emailId, emailThread, &importanceMatrix, userList, &notifManager, &emailList);
        }
        // Ini belom ke-handle
        else if (wordStringCompare(command, "BALAS_PESAN"))
        {
            Word emailIdWord = ReadWord();
            char emailIdStr[10];
            cutWord(emailIdWord, emailIdStr);
            int emailId = atoi(emailIdStr);

            if (createReplyDraftWithNotification(&currentDraft, &emailList, emailId, currentUser->id, &importanceMatrix, &notifManager, emailThread))
            {
                // Langsung minta input dari pengguna
                handleReplyInput(&currentDraft, userList, emailThread);
                // Kirim draft
                if (sendDraftWithNotification(&currentDraft, &emailList, &importanceMatrix, &notifManager))
                {
                    printf("\nDraft Email berhasil dikirim!\n");
                    // Reset draft
                    CreateDraft(&currentDraft);
                }
                else
                {
                    printf("Gagal mengirim email.\n");
                }
            }
            else
            {
                printf("Gagal membuat draft balasan.\n");
            }
        }
        else if (wordStringCompare(command, "LANJUT"))
        {
            system(CLEAR_SCREEN);
            PurryMailDisplay();
            if (NextPage(&userInbox))
            {
                DisplayInbox(&userInbox, userList);
            }
            else
            {
                printf("Sudah di halaman terakhir\n");
            }
        }
        else if (wordStringCompare(command, "SEBELUM"))
        {
            system(CLEAR_SCREEN);
            PurryMailDisplay();
            if (PreviousPage(&userInbox))
            {
                DisplayInbox(&userInbox, userList);
            }
            else
            {
                printf("Sudah di halaman pertama\n");
            }
        }
        else if (wordStringCompare(command, "KELUAR"))
        {
            system(CLEAR_SCREEN);
            PurryMailDisplay();
            printf("Anda telah keluar dari INBOX.\n");
            inInboxMode = false;
        }
    }
}

boolean handleLogin(ListPengguna *l, NotificationManager *nm, int importanceThreshold)
{
    // Validasi state awal
    if (isLoggedIn())
    {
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

    if (!validateCredentials(l, emailExist, userID, passwordInput))
    {
        displayLoginError();
        return false;
    }

    // Set current user
    setCurrentUser(l, userID);

    // Tampilkan pesan sukses login
    displayLoginSuccess();

    // Dapatkan dan tampilkan notifikasi user
    Notifikasi *userNotif = getUserNotifications(nm, userID);

    if (userNotif == NULL)
    {
        addUserNotifications(nm, userID);
        userNotif = getUserNotifications(nm, userID);
    }

    if (userNotif != NULL)
    {
        if (isNotifikasiEmpty(*userNotif))
        {
            printf("\nTidak ada notifikasi.\n");
        }
        else
        {
            printf("\nNotifikasi:\n");
            displayUnreadNotifications(*userNotif, importanceThreshold);
        }
    }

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

void setCurrentUser(ListPengguna *l, int userID)
{
    currentUser = &(l->contents[userID - 1]);
}

boolean isLoggedIn()
{
    return currentUser != NULL;
}

void displayAlreadyLoggedInError()
{
    printf("\nAnda tidak dapat melakukan registrasi karena telah login sebagai %s\n", currentUser->email);
}

void initializeSystem()
{
    CreateListPengguna(&userList);
    CreateListDinEmail(&emailList);
    CreateTree(&emailThread);
    CreateNotificationManager(&notifManager);
    CreateDraft(&currentDraft);
}

int main()
{
    system(CLEAR_SCREEN);
    PurryMailDisplay();
    initializeSystem();
    Word command;
    printf("Selamat datang di PurryMail!\n\n");
    printf("Masukkan folder konfigurasi untuk dimuat: ");
    Word configFolder = ReadWord();
    char folderPath[100];
    cutWord(configFolder, folderPath);

    // Validasi folder konfigurasi
    while (!isExist(folderPath))
    {
        system(CLEAR_SCREEN);
        PurryMailDisplay();
        printf("Folder %s tidak ditemukan!\n", folderPath);
        printf("Apakah Anda ingin mencoba lagi? (Y/N)\n");
        command = ReadWord();
        if (wordStringCompare(command, "Y"))
        {
            system(CLEAR_SCREEN);
            PurryMailDisplay();
            printf("Masukkan folder konfigurasi untuk dimuat: ");
            configFolder = ReadWord();
            cutWord(configFolder, folderPath);
        }
        else if (wordStringCompare(command, "N"))
        {
            system(CLEAR_SCREEN);
            PurryMailDisplay();
            printf("Terima kasih telah menggunakan PurryMail!\n");
            return 0;
        }
        else
        {
            system(CLEAR_SCREEN);
            PurryMailDisplay();
            printf("Input tidak valid!\n");
        }
    }

    // Load configuration
    loadAll(folderPath, &userList, &emailList, &emailThread, &importanceMatrix,
            &notifManager, &paginationSize, &importanceThreshold);
    createMatrix(ListPenggunaLength(userList), ListPenggunaLength(userList), &importanceMatrix);
    loadImportanceMatrix(&importanceMatrix, emailList);
    printf("File konfigurasi berhasil dimuat!\n");

    // Create inbox with configured page size
    CreateInbox(&userInbox, paginationSize);

    boolean isRunning = true;
    while (isRunning) {
        if (!isLoggedIn()) {
            printf("Menu yang dapat digunakan:\n");
            printf("1. REGISTER\n2. LOGIN\n3. LOGOUT\n4. LOAD\n5. SAVE\n6. QUIT\n");
            printf(">> ");
            command = ReadWord();

            if (wordStringCompare(command, "REGISTER"))
            {
                system(CLEAR_SCREEN);
                PurryMailDisplay();
                handleRegister(&userList, &notifManager);
            }
            else if (wordStringCompare(command, "LOGIN"))
            {
                system(CLEAR_SCREEN);
                PurryMailDisplay();
                if (handleLogin(&userList, &notifManager, importanceThreshold))
                {
                    // Initialize user's inbox
                    system(CLEAR_SCREEN);
                    PurryMailDisplay();
                    DestroyInbox(&userInbox);
                    CreateInbox(&userInbox, paginationSize);

                    // Load emails
                    for (int i = 0; i < emailList.neff; i++)
                    {
                        if (emailList.buffer[i].recipientId == currentUser->id ||
                            emailList.buffer[i].ccRecipientId == currentUser->id)
                        {
                            AddEmail(&userInbox, emailList.buffer[i]);
                        }
                    }

                    // Show notifications
                    Notifikasi *userNotif = getUserNotifications(&notifManager, currentUser->id);
                    if (userNotif != NULL)
                    {
                        displayUnreadNotifications(*userNotif, importanceThreshold);
                    }
                }
            }
            else if (wordStringCompare(command, "LOGOUT"))
            {
                system(CLEAR_SCREEN);
                PurryMailDisplay();
                handleLogout();
                DestroyInbox(&userInbox);
            }
            else if (wordStringCompare(command, "LOAD"))
            {
                system(CLEAR_SCREEN);
                PurryMailDisplay();
                {
                    initializeSystem(); // Reset state supaya gak ketimpa gan
                    printf("\nMasukkan nama folder yang hendak dimuat.\n");
                    Word folderWord = ReadWord();
                    char loadFolder[100];
                    cutWord(folderWord, loadFolder);

                    if (!isExist(loadFolder))
                    {
                        printf("\nTidak ada folder yang dimaksud!\n");
                        continue;
                    }

                    loadAll(loadFolder, &userList, &emailList, &emailThread, &importanceMatrix,
                            &notifManager, &paginationSize, &importanceThreshold);
                    printf("\nPemuatan selesai!\n");
                }
            }
            else if (wordStringCompare(command, "SAVE"))
            {
                system(CLEAR_SCREEN);
                PurryMailDisplay();
                printf("\nMasukkan nama folder penyimpanan: ");
                Word folderWord = ReadWord();
                char saveFolder[100];
                cutWord(folderWord, saveFolder);
                saveAll(saveFolder, userList, emailList, emailThread, importanceMatrix,
                        notifManager, paginationSize, importanceThreshold);
                printf("\nPenyimpanan telah berhasil dilakukan!\n");
            }
            else if (wordStringCompare(command, "QUIT"))
            {
                system(CLEAR_SCREEN);
                PurryMailDisplay();
                printf("Apakah anda ingin menyimpan perubahan sebelum keluar? (Y/N)\n");
                Word response = ReadWord();
                if (response.TabWord[0] == 'Y' || response.TabWord[0] == 'y')
                {
                    // Proses save
                    printf("\nMasukkan nama folder penyimpanan: ");
                    Word saveFolder = ReadWord();
                    char savePath[100];
                    cutWord(saveFolder, savePath);
                    saveAll(savePath, userList, emailList, emailThread, importanceMatrix,
                            notifManager, paginationSize, importanceThreshold);
                }
                isRunning = false;
            }
            else
            {
                system(CLEAR_SCREEN);
                PurryMailDisplay();
                printf("Inputan tidak valid\n");
            }
        } else {
            printf("Menu yang dapat digunakan:\n");
            printf("1. REGISTER\n2. LOGIN\n3. LOGOUT\n4. DRAFT EMAIL\n5. INBOX\n6. BALAS PESAN\n7. STATUS KEPENTINGAN\n8. LOAD\n9. SAVE\n10. QUIT\n");
            printf(">> ");
            command = ReadWord();
            if (wordStringCompare(command, "REGISTER"))
            {
                system(CLEAR_SCREEN);
                PurryMailDisplay();
                handleRegister(&userList, &notifManager);
            }
            else if (wordStringCompare(command, "LOGIN"))
            {
                system(CLEAR_SCREEN);
                PurryMailDisplay();
                handleLogin(&userList, &notifManager, importanceThreshold);
            }
            else if (wordStringCompare(command, "LOGOUT"))
            {
                system(CLEAR_SCREEN);
                PurryMailDisplay();
                handleLogout();
                DestroyInbox(&userInbox);
            }
            else if (wordStringCompare(command, "BUAT_DRAFT"))
            {
                if (isDraftActive(currentDraft))
                {
                    printf("\nMaaf, sudah ada draft terbuat! Silahkan finalisasi draft yang sudah dibuat.\n");
                    continue;
                }
                handleDraftCommand();
                if (isDraftActive(currentDraft))
                {
                    handleDraftMenu();
                }
            }
            else if (wordStringCompare(command, "INBOX"))
            {
                system(CLEAR_SCREEN);
                PurryMailDisplay();
                handleInboxCommand();
            }
            else if (wordStringCompare(command, "STATUS_KEPENTINGAN"))
            {
                system(CLEAR_SCREEN);
                PurryMailDisplay();
                displayImportanceMatrix(importanceMatrix);
            }
            else if (wordStringCompare(command, "SAVE"))
            {
                system(CLEAR_SCREEN);
                PurryMailDisplay();
                printf("\nMasukkan nama folder penyimpanan: ");
                Word folderWord = ReadWord();
                char saveFolder[100];
                cutWord(folderWord, saveFolder);
                saveAll(saveFolder, userList, emailList, emailThread, importanceMatrix,
                        notifManager, paginationSize, importanceThreshold);
                printf("\nPenyimpanan telah berhasil dilakukan!\n");
            }
            else if (wordStringCompare(command, "LOAD"))
            {
                system(CLEAR_SCREEN);
                PurryMailDisplay();
                if (isLoggedIn())
                {
                    printf("Anda harus logout terlebih dahulu untuk melakukan perintah ini.\n");
                }
                else
                {
                    initializeSystem(); // Reset state supaya gak ketimpa gan
                    printf("\nMasukkan nama folder yang hendak dimuat.\n");
                    Word folderWord = ReadWord();
                    char loadFolder[100];
                    cutWord(folderWord, loadFolder);

                    if (!isExist(loadFolder))
                    {
                        printf("\nTidak ada folder yang dimaksud!\n");
                        continue;
                    }

                    loadAll(loadFolder, &userList, &emailList, &emailThread, &importanceMatrix,
                            &notifManager, &paginationSize, &importanceThreshold);
                    printf("\nPemuatan selesai!\n");
                }
            }
            else if (wordStringCompare(command, "QUIT"))
            {
                system(CLEAR_SCREEN);
                PurryMailDisplay();
                printf("Apakah anda ingin menyimpan perubahan sebelum keluar? (Y/N)\n");
                Word response = ReadWord();
                if (response.TabWord[0] == 'Y' || response.TabWord[0] == 'y')
                {
                    // Proses save
                    printf("\nMasukkan nama folder penyimpanan: ");
                    Word saveFolder = ReadWord();
                    char savePath[100];
                    cutWord(saveFolder, savePath);
                    saveAll(savePath, userList, emailList, emailThread, importanceMatrix,
                            notifManager, paginationSize, importanceThreshold);
                }
                isRunning = false;
            }
            else
            {
                system(CLEAR_SCREEN);
                PurryMailDisplay();
                printf("Inputan tidak valid\n");
            }
        }
    }

    // Cleanup
    DestroyInbox(&userInbox);
    deallocTree(&emailThread);

    return 0;
}