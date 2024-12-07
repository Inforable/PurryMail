#include <stdio.h>
#include <string.h>
#include "email.h"

boolean createdDraft = false;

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

/* *** KONSTRUKTOR DRAFT *** */
void buatDraft(Email *email){
    if(createdDraft){
        printf("Sudah ada draft yang dibuat");
        return;
    }
    
    printf("Masukkan Subjek: ");
    STARTWORD(stdin, false);
    int i;
    for (i = 0; i < currentWord.Length; i++){
        email->subject[i] = currentWord.TabWord[i];
    }
    email->subject[i] = '\0';

    printf("Masukkan Body: ");
    STARTWORD(stdin, false);
    for (int i = 0; i < currentWord.Length; i++){
        email->body[i] = currentWord.TabWord[i];
    }
    email->body[currentWord.Length] = '\0';

    printf("Draft Berhasil Dibuat\n");
    createdDraft = true;
}

void batalDraft(Email *email){
    if(!createdDraft){
        printf("Belum ada draft yang dibuat");
        return;
    } 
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
    printf("Draft email berhasil dibatalkan!\n");
    createdDraft = false;
}

void ubahDraft(Email *email, Email *newEmail){

}

void kirimDraft(Email *email){
    //kirim
    printf("Draft email berhasil dikirim!\n");
    createdDraft = false;
}

void lihatDraft(Email email){
    
}

void undoDraft(Email *email, Email *prevEmail){

}

void redoDraft(Email *email, Email *prevEmail){

}