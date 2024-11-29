#include <stdio.h>
#include <string.h>
#include "email.h"

/* *** KREATOR *** */
void CreateEmail(Email *email) {
    email->id = EMAIL_MARK;
    email->senderId = EMAIL_MARK;
    email->recipientId = EMAIL_MARK;
    email->ccRecipientId = EMAIL_MARK;
    email->subject[0] = '\0';
    email->body[0] = '\0';
    email->replyToId = EMAIL_MARK;
    email->isRead = false;
    email->isStarred = false;
    email->importance = 0;
}

void CreateListDinEmail(ListDinEmail *l) {
    l->neff = 0;
    for (int i = 0; i < MAX_EMAILS; i++) {
        CreateEmail(&(l->buffer[i]));
    }
}

/* *** MANAJEMEN MEMORI *** */
void insertEmail(ListDinEmail *l, Email val) {
    if (l->neff < MAX_EMAILS) {
        l->buffer[l->neff] = val;
        l->neff++;
    }
}
