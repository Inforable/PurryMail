/* File: inbox.c */
#include <stdio.h>
#include <stdlib.h>
#include "inbox.h"

void CreateInbox(Inbox *inbox, int pageSize) {
    if (pageSize <= 0) {
        pageSize = DEFAULT_PAGE_SIZE;
    }
    
    INBOX_EMAILS(*inbox) = (Email *)malloc(MAX_EMAILS * sizeof(Email));
    if (INBOX_EMAILS(*inbox) == NULL) {
        printf("Alokasi memori untuk inbox gagal.\n");
        exit(1);
    }
    
    INBOX_NEFF(*inbox) = 0;
    INBOX_PAGE_SIZE(*inbox) = pageSize;
    INBOX_CURRENT_PAGE(*inbox) = 1;
}

void DestroyInbox(Inbox *inbox) {
    if (INBOX_EMAILS(*inbox) != NULL) {
        free(INBOX_EMAILS(*inbox));
        INBOX_EMAILS(*inbox) = NULL;
    }
    INBOX_NEFF(*inbox) = 0;
    INBOX_CURRENT_PAGE(*inbox) = 1;
}

void AddEmail(Inbox *inbox, Email email) {
    if (INBOX_NEFF(*inbox) < MAX_EMAILS) {
        // Tambahkan email
        INBOX_EMAILS(*inbox)[INBOX_NEFF(*inbox)] = email;
        INBOX_NEFF(*inbox)++;
        
        // Sort berdasarkan timestamp
        sortInboxByTimestamp(inbox);
    } else {
        printf("Inbox penuh, tidak bisa menambahkan email baru.\n");
    }
}

void DisplayEmptyInbox() {
    printf("[---------------------------[ Daftar Inbox ]--------------------------]\n");
    printf("[---------------------------------------------------------------------]\n");
    printf("|                         INBOX anda masih kosong                     |\n");
    printf("[---------------------------------------------------------------------]\n");
}

void DisplayInbox(Inbox *inbox, ListPengguna l) {
    if (INBOX_NEFF(*inbox) == 0) {
        DisplayEmptyInbox();
        return;
    }

    int startIdx = (INBOX_CURRENT_PAGE(*inbox) - 1) * INBOX_PAGE_SIZE(*inbox);
    int endIdx = startIdx + INBOX_PAGE_SIZE(*inbox);
    if (endIdx > INBOX_NEFF(*inbox)) {
        endIdx = INBOX_NEFF(*inbox);
    }

    int totalPages = (INBOX_NEFF(*inbox) + INBOX_PAGE_SIZE(*inbox) - 1) / INBOX_PAGE_SIZE(*inbox);

    printf("[------------------ Anda memiliki %d pesan pada Inbox ----------------]\n", 
           INBOX_NEFF(*inbox));
    printf("[---------------------------[ Daftar Inbox ]--------------------------]\n");
    printf("[---------------------------------------------------------------------]\n");
    printf("| Email ID | Subject  | Pengirim       | Status  | Timestamp          |\n");
    printf("[---------------------------------------------------------------------]\n");

    for (int i = startIdx; i < endIdx; i++) {
        Email e = INBOX_EMAILS(*inbox)[i];
        char senderEmail[255];
        getUserEmail(l, e.senderId, senderEmail);
        printf("| EMAIL%03d | %-8s | %-13s | %-7s | ",
               e.id, e.subject, senderEmail,
               e.isRead ? "Read" : "Unread");
        TulisDATETIME(e.timestamp);
        printf(" |\n");
    }

    printf("[---------------------------------------------------------------------]\n");
    printf("[--------------------         Page [%d]/[%d]        --------------------]\n",
           INBOX_CURRENT_PAGE(*inbox), totalPages);
    printf("[---------------------------------------------------------------------]\n");
}

void ReadEmail(Inbox *inbox, int emailId, Tree emailThread, Matrix *importanceMatrix, ListPengguna l) {
    if (!validateEmailId(emailId, inbox)) {
        printf("Email ID tidak valid.\n");
        return;
    }

    Email *email = NULL;
    for (int i = 0; i < INBOX_NEFF(*inbox); i++) {
        if (INBOX_EMAILS(*inbox)[i].id == emailId) {
            email = &INBOX_EMAILS(*inbox)[i];
            break;
        }
    }

    if (email == NULL) {
        printf("Email dengan ID %d tidak ditemukan.\n", emailId);
        return;
    }

    // Display header
    printf("[----------------------------[ Baca Pesan ]---------------------------]\n");
    printf("| Inbox ID: EMAIL%03d                                                  |\n", email->id);
    printf("| Subject: %-52s|\n", email->subject);
    char senderEmail[255], ccEmail[255];
    getUserEmail(l, email->senderId, senderEmail);
    printf("| Pengirim: %-52s|\n", senderEmail);
    if (email->ccRecipientId != EMAIL_MARK) {
        getUserEmail(l, email->ccRecipientId, ccEmail);
        printf("| Cc: %-57s|\n", ccEmail);
    }
    printf("| Timestamp: ");
    TulisDATETIME(email->timestamp);
    printf("                                       |\n");
    printf("[---------------------------------------------------------------------]\n");

    // Display thread history jika ada
    if (email->replyToId != EMAIL_MARK && emailThread != NULL) {
        displayEmailThread(emailThread, email->id);
    }

    // Display body
    printf("%s\n", email->body);
    printf("[---------------------------------------------------------------------]\n");

    // Update status dan importance matrix
    if (!email->isRead) {
        email->isRead = true;
        if (importanceMatrix != NULL) {
            incrementImportance(importanceMatrix, email->senderId, email->recipientId);
            if (email->ccRecipientId != EMAIL_MARK) {
                incrementImportance(importanceMatrix, email->senderId, email->ccRecipientId);
            }
        }
    }
}

boolean NextPage(Inbox *inbox) {
    int totalPages = (INBOX_NEFF(*inbox) + INBOX_PAGE_SIZE(*inbox) - 1) / INBOX_PAGE_SIZE(*inbox);
    if (INBOX_CURRENT_PAGE(*inbox) < totalPages) {
        INBOX_CURRENT_PAGE(*inbox)++;
        return true;
    }
    return false;
}

boolean PreviousPage(Inbox *inbox) {
    if (INBOX_CURRENT_PAGE(*inbox) > 1) {
        INBOX_CURRENT_PAGE(*inbox)--;
        return true;
    }
    return false;
}

boolean validateEmailId(int emailId, Inbox *inbox) {
    return (emailId > 0 && emailId <= MAX_EMAILS);
}

void sortInboxByTimestamp(Inbox *inbox) {
    for (int i = 0; i < INBOX_NEFF(*inbox) - 1; i++) {
        for (int j = 0; j < INBOX_NEFF(*inbox) - i - 1; j++) {
            // Sort descending (terbaru ke terlama)
            if (isDatetimeLess(INBOX_EMAILS(*inbox)[j].timestamp, 
                             INBOX_EMAILS(*inbox)[j + 1].timestamp)) {
                Email temp = INBOX_EMAILS(*inbox)[j];
                INBOX_EMAILS(*inbox)[j] = INBOX_EMAILS(*inbox)[j + 1];
                INBOX_EMAILS(*inbox)[j + 1] = temp;
            }
        }
    }
}

void getUnreadEmails(Inbox *inbox, Inbox *unread) {
    CreateInbox(unread, INBOX_PAGE_SIZE(*inbox));
    
    for (int i = 0; i < INBOX_NEFF(*inbox); i++) {
        if (!INBOX_EMAILS(*inbox)[i].isRead) {
            AddEmail(unread, INBOX_EMAILS(*inbox)[i]);
        }
    }
}

void incrementImportance(Matrix *importanceMatrix, int senderId, int recipientId) {
    importanceMatrix->mem[senderId][recipientId]++;
}

boolean isDatetimeLess(DATETIME dt1, DATETIME dt2) {
    if (dt1.year < dt2.year) return true;
    if (dt1.year > dt2.year) return false;

    if (dt1.month < dt2.month) return true;
    if (dt1.month > dt2.month) return false;

    if (dt1.day < dt2.day) return true;
    if (dt1.day > dt2.day) return false;

    if (dt1.hour < dt2.hour) return true;
    if (dt1.hour > dt2.hour) return false;

    if (dt1.minute < dt2.minute) return true;
    if (dt1.minute > dt2.minute) return false;

    if (dt1.second < dt2.second) return true;
    if (dt1.second > dt2.second) return false;

    return false;
}