#include <stdio.h>
#include <stdlib.h>
#include "modules/boolean.h"
#include "features/init/init.h"
#include "features/inbox/inbox.h"
#include "features/notifikasi/notifikasi.h"
#include "features/statusKepentingan/statusKepentingan.h"
#include "modules/ADT/User/user.h"
#include "modules/ADT/Draft/draft.h"
#include "modules/ADT/Tree/tree.h"
#include "modules/ADT/Matrix/matrix.h"

// Global state
ListPengguna userList;
ListDinEmail emailList;
Tree emailThread;
Matrix importanceMatrix;
NotificationManager notifManager;
Draft currentDraft;
int paginationSize;
int importanceThreshold;
Inbox userInbox;

void handleDraftCommand() {
    if (!isLoggedIn()) {
        printf("Anda belum login! Silakan login terlebih dahulu.\n");
        return;
    }

    Word recipientEmail = ReadWord(); // Read until ;
    if (!isValidDraftRecipient(userList, recipientEmail)) {
        return;
    }

    Word ccEmail = ReadWord(); // Read until ;
    if (ccEmail.Length > 0 && !isValidDraftCc(userList, ccEmail)) {
        return;
    }

    Word subject = ReadWord(); // Read until ;
    if (!isValidDraftSubject(subject)) {
        return;
    }

    printf("Masukkan Body:\n");
    Word body = ReadWord(); // Read until ;
    if (!isValidDraftBody(body)) {
        return;
    }

    if (createNewDraft(&currentDraft, userList, currentUser->id, 
                      recipientEmail, ccEmail, subject, body)) {
        printf("\nDraft berhasil dibuat\n");
    }
}

void handleDraftMenu() {
    boolean inDraftMode = true;
    
    while (inDraftMode) {
        printf("\n>> ");
        Word command = ReadWord();

        if (wordStringCompare(command, "KIRIM_DRAFT")) {
            if (sendDraft(&currentDraft, &emailList, &importanceMatrix)) {
                inDraftMode = false;
            }
        }
        else if (wordStringCompare(command, "LIHAT_DRAFT")) {
            displayDraft(currentDraft);
        }
        else if (wordStringCompare(command, "UBAH_DRAFT")) {
            handleDraftCommand();
        }
        else if (wordStringCompare(command, "BATAL")) {
            cancelDraft(&currentDraft);
            inDraftMode = false;
        }
        else if (wordStringCompare(command, "UNDO")) {
            undoDraft(&currentDraft);
        }
        else if (wordStringCompare(command, "REDO")) {
            redoDraft(&currentDraft);
        }
    }
}

void handleInboxCommand() {
    if (!isLoggedIn()) {
        printf("Anda belum login! Silakan login terlebih dahulu.\n");
        return;
    }

    boolean inInboxMode = true;
    while (inInboxMode) {
        printf("\n>> ");
        Word command = ReadWord();

        if (wordStringCompare(command, "DAFTAR_INBOX")) {
            DisplayInbox(&userInbox, userList);
        }
        else if (wordStringCompare(command, "BACA_PESAN")) {
            Word emailIdWord = ReadWord();
            char emailIdStr[10];
            cutWord(emailIdWord, emailIdStr);
            int emailId = atoi(emailIdStr);
            ReadEmail(&userInbox, emailId, emailThread, &importanceMatrix, userList);
        }
        else if (wordStringCompare(command, "BALAS_PESAN")) {
            Word emailIdWord = ReadWord();
            char emailIdStr[10];
            cutWord(emailIdWord, emailIdStr);
            int emailId = atoi(emailIdStr);
            
            if (createReplyDraft(&currentDraft, &emailList, emailId, currentUser->id)) {
                handleDraftMenu();
            }
        }
        else if (wordStringCompare(command, "LANJUT")) {
            NextPage(&userInbox);
            DisplayInbox(&userInbox, userList);
        }
        else if (wordStringCompare(command, "SEBELUM")) {
            PreviousPage(&userInbox);
            DisplayInbox(&userInbox, userList);
        }
        else if (wordStringCompare(command, "KELUAR")) {
            inInboxMode = false;
        }
    }
}

void initializeSystem() {
    CreateListPengguna(&userList);
    CreateListDinEmail(&emailList);
    CreateTree(&emailThread);
    createMatrix(CAPACITY_STATIK, CAPACITY_STATIK, &importanceMatrix);
    CreateNotificationManager(&notifManager);
    CreateDraft(&currentDraft);
    paginationSize = 5;
    importanceThreshold = 10;
}

int main() {
    // Initialize system
    initializeSystem();
    
    printf("Selamat datang di PurryMail!\n\n");
    printf("Masukkan folder konfigurasi untuk dimuat: ");
    Word configFolder = ReadWord();
    char folderPath[100];
    cutWord(configFolder, folderPath);
    
    // Load configuration
    loadAll(&userList, &emailList, &emailThread, &importanceMatrix, 
            &notifManager, &paginationSize, &importanceThreshold);
    
    // Create inbox with configured page size
    CreateInbox(&userInbox, paginationSize);
    
    boolean isRunning = true;
    while (isRunning) {
        printf("\n>> ");
        Word command = ReadWord();

        if (wordStringCompare(command, "REGISTER")) {
            handleRegister(&userList, &notifManager);
        }
        else if (wordStringCompare(command, "LOGIN")) {
            if (handleLogin(&userList, &notifManager)) {
                // Initialize user's inbox when logging in
                DestroyInbox(&userInbox);
                CreateInbox(&userInbox, paginationSize);
                for (int i = 0; i < emailList.neff; i++) {
                    if (emailList.buffer[i].recipientId == currentUser->id ||
                        emailList.buffer[i].ccRecipientId == currentUser->id) {
                        AddEmail(&userInbox, emailList.buffer[i]);
                    }
                }
            }
        }
        else if (wordStringCompare(command, "LOGOUT")) {
            handleLogout();
            DestroyInbox(&userInbox);
        }
        else if (wordStringCompare(command, "QUIT")) {
            isRunning = false;
        }
        else if (!canAccessCommand(command)) {
            printf("Anda belum login! Silakan login terlebih dahulu.\n");
            continue;
        }
        else if (wordStringCompare(command, "BUAT_DRAFT")) {
            handleDraftCommand();
            if (isDraftActive(currentDraft)) {
                handleDraftMenu();
            }
        }
        else if (wordStringCompare(command, "INBOX")) {
            handleInboxCommand();
        }
        else if (wordStringCompare(command, "STATUS_KEPENTINGAN")) {
            if (isLoggedIn()) {
                displayImportanceMatrix(importanceMatrix);
            }
        }
        else if (wordStringCompare(command, "SAVE")) {
            Word folderWord = ReadWord();
            char saveFolder[100];
            cutWord(folderWord, saveFolder);
            saveAll(userList, emailList, emailThread, importanceMatrix, 
                   notifManager, paginationSize, importanceThreshold);
        }
        else if (wordStringCompare(command, "LOAD")) {
            if (isLoggedIn()) {
                printf("Anda harus keluar terlebih dahulu untuk melakukan perintah ini.\n");
            } else {
                Word folderWord = ReadWord();
                char loadFolder[100];
                cutWord(folderWord, loadFolder);
                loadAll(&userList, &emailList, &emailThread, &importanceMatrix, 
                       &notifManager, &paginationSize, &importanceThreshold);
            }
        }
    }
    
    // Cleanup
    DestroyInbox(&userInbox);
    deallocTree(&emailThread);
    
    return 0;
}