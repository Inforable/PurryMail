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

void handleDraftCommand()
{
    if (!isLoggedIn())
    {
        printf("Anda belum login! Silakan login terlebih dahulu.\n");
        return;
    }

    currentDraft = deleteDraft; //mendelete draft sebelumnya (temporary solution)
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

    if (createNewDraft(&currentDraft, userList, currentUser->id,
                       recipientEmail, ccEmail, subject, body))
    {
        printf("\nDraft berhasil dibuat\n");
    }
}

void handleDraftMenu()
{
    boolean inDraftMode = true;

    while (inDraftMode)
    {
        printf("(Anda Berada di draft)\n\n");
        printf("\n>> ");
        Word command = ReadWord();

        // // Validasi MARK
        // if (command.TabWord[command.Length - 1] != MARK)
        // {
        //     printf("Command harus diakhiri dengan titik koma (;)\n");
        //     continue;
        // }
        // command.Length--; // Remove MARK

        if (wordStringCompare(command, "KIRIM_DRAFT"))
        {
            if (sendDraft(&currentDraft, &emailList, &importanceMatrix))
            {
                printf("\nDraft Email berhasil dikirim!\n");
                inDraftMode = false;
            }
        }
        else if (wordStringCompare(command, "LIHAT_DRAFT"))
        {
            displayDraft(currentDraft);
        }
        else if (wordStringCompare(command, "UBAH_DRAFT"))
        {
            handleDraftCommand();
        }
        else if (wordStringCompare(command, "BATAL"))
        {
            cancelDraft(&currentDraft);
            printf("\nDraft email berhasil dibatalkan!\n");
            inDraftMode = false;
        }
        else if (wordStringCompare(command, "UNDO"))
        {
            undoDraft(&currentDraft);
        }
        else if (wordStringCompare(command, "REDO"))
        {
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
    while (inInboxMode)
    {
        printf("(Anda Berada di INBOX)\n\n");
        printf("\n>> ");
        Word command = ReadWord();

        // // Validasi MARK
        // if (command.TabWord[command.Length - 1] != MARK)
        // {
        //     printf("Command harus diakhiri dengan titik koma (;)\n");
        //     continue;
        // }
        // command.Length--; // Remove MARK

        if (wordStringCompare(command, "DAFTAR_INBOX"))
        {
            DisplayInbox(&userInbox, userList);
        }
        else if (wordStringCompare(command, "BACA_PESAN"))
        {
            Word emailIdWord = ReadWord();
            char emailIdStr[10];
            cutWord(emailIdWord, emailIdStr);
            int emailId = atoi(emailIdStr);
            ReadEmail(&userInbox, emailId, emailThread, &importanceMatrix, userList);
        }
        else if (wordStringCompare(command, "BALAS_PESAN"))
        {
            Word emailIdWord = ReadWord();
            char emailIdStr[10];
            cutWord(emailIdWord, emailIdStr);
            int emailId = atoi(emailIdStr);

            if (createReplyDraft(&currentDraft, emailList, emailId, currentUser->id))
            {
                handleDraftMenu();
            }
        }
        else if (wordStringCompare(command, "LANJUT"))
        {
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
            printf("Anda telah keluar dari INBOX.\n");
            inInboxMode = false;
        }
    }
}

void initializeSystem()
{
    CreateListPengguna(&userList);
    CreateListDinEmail(&emailList);
    CreateTree(&emailThread);
    createMatrix(CAPACITY_STATIK, CAPACITY_STATIK, &importanceMatrix);
    CreateNotificationManager(&notifManager);
    CreateDraft(&currentDraft);
    paginationSize = 5;
    importanceThreshold = 10;
}

int main()
{
    // Initialize system
    initializeSystem();
    Word command;

    printf("Selamat datang di PurryMail!\n\n");
    printf("Masukkan folder konfigurasi untuk dimuat: ");
    Word configFolder = ReadWord();
    char folderPath[100];
    cutWord(configFolder, folderPath);
    
    // Validasi folder konfigurasi
    while (!isExist(folderPath)) {
        system(CLEAR_SCREEN);
        printf("Folder %s tidak ditemukan!\n", folderPath);
        printf("Apakah Anda ingin mencoba lagi? (Y/N)\n");
        command = ReadWord();
        if (wordStringCompare(command, "Y")) {
            system(CLEAR_SCREEN);
            printf("Masukkan folder konfigurasi untuk dimuat: ");
            configFolder = ReadWord();
            cutWord(configFolder, folderPath);
        } else if (wordStringCompare(command, "N")) {
            system(CLEAR_SCREEN);
            printf("Terima kasih telah menggunakan PurryMail!\n");
            return 0;
        } else {
            system(CLEAR_SCREEN);
            printf("Input tidak valid!\n");
        }
    }

    // Load configuration
    loadAll(folderPath, &userList, &emailList, &emailThread, &importanceMatrix,
            &notifManager, &paginationSize, &importanceThreshold);
    printf("File konfigurasi berhasil dimuat!\n");

    // Create inbox with configured page size
    CreateInbox(&userInbox, paginationSize);

    boolean isRunning = true;
    while (isRunning) {
        if (!isLoggedIn()) {
            system(CLEAR_SCREEN);
            printf("Menu yang dapat digunakan:\n");
            printf("1. Register\n2. Login\n3. Logout\n4. Load\n5. Save\n6. Quit\n");
            printf(">> ");
            command = ReadWord();

            if (wordStringCompare(command, "REGISTER")) {
                system(CLEAR_SCREEN);
                handleRegister(&userList, &notifManager);
            } else if (wordStringCompare(command, "LOGIN")) {
                system(CLEAR_SCREEN);
                if (handleLogin(&userList, &notifManager)){
                    // Initialize user's inbox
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
                        displayUserNotifications(*userNotif);
                    }
                }                
            } else if (wordStringCompare(command, "LOGOUT")) {
                system(CLEAR_SCREEN);
                handleLogout();
                DestroyInbox(&userInbox);
            } else if (wordStringCompare(command, "LOAD")) {
                system(CLEAR_SCREEN);
                printf("Ini Load\n");
            } else if (wordStringCompare(command, "SAVE")) {
                system(CLEAR_SCREEN);
                printf("\nMasukkan nama folder penyimpanan: ");
                Word folderWord = ReadWord();
                char saveFolder[100];
                cutWord(folderWord, saveFolder);
                saveAll(saveFolder, userList, emailList, emailThread, importanceMatrix,
                        notifManager, paginationSize, importanceThreshold);
                printf("\nPenyimpanan telah berhasil dilakukan!\n");
            } else if (wordStringCompare(command, "QUIT")) {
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
            } else {
                system(CLEAR_SCREEN);
                printf("Inputan tidak valid\n");
            }
        } else {
            printf("Menu yang dapat digunakan:\n");
            printf("1. Register\n2. Login\n3. Logout\n4. Draft Email\n5. Inbox\n6. Balas Pesan\n7. Status Kepentingan\n8. Load\n9. Save\n10. QUIT");
            printf(">> ");
        }
        // printf("(Anda Berada di menu utama)\n\n");
        // printf("\n>> ");
        // Word command = ReadWord();

        // // // Validasi MARK
        // // if (command.TabWord[command.Length - 1] != MARK)
        // // {
        // //     printf("Command harus diakhiri dengan titik koma (;)\n");
        // //     continue;
        // // }
        // // command.Length--; // Remove MARK

        // if (wordStringCompare(command, "REGISTER"))
        // {
        //     handleRegister(&userList, &notifManager);
        // }
        // else if (wordStringCompare(command, "LOGIN")) {
        //     if (handleLogin(&userList, &notifManager))
        //     {
        //         // Initialize user's inbox
        //         DestroyInbox(&userInbox);
        //         CreateInbox(&userInbox, paginationSize);

        //         // Load emails
        //         for (int i = 0; i < emailList.neff; i++)
        //         {
        //             if (emailList.buffer[i].recipientId == currentUser->id ||
        //                 emailList.buffer[i].ccRecipientId == currentUser->id)
        //             {
        //                 AddEmail(&userInbox, emailList.buffer[i]);
        //             }
        //         }

        //         // Show notifications
        //         Notifikasi *userNotif = getUserNotifications(&notifManager, currentUser->id);
        //         if (userNotif != NULL)
        //         {
        //             displayUserNotifications(*userNotif);
        //         }
        //     }
        // }
        // else if (wordStringCompare(command, "LOGOUT"))
        // {
        //     handleLogout();
        //     DestroyInbox(&userInbox);
        // }
        // else if (wordStringCompare(command, "QUIT"))
        // {
        //     printf("Apakah anda ingin menyimpan perubahan sebelum keluar? (Y/N)\n");
        //     Word response = ReadWord();
        //     if (response.TabWord[0] == 'Y' || response.TabWord[0] == 'y')
        //     {
        //         // Proses save
        //         printf("\nMasukkan nama folder penyimpanan: ");
        //         Word saveFolder = ReadWord();
        //         char savePath[100];
        //         cutWord(saveFolder, savePath);
        //         saveAll(savePath, userList, emailList, emailThread, importanceMatrix,
        //                 notifManager, paginationSize, importanceThreshold);
        //     }
        //     isRunning = false;
        // }
        // else if (!canAccessCommand(command))
        // {
        //     printf("Anda belum login! Silakan login terlebih dahulu.\n");
        //     continue;
        // }
        // else if (wordStringCompare(command, "BUAT_DRAFT"))
        // {
        //     if (isDraftActive(currentDraft))
        //     {
        //         printf("\nMaaf, sudah ada draft terbuat! Silahkan finalisasi draft yang sudah dibuat.\n");
        //         continue;
        //     }
        //     handleDraftCommand();
        //     if (isDraftActive(currentDraft))
        //     {
        //         handleDraftMenu();
        //     }
        // }
        // else if (wordStringCompare(command, "INBOX"))
        // {
        //     handleInboxCommand();
        // }
        // else if (wordStringCompare(command, "STATUS_KEPENTINGAN"))
        // {
        //     if (isLoggedIn())
        //     {
        //         printf("[-----------------------------]\n");
        //         displayImportanceMatrix(importanceMatrix);
        //         printf("[-----------------------------]\n");
        //     }
        // }
        // else if (wordStringCompare(command, "SAVE"))
        // {
        //     printf("\nMasukkan nama folder penyimpanan: ");
        //     Word folderWord = ReadWord();
        //     char saveFolder[100];
        //     cutWord(folderWord, saveFolder);
        //     saveAll(saveFolder, userList, emailList, emailThread, importanceMatrix,
        //             notifManager, paginationSize, importanceThreshold);
        //     printf("\nPenyimpanan telah berhasil dilakukan!\n");
        // }
        // else if (wordStringCompare(command, "LOAD"))
        // {
        //     if (isLoggedIn())
        //     {
        //         printf("Anda harus keluar terlebih dahulu untuk melakukan perintah ini.\n");
        //     }
        //     else
        //     {
        //         printf("\nMasukkan nama folder yang hendak dimuat.\n");
        //         Word folderWord = ReadWord();
        //         char loadFolder[100];
        //         cutWord(folderWord, loadFolder);

        //         if (!isExist(loadFolder))
        //         {
        //             printf("\nTidak ada folder yang dimaksud!\n");
        //             continue;
        //         }

        //         loadAll(loadFolder, &userList, &emailList, &emailThread, &importanceMatrix,
        //                 &notifManager, &paginationSize, &importanceThreshold);
        //         printf("\nPemuatan selesai!\n");
        //     }
        // }
    }

    // Cleanup
    DestroyInbox(&userInbox);
    deallocTree(&emailThread);

    return 0;
}