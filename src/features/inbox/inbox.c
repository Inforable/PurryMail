#include <stdio.h>
#include <stdlib.h>
#include "inbox.h"

void CreateInbox(Inbox *inbox, int pageSize) {
    INBOX_EMAILS(*inbox) = (Email *)malloc(pageSize * sizeof(Email));
    INBOX_NEFF(*inbox) = 0;
    INBOX_TOTAL_PAGE(*inbox) = 1;
    INBOX_CURRENT_PAGE(*inbox) = 1;
    INBOX_PAGE_SIZE(*inbox) = pageSize;
}

void AddEmail(Inbox *inbox, Email email) {
    if (INBOX_NEFF(*inbox) == INBOX_PAGE_SIZE(*inbox)) {
        INBOX_EMAILS(*inbox) = (Email *)realloc(INBOX_EMAILS(*inbox), (INBOX_PAGE_SIZE(*inbox) + 10) * sizeof(Email));
        INBOX_PAGE_SIZE(*inbox) += 10;
    }
    INBOX_EMAILS(*inbox)[INBOX_NEFF(*inbox)++] = email;
}

void DisplayInbox(Inbox *inbox) {
    int s = (INBOX_CURRENT_PAGE(*inbox) - 1) * INBOX_PAGE_SIZE(*inbox);
    int e = s + INBOX_PAGE_SIZE(*inbox);
    if (e > INBOX_NEFF(*inbox)) {
        e = INBOX_NEFF(*inbox);
    }

    printf("[------------------ Anda memiliki %d pesan pada Inbox ----------------]\n", INBOX_NEFF(*inbox));
    printf("[---------------------------[ Daftar Inbox ]--------------------------]\n");
    printf("[---------------------------------------------------------------------]\n");
    printf("| Email ID | Subject  | Pengirim       | Status  | Timestamp          |\n");
    for (int i = s; i < e; i++) {
        printf("| %d | %s | %d | %s | %s |\n", INBOX_EMAILS(*inbox)[i].id, INBOX_EMAILS(*inbox)[i].subject, INBOX_EMAILS(*inbox)[i].senderId, INBOX_EMAILS(*inbox)[i].isRead ? "Read" : "Unread", INBOX_EMAILS(*inbox)[i].timestamp);
    }
    printf("[---------------------------------------------------------------------]\n");
    printf("[--------------------         Page [%d]/[%d]        --------------------]\n", INBOX_CURRENT_PAGE(*inbox), (INBOX_NEFF(*inbox) + INBOX_PAGE_SIZE(*inbox) - 1) / INBOX_PAGE_SIZE(*inbox));
    printf("[---------------------------------------------------------------------]\n");
}

void NextPage(Inbox *inbox) {
    if (INBOX_CURRENT_PAGE(*inbox) * INBOX_PAGE_SIZE(*inbox) < INBOX_NEFF(*inbox)) {
        INBOX_CURRENT_PAGE(*inbox)++;
        DisplayInbox(inbox);
    } else {
        printf("Sudah di halaman terakhir.\n");
    }
}

void PreviousPage(Inbox *inbox) {
    if (INBOX_CURRENT_PAGE(*inbox) > 1) {
        INBOX_CURRENT_PAGE(*inbox)--;
        DisplayInbox(inbox);
    } else {
        printf("Sudah di halaman pertama.\n");
    }
}

void ReadEmail(Inbox *inbox, int emailID) {
    for (int i = 0; i < INBOX_NEFF(*inbox); i++) {
        if (INBOX_EMAILS(*inbox)[i].id == emailID) {
            printf("[----------------------------[ Baca Pesan ]---------------------------]\n");
            printf("| Inbox ID: %d                                                  |\n", INBOX_EMAILS(*inbox)[i].id);
            printf("| Subject: %s                                                   |\n", INBOX_EMAILS(*inbox)[i].subject);
            printf("| Pengirim: %d                                                  |\n", INBOX_EMAILS(*inbox)[i].senderId);
            if (INBOX_EMAILS(*inbox)[i].ccRecipientId != EMAIL_MARK) {
                printf("| Cc: %d                                                        |\n", INBOX_EMAILS(*inbox)[i].ccRecipientId);
            } else {
                printf("| Cc: <Tidak Ada>                                               |\n");
            }
            printf("| Timestamp: %s                                                 |\n", INBOX_EMAILS(*inbox)[i].timestamp);
            printf("[---------------------------------------------------------------------]\n");
            printf("%s\n", INBOX_EMAILS(*inbox)[i].body);
            printf("[---------------------------------------------------------------------]\n");

            // Ubah status email menjadi "Read"
            INBOX_EMAILS(*inbox)[i].isRead = true;
            return;
        }
    }
    printf("Email dengan ID %d tidak ditemukan.\n", emailID);
}