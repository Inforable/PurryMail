/* File: draft.h */
#ifndef DRAFT_H
#define DRAFT_H

#include "../../boolean.h"
#include "../User/user.h"
#include "../Email/email.h"
#include "../Stack/stack.h"
#include "../Datetime/datetime.h"
#include "../Pengguna/listpengguna.h"
#include "../../../features/notifikasi/notifikasi.h"

typedef struct
{
   Email content;    // Konten email draft
   Stack undoStack;  // Stack untuk UNDO
   Stack redoStack;  // Stack untuk REDO
   boolean isActive; // Status apakah sedang dalam mode draft
} Draft;

/* *** KONSTRUKTOR *** */
void CreateDraft(Draft *d);
/* I.S. d sembarang */
/* F.S. d terdefinisi kosong dengan content kosong, versions kosong, dan isActive false */

/* *** OPERASI DRAFT *** */
boolean createNewDraft(Draft *d, ListPengguna users, int senderId, Word recipientEmail, Word ccEmail, Word subject, Word body);
/* Membuat draft baru dengan konten yang diberikan
   I.S. d terdefinisi, users terdefinisi, semua parameter valid
   F.S. Draft dibuat jika belum ada draft aktif, mengembalikan true jika berhasil */

void cancelDraft(Draft *d);
/* I.S. d terdefinisi
   F.S. d dikembalikan ke kondisi awal (tidak aktif) */

boolean updateDraft(Draft *d, ListPengguna users, Word recipientEmail, Word ccEmail, Word subject, Word body);
/* Mengupdate konten draft yang ada
   I.S. d terdefinisi dan aktif, semua parameter valid
   F.S. Konten draft diperbarui, versi lama disimpan di stack, mengembalikan true jika berhasil */

boolean sendDraft(Draft *d, ListDinEmail *emails, Matrix *importanceMatrix);
/* Mengirim draft sebagai email
   I.S. d terdefinisi dan aktif, emails terdefinisi, importanceMatrix terdefinisi
   F.S. - Draft dikonversi menjadi email dan ditambahkan ke emails
        - Status kepentingan di importanceMatrix diupdate
        - Draft menjadi tidak aktif
        - Mengembalikan true jika berhasil */

void displayDraft(Draft d);
/* I.S. d terdefinisi
   F.S. Menampilkan konten draft ke layar sesuai format */

boolean undoDraft(Draft *d);
/* Mengembalikan draft ke versi sebelumnya
   I.S. d terdefinisi dan aktif
   F.S. Konten draft kembali ke versi sebelumnya jika ada, mengembalikan true jika berhasil */

boolean redoDraft(Draft *d);
/* Mengembalikan draft ke versi setelahnya (yang di-undo)
   I.S. d terdefinisi dan aktif
   F.S. Konten draft kembali ke versi setelahnya jika ada, mengembalikan true jika berhasil */

/* *** VALIDATOR *** */
boolean isDraftActive(Draft d);
/* Mengecek apakah draft sedang aktif */

boolean isValidDraftRecipient(ListPengguna users, Word email);
/* Mengecek apakah email penerima valid dan terdaftar */

boolean isValidDraftCc(ListPengguna users, Word email);
/* Mengecek apakah email CC valid dan terdaftar (boleh kosong) */

boolean isValidDraftSubject(Word subject);
/* Mengecek apakah subject valid (tidak kosong dan tidak terlalu panjang) */

boolean isValidDraftBody(Word body);
/* Mengecek apakah body valid (tidak kosong dan tidak terlalu panjang) */

/* *** REPLY FUNCTIONS *** */
boolean createReplyDraft(Draft *d, ListDinEmail emails, int originalEmailId, int senderId);
/* Membuat draft balasan untuk email tertentu
   I.S. d terdefinisi, emails terdefinisi, originalEmailId valid
   F.S. Draft balasan dibuat dengan format yang sesuai */

void saveDraftState(Draft *draft, char *filename);
/* Menyimpan state draft ke file
   I.S. draft terdefinisi, filename adalah nama file yang valid
   F.S. State draft tersimpan ke file, termasuk:
        - Status aktif/tidak
        - Konten email draft saat ini
        - Stack undo/redo jika ada */

void loadDraftState(Draft *draft, char *filename);
/* Memuat state draft dari file
   I.S. draft sudah diinisialisasi, filename adalah nama file yang valid
   F.S. State draft termuat dari file, termasuk:
        - Status aktif/tidak
        - Konten email draft
        - Stack undo/redo */

/* *** OPERASI DRAFT DENGAN NOTIFIKASI *** */
boolean createNewDraftWithNotification(Draft *d, ListPengguna users, int senderId,
                                       Word recipientEmail, Word ccEmail, Word subject, Word body, Matrix *importanceMatrix);
/* Membuat draft baru dengan konten yang diberikan dan mempersiapkan notifikasi
   I.S. d terdefinisi, users terdefinisi, semua parameter valid
   F.S. Draft dibuat jika belum ada draft aktif, mengembalikan true jika berhasil */

boolean sendDraftWithNotification(Draft *d, ListDinEmail *emails,
                                  Matrix *importanceMatrix, NotificationManager *nm);
/* Mengirim draft sebagai email dengan notifikasi
   I.S. d terdefinisi dan aktif, emails terdefinisi, importanceMatrix terdefinisi
   F.S. - Draft dikonversi menjadi email dan ditambahkan ke emails
        - Notifikasi dibuat jika perlu
        - Draft menjadi tidak aktif
        - Mengembalikan true jika berhasil */

/* *** OPERASI REPLY DENGAN NOTIFIKASI *** */
boolean createReplyDraftWithNotification(Draft *d, ListDinEmail *emails,
                                         int originalEmailId, int senderId, Matrix *importanceMatrix, NotificationManager *nm);
/* Membuat draft balasan dengan persiapan notifikasi
   I.S. d terdefinisi, emails terdefinisi, originalEmailId valid
   F.S. Draft balasan dibuat dengan format yang sesuai dan persiapan notifikasi */

void handleReplyNotification(Email reply, Tree *emailThread,
                             Matrix *importanceMatrix, NotificationManager *nm);
/* Menangani notifikasi untuk email balasan
   I.S. reply terdefinisi, emailThread terdefinisi
   F.S. Notifikasi balasan dibuat jika diperlukan */

#endif