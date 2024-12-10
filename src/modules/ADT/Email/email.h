#ifndef EMAIL_H
#define EMAIL_H

#include "../../boolean.h"
#include "../Draft/draft.h"
#include "../Matrix/matrix.h"
#include "../Datetime/datetime.h"
#include "../MesinKata/mesinkata.h"
#include "../Pengguna/listpengguna.h"
#include "../../../features/notifikasi/notifikasi.h"

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_EMAILS 1000
#define EMAIL_MARK -1

typedef struct
{
   int id;                           /* ID unik email */
   int senderId;                     /* ID pengirim */
   int recipientId;                  /* ID penerima utama */
   int ccRecipientId;                /* ID penerima CC, -1 jika tidak ada */
   DATETIME timestamp;               /* Waktu pengiriman */
   char subject[MAX_SUBJECT_LENGTH]; /* Subjek email */
   char body[MAX_BODY_LENGTH];       /* Isi email */
   int replyToId;                    /* ID email yang dibalas, -1 jika bukan balasan */
   boolean isRead;                   /* Status sudah dibaca atau belum */
   boolean isStarred;                /* Status untuk fitur Starred Email (bonus) */
   int importance;                   /* Nilai kepentingan email */
} Email;

typedef struct
{
   Email buffer[MAX_EMAILS]; /* Buffer penyimpanan email */
   int neff;                 /* Jumlah email efektif */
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
#define IS_STARRED(e) (e).isStarred
#define IMPORTANCE(e) (e).importance

/* *** KONSTRUKTOR DRAFT *** */
Email createDraft(int senderId, int recipientId, int ccRecipientId,
                  char *subject, char *body);
/* Membuat draft email baru */
/* I.S. Semua parameter terdefinisi */
/* F.S. Mengembalikan email dengan properti yang sesuai */

/* *** OPERASI DRAFT *** */
boolean isValidRecipient(ListPengguna l, int recipientId);
/* Mengecek apakah penerima email valid */

boolean sendEmail(ListDinEmail *l, Email draft, int importance);
/* Mengirim draft email */
/* I.S. draft terdefinisi, importance >= 0 */
/* F.S. Email terkirim dan masuk ke list l, mengembalikan true jika berhasil */

/* *** OPERASI INBOX *** */
void markAsRead(ListDinEmail *l, int emailId);
/* Menandai email sebagai sudah dibaca */
/* I.S. l terdefinisi, emailId valid */
/* F.S. Email dengan id=emailId ditandai sudah dibaca */

void sortByTimestamp(ListDinEmail *l);
/* Mengurutkan email berdasarkan timestamp */
/* I.S. l terdefinisi */
/* F.S. l terurut menurun berdasarkan timestamp */

void getUnreadEmails(ListDinEmail l, ListDinEmail *unread);
/* Mendapatkan daftar email yang belum dibaca */
/* I.S. l terdefinisi */
/* F.S. unread berisi email-email yang belum dibaca */

void displayEmail(Email e);
/* Menampilkan detail sebuah email */
/* I.S. e terdefinisi */
/* F.S. Informasi email ditampilkan ke layar */

void displayInbox(ListDinEmail l, int page, int itemsPerPage);
/* Menampilkan inbox dengan pagination */
/* I.S. l terdefinisi, page >= 1, itemsPerPage > 0 */
/* F.S. Halaman inbox yang sesuai ditampilkan ke layar */

/* *** OPERASI STARRED EMAIL (BONUS) *** */
void toggleStar(ListDinEmail *l, int emailId);
/* Toggle status starred sebuah email */
/* I.S. l terdefinisi, emailId valid */
/* F.S. Status starred email berubah */

void getStarredEmails(ListDinEmail l, ListDinEmail *starred);
/* Mendapatkan daftar email yang ditandai starred */
/* I.S. l terdefinisi */
/* F.S. starred berisi email-email yang bertanda star */

/* *** VALIDASI *** */
boolean isValidEmailId(ListDinEmail l, int emailId);
/* Mengecek apakah ID email valid
   I.S. l terdefinisi
   F.S. Mengembalikan true jika emailId ada dalam list l */

boolean isValidSubject(char *subject);
/* Mengecek apakah subject valid
   Mengembalikan true jika:
   - subject tidak kosong
   - panjang subject < MAX_SUBJECT_LENGTH */

boolean isValidBody(char *body);
/* Mengecek apakah body valid
   Mengembalikan true jika:
   - body tidak kosong
   - panjang body < MAX_BODY_LENGTH */

/* *** FUNGSI TAMBAHAN UNTUK DRAFT *** */
void generateEmailId(Email *email);
/* Membuat ID unik untuk email baru
   I.S. email terdefinisi
   F.S. email.id terisi dengan ID unik yang baru */

void formatReplySubject(char *subject, int depth);
/* Memformat subject untuk email balasan
   I.S. subject terdefinisi, depth >= 1
   F.S. subject terformat menjadi "Re[depth]: <subject awal>" */

int getEmailDepth(char *subject);
/* Mendapatkan kedalaman balasan dari subject
   Mengembalikan:
   - 0 jika bukan email balasan
   - Nilai X jika format "Re[X]: ..." */

void copyEmail(Email *dest, Email src);
/* Menyalin isi email
   I.S. dest dan src terdefinisi
   F.S. dest berisi salinan dari src */

boolean isValidDraft(Email draft);
/* Mengecek apakah draft email valid untuk dikirim
   Mengembalikan true jika:
   - Memiliki penerima valid
   - Subject valid
   - Body valid */

/* *** STATUS KEPENTINGAN FUNCTIONS *** */
void updateImportanceOnSend(Matrix *importanceMatrix, Email email);
/* Memperbarui matriks status kepentingan saat email dikirim
   I.S. importanceMatrix terdefinisi, email valid
   F.S. Nilai kepentingan di matriks diupdate:
        - Jika ada CC: sender->recipient dan sender->cc masing-masing +1
        - Jika tidak ada CC: sender->recipient +1 */

boolean isEmailImportant(Matrix importanceMatrix, Email email, int minImportance);
/* Mengecek apakah sebuah email dianggap penting berdasarkan matriks kepentingan
   Mengembalikan true jika:
   - Tingkat kepentingan antara pengirim dan penerima >= minImportance, atau
   - Tingkat kepentingan antara pengirim dan CC >= minImportance (jika ada CC) */

int getEmailImportance(Matrix importanceMatrix, Email email);
/* Mendapatkan nilai kepentingan maksimum dari sebuah email
   Mengembalikan nilai maksimum antara:
   - Tingkat kepentingan pengirim->penerima
   - Tingkat kepentingan pengirim->CC (jika ada CC) */

/* Modify sendEmail to include importance matrix */
boolean sendEmail(ListDinEmail *l, Email draft, Matrix *importanceMatrix);
/* I.S. l terdefinisi, draft valid, importanceMatrix terdefinisi
   F.S. - Email terkirim dan ditambahkan ke list l
        - Status kepentingan di importanceMatrix diupdate
        - Mengembalikan true jika berhasil */

void handleReply(Tree *emailTree, Email originalEmail, Draft *draft);
/* Menangani pembuatan balasan email
   I.S. emailTree terdefinisi, originalEmail adalah email yang akan dibalas,
        draft adalah draft yang akan digunakan untuk balasan
   F.S. Draft diisi dengan format balasan yang sesuai dan
        terintegrasi dengan tree email */

/* *** NOTIFICATION RELATED FUNCTIONS *** */
void createEmailNotification(Email e, Matrix importanceMatrix, Notifikasi *notif);
/* Membuat notifikasi dari sebuah email
   I.S. email terdefinisi, importanceMatrix terdefinisi, notif terdefinisi
   F.S. Notifikasi baru ditambahkan ke queue notifikasi jika email dianggap penting */

boolean isNotificationWorthy(Email e, Matrix importanceMatrix);
/* Mengecek apakah sebuah email layak dibuat notifikasinya
   Mengembalikan true jika:
   - Email belum dibaca (isRead = false)
   - Level importance melebihi threshold
   - Bukan email dari draft yang belum selesai */

/* *** OPERASI PENGIRIMAN EMAIL DENGAN NOTIFIKASI *** */
boolean sendEmailWithNotification(ListDinEmail *l, Email draft, Matrix *importanceMatrix, Notifikasi *notif);
/* Mengirim email dan membuat notifikasi jika perlu
   I.S. l, draft, importanceMatrix, dan notif terdefinisi
   F.S. - Email terkirim dan ditambahkan ke list l
        - Notifikasi dibuat jika email dianggap penting
        - Mengembalikan true jika berhasil */

#endif