#ifndef EMAIL_H
#define EMAIL_H

#include "../../boolean.h"
#include "../MesinKata/mesinkata.h"
#include "../DateTime/datetime.h"
// #include "../Tree/tree.h"

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_EMAILS 1000
#define EMAIL_MARK -1

typedef struct {
    int id;                         /* ID unik email */
    int senderId;                   /* ID pengirim */
    int recipientId;               /* ID penerima utama */
    int ccRecipientId;             /* ID penerima CC, -1 jika tidak ada */
    DATETIME timestamp;            /* Waktu pengiriman */
    char subject[MAX_SUBJECT_LENGTH];  /* Subjek email */
    char body[MAX_BODY_LENGTH];     /* Isi email */
    int replyToId;                 /* ID email yang dibalas, -1 jika bukan balasan */
    boolean isRead;                /* Status sudah dibaca atau belum */
    boolean isReadCC;              /* Status sudah dibaca atau belum */
    boolean isStarred;            /* Status untuk fitur Starred Email (bonus) */
    int importance;               /* Nilai kepentingan email */
} Email;

typedef struct {
    Email buffer[MAX_EMAILS];    /* Buffer penyimpanan email */
    int neff;                    /* Jumlah email efektif */
} ListDinEmail;

/* *** KREATOR *** */
void CreateEmail(Email *email);
/* I.S. email sembarang */
/* F.S. Membuat sebuah email kosong */

void CreateListDinEmail(ListDinEmail *l);
/* I.S. l sembarang */
/* F.S. Terbentuk list email dinamis l kosong dengan kapasitas MAX_EMAILS */

/* *** MANAJEMEN MEMORI *** */
void insertEmail(ListDinEmail *l, Email val);
/* I.S. l terdefinisi, mungkin kosong */
/* F.S. val menjadi elemen terakhir l */

/* *** SELEKTOR *** */
#define EMAIL_ID(e) (e).id
#define SENDER_ID(e) (e).senderId
#define RECIPIENT_ID(e) (e).recipientId
#define CC_RECIPIENT_ID(e) (e).ccRecipientId
#define TIMESTAMP(e) (e).timestamp
#define SUBJECT(e) (e).subject
#define BODY(e) (e).body
#define REPLY_TO_ID(e) (e).replyToId
#define IS_READ(e) (e).isRead
#define IS_READCC(e) (e).isReadCC
#define IS_STARRED(e) (e).isStarred
#define IMPORTANCE(e) (e).importance

#endif