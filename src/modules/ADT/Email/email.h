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

/* *** KONSTRUKTOR DRAFT *** */
void buatDraft(Email *email);
/* Membuat draft baru.*/
/* I.S. Tidak ada draft yang dibuat.*/
/* F.S. Draft baru berhasil dibuat dan masuk ke menu pembuatan draft.*/
/* Jika ada draft yang sudah dibuat, draft akan prosedur akan memanggil draft lama.*/

void batalDraft(Email *email);
/* I.S. Draft sedang dalam proses pembuatan atau penyuntingan.*/
/* F.S. Draft dihapus dan program keluar dari menu pembuatan draft.*/

void ubahDraft(Email *email, Email *newEmail);
/* I.S. Draft sudsh ada dan belum dikirim.*/
/* F.S. Draft berhasil diubah dan disimpan sebagai versi terbaru.*/

void kirimDraft(Email *email);
/* I.S. Draft tersedua dan siap untuk dikirim.*/
/* F.S. Draft dipindahkan ke daftar email terkirim dan program keluar dari menu pembuatan draft.*/

void lihatDraft(Email email);
/* I.S. Program berada di draft yang tersedia.*/
/* F.S. Informasi dari draft saat ini berhasil ditampilkan.*/

void undoDraft(Email *email, Email *prevEmail);
/* I.S. Ada versi sebelumnya dari draft yang bisa dikembalikan.*/
/* F.S. Draft dikembalikan ke versi sebelumnya (jika ada).*/

void redoDraft(Email *email, Email *prevEmail);
/* I.S. Draft telah di-undo sebelumnya, dan ada versi berikutnya yang bisa dikembalikan.*/
/* F.S. Draft dikembalikan ke versi setelah undo (jika ada)*/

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