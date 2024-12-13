#include <stdio.h>
#include <stdlib.h>
#include "draft.h"
#include "../Email/email.h"
#include "../Stack/stack.h"
#include "../User/user.h"
#include "../Tree/tree.h"
#include "../Pengguna/listpengguna.h"
#include "../../../features/init/init.h"

/* *** KONSTRUKTOR *** */
void CreateDraft(Draft *d)
{
    CreateEmail(&d->content);
    CreateStack(&d->undoStack);
    CreateStack(&d->redoStack);
    d->isActive = false;
}

/* *** OPERASI DRAFT *** */
boolean createNewDraft(Draft *d, ListPengguna users, int senderId, Word recipientEmail, Word ccEmail, Word subject, Word body)
{
    if (isDraftActive(*d))
    {
        printf("\nMaaf, sudah ada draft terbuat! Silahkan finalisasi draft yang sudah dibuat.\n");
        return false;
    }

    // Validasi penerima
    if (!isValidDraftRecipient(users, recipientEmail))
    {
        return false;
    }

    // Validasi CC jika ada
    if (ccEmail.Length > 0 && !isValidDraftCc(users, ccEmail))
    {
        return false;
    }

    // Validasi subject dan body
    if (!isValidDraftSubject(subject) || !isValidDraftBody(body))
    {
        return false;
    }

    // Buat draft baru
    CreateDraft(d);
    d->content.senderId = senderId;

    // Set recipient
    char recipientStr[255];
    cutWord(recipientEmail, recipientStr);
    int recipientId;
    boolean emailExists;
    findEmailID(recipientEmail, &users, &recipientId, &emailExists);
    d->content.recipientId = recipientId;

    // Set CC jika ada
    if (ccEmail.Length > 0)
    {
        char ccStr[255];
        cutWord(ccEmail, ccStr);
        int ccId;
        findEmailID(ccEmail, &users, &ccId, &emailExists);
        d->content.ccRecipientId = ccId;
    }
    else
    {
        d->content.ccRecipientId = EMAIL_MARK;
    }

    // Set subject dan body
    char subjectStr[MAX_SUBJECT_LENGTH];
    char bodyStr[MAX_BODY_LENGTH];
    cutWord(subject, subjectStr);
    cutWord(body, bodyStr);
    stringCopy(d->content.subject, subjectStr);
    stringCopy(d->content.body, bodyStr);

    // Aktifkan draft dan simpan versi awal di undoStack
    d->isActive = true;
    Push(&d->undoStack, d->content);
    clearStack(&d->redoStack); // Pastikan redoStack kosong untuk draft baru

    printf("\nDraft berhasil dibuat\n");
    return true;
}

void cancelDraft(Draft *d)
{
    if (!isDraftActive(*d))
    {
        printf("\nTidak ada draft yang sedang aktif.\n");
        return;
    }

    CreateDraft(d); // Ini akan membuat draft baru dengan undoStack dan redoStack kosong
    printf("\nDraft email berhasil dibatalkan!\n");
}

boolean updateDraft(Draft *d, ListPengguna users, Word recipientEmail, Word ccEmail, Word subject, Word body)
{
    if (!isDraftActive(*d))
    {
        printf("\nTidak ada draft yang sedang aktif.\n");
        return false;
    }

    // Simpan versi lama ke undoStack
    Push(&d->undoStack, d->content);
    // Kosongkan redoStack karena ada perubahan baru
    clearStack(&d->redoStack);

    // Update dengan konten baru (validasi sama seperti createNewDraft)
    if (!isValidDraftRecipient(users, recipientEmail))
    {
        Pop(&d->undoStack, &d->content); // Kembalikan ke versi sebelumnya
        return false;
    }

    if (ccEmail.Length > 0 && !isValidDraftCc(users, ccEmail))
    {
        Pop(&d->undoStack, &d->content);
        return false;
    }

    if (!isValidDraftSubject(subject) || !isValidDraftBody(body))
    {
        Pop(&d->undoStack, &d->content);
        return false;
    }

    // Update konten
    char recipientStr[255], subjectStr[MAX_SUBJECT_LENGTH], bodyStr[MAX_BODY_LENGTH];
    cutWord(recipientEmail, recipientStr);
    cutWord(subject, subjectStr);
    cutWord(body, bodyStr);

    int recipientId;
    boolean emailExists;
    findEmailID(recipientEmail, &users, &recipientId, &emailExists);
    d->content.recipientId = recipientId;

    if (ccEmail.Length > 0)
    {
        char ccStr[255];
        cutWord(ccEmail, ccStr);
        int ccId;
        findEmailID(ccEmail, &users, &ccId, &emailExists);
        d->content.ccRecipientId = ccId;
    }

    stringCopy(d->content.subject, subjectStr);
    stringCopy(d->content.body, bodyStr);

    printf("\nDraft berhasil diubah\n");
    return true;
}

boolean sendDraft(Draft *d, ListDinEmail *emails, Matrix *importanceMatrix)
{
    if (!isDraftActive(*d))
    {
        printf("\nTidak ada draft yang sedang aktif.\n");
        return false;
    }

    // Set timestamp saat pengiriman
    GetCurrentDATETIME(&d->content.timestamp);

    // Kirim email dan update status kepentingan
    boolean success = sendEmail(emails, d->content, importanceMatrix);

    if (success)
    {
        printf("\nDraft Email berhasil dikirim!\n");
        CreateDraft(d); // Reset draft dengan undoStack dan redoStack kosong
        return true;
    }
    else
    {
        printf("\nGagal mengirim draft email.\n");
        return false;
    }
}

void displayDraft(Draft d, ListPengguna l)
{
    if (!isDraftActive(d))
    {
        printf("\nTidak ada draft yang sedang aktif.\n");
        return;
    }

    char recipientEmail[MAX_EMAIL_LENGTH];
    idToEmail(l, d.content.recipientId, recipientEmail);
    printf("\nEmail Penerima: %s", recipientEmail);
    if (d.content.ccRecipientId != EMAIL_MARK)
    {
        char ccEmail[MAX_EMAIL_LENGTH];
        idToEmail(l, d.content.ccRecipientId, ccEmail);
        printf("\nPenerima CC: %s", ccEmail);
    }
    else
    {
        printf("\nPenerima CC: *Tidak Ada*");
    }
    printf("\nSubjek: %s", d.content.subject);
    printf("\nBody:\n%s\n", d.content.body);
}

boolean undoDraft(Draft *d)
{
    if (!isDraftActive(*d))
    {
        printf("\nTidak ada draft yang sedang aktif.\n");
        return false;
    }

    if (isEmptyStack(d->undoStack))
    {
        printf("\nBelum ada perubahan yang dapat di-undo\n");
        return false;
    }

    // Simpan versi sekarang ke redoStack
    Push(&d->redoStack, d->content);

    // Ambil versi sebelumnya dari undoStack
    Email prevVersion;
    Pop(&d->undoStack, &prevVersion);
    d->content = prevVersion;

    printf("\nPerubahan berhasil di-undo\n");
    return true;
}

boolean redoDraft(Draft *d)
{
    if (!isDraftActive(*d))
    {
        printf("\nTidak ada draft yang sedang aktif.\n");
        return false;
    }

    if (isEmptyStack(d->redoStack))
    {
        printf("\nBelum ada perubahan yang dapat di-redo\n");
        return false;
    }

    // Simpan versi sekarang ke undoStack
    Push(&d->undoStack, d->content);

    // Ambil versi yang di-undo dari redoStack
    Email nextVersion;
    Pop(&d->redoStack, &nextVersion);
    d->content = nextVersion;

    printf("\nPerubahan berhasil di-redo\n");
    return true;
}

/* *** VALIDATOR *** */
boolean isDraftActive(Draft d)
{
    return d.isActive;
}

boolean isValidDraftRecipient(ListPengguna users, Word email)
{
    int userId;
    boolean exists;
    findEmailID(email, &users, &userId, &exists);

    if (!exists)
    {
        printf("\nPengguna email dengan alamat %s tidak ditemukan\n", email.TabWord);
        return false;
    }
    return true;
}

boolean isValidDraftCc(ListPengguna users, Word email)
{
    if (email.Length == 0)
        return true;
    return isValidDraftRecipient(users, email);
}

boolean isValidDraftSubject(Word subject)
{
    char subjectStr[MAX_SUBJECT_LENGTH];
    cutWord(subject, subjectStr);
    return isValidSubject(subjectStr);
}

boolean isValidDraftBody(Word body)
{
    char bodyStr[MAX_BODY_LENGTH];
    cutWord(body, bodyStr);
    return isValidBody(bodyStr);
}

#define MAX_REPLY_SUBJECT_LENGTH (MAX_SUBJECT_LENGTH + 10)

/* *** REPLY FUNCTIONS *** */
boolean createReplyDraft(Draft *d, ListDinEmail emails, int originalEmailId, int senderId)
{
    if (isDraftActive(*d))
    {
        printf("\nMaaf, sudah ada draft terbuat! Silahkan finalisasi draft yang sudah dibuat.\n");
        return false;
    }

    // Cari email original
    Email *originalEmail = NULL;
    for (int i = 0; i < emails.neff; i++)
    {
        if (emails.buffer[i].id == originalEmailId)
        {
            originalEmail = &emails.buffer[i];
            break;
        }
    }

    if (originalEmail == NULL)
    {
        printf("\nEmail yang ingin dibalas tidak ditemukan.\n");
        return false;
    }

    // Buat draft baru
    CreateDraft(d);
    d->content.senderId = senderId;
    d->content.recipientId = originalEmail->senderId;
    d->content.ccRecipientId = EMAIL_MARK; // CC perlu diisi manual

    // Format subject untuk reply
    char replySubject[MAX_SUBJECT_LENGTH];
    sprintf(replySubject, "Re[1]: %.*s", MAX_SUBJECT_LENGTH - 8, originalEmail->subject);
    stringCopy(d->content.subject, replySubject);

    d->isActive = true;
    Push(&d->undoStack, d->content);
    clearStack(&d->redoStack); // Pastikan redoStack kosong untuk draft baru

    return true;
}

void saveDraftState(Draft *draft, char *filename)
{
    FILE *f = fopen(filename, "w");
    if (f == NULL)
    {
        printf("Error: Tidak dapat membuka file %s\n", filename);
        return;
    }

    // Tulis status aktif
    fprintf(f, "%d\n", draft->isActive);

    if (draft->isActive)
    {
        // Tulis konten email draft saat ini
        fprintf(f, "%d\n", draft->content.id);
        fprintf(f, "%d\n", draft->content.senderId);
        fprintf(f, "%d\n", draft->content.recipientId);
        fprintf(f, "%d\n", draft->content.ccRecipientId);
        fprintf(f, "%s\n", draft->content.subject);
        // Gunakan escape character untuk newline dalam body
        for (int i = 0; draft->content.body[i] != '\0'; i++)
        {
            if (draft->content.body[i] == '\n')
            {
                fprintf(f, "\\n");
            }
            else
            {
                fprintf(f, "%c", draft->content.body[i]);
            }
        }
        fprintf(f, "\n");

        // Tulis stack undo
        fprintf(f, "%d\n", stackLength(draft->undoStack)); // Jumlah email dalam stack
        for (int i = 0; i <= draft->undoStack.idxTop; i++)
        {
            Email e = draft->undoStack.buffer[i];
            fprintf(f, "%d\n", e.id);
            fprintf(f, "%d\n", e.senderId);
            fprintf(f, "%d\n", e.recipientId);
            fprintf(f, "%d\n", e.ccRecipientId);
            fprintf(f, "%s\n", e.subject);
            // Tulis body dengan escape character
            for (int j = 0; e.body[j] != '\0'; j++)
            {
                if (e.body[j] == '\n')
                {
                    fprintf(f, "\\n");
                }
                else
                {
                    fprintf(f, "%c", e.body[j]);
                }
            }
            fprintf(f, "\n");
        }

        // Tulis stack redo dengan format yang sama
        fprintf(f, "%d\n", stackLength(draft->redoStack));
        for (int i = 0; i <= draft->redoStack.idxTop; i++)
        {
            Email e = draft->redoStack.buffer[i];
            fprintf(f, "%d\n", e.id);
            fprintf(f, "%d\n", e.senderId);
            fprintf(f, "%d\n", e.recipientId);
            fprintf(f, "%d\n", e.ccRecipientId);
            fprintf(f, "%s\n", e.subject);
            for (int j = 0; e.body[j] != '\0'; j++)
            {
                if (e.body[j] == '\n')
                {
                    fprintf(f, "\\n");
                }
                else
                {
                    fprintf(f, "%c", e.body[j]);
                }
            }
            fprintf(f, "\n");
        }
    }

    fclose(f);
}

void loadDraftState(Draft *draft, char *filename)
{
    FILE *f = fopen(filename, "r");
    if (f == NULL)
    {
        printf("Error: File %s tidak ditemukan\n", filename);
        return;
    }

    // Inisialisasi draft baru
    CreateDraft(draft);

    // Baca status aktif
    int isActive;
    fscanf(f, "%d\n", &isActive);
    draft->isActive = isActive;

    if (isActive)
    {
        // Baca konten email draft
        fscanf(f, "%d\n", &draft->content.id);
        fscanf(f, "%d\n", &draft->content.senderId);
        fscanf(f, "%d\n", &draft->content.recipientId);
        fscanf(f, "%d\n", &draft->content.ccRecipientId);

        // Baca subject
        fgets(draft->content.subject, MAX_SUBJECT_LENGTH, f);
        draft->content.subject[stringSpan(draft->content.subject, "\n")] = 0;

        // Baca body dengan handling escape character
        char c;
        int idx = 0;
        while ((c = fgetc(f)) != '\n')
        {
            if (c == '\\' && (c = fgetc(f)) == 'n')
            {
                draft->content.body[idx++] = '\n';
            }
            else
            {
                draft->content.body[idx++] = c;
            }
        }
        draft->content.body[idx] = '\0';

        // Baca stack undo
        int undoCount;
        fscanf(f, "%d\n", &undoCount);
        for (int i = 0; i < undoCount; i++)
        {
            Email e;
            CreateEmail(&e);
            fscanf(f, "%d\n", &e.id);
            fscanf(f, "%d\n", &e.senderId);
            fscanf(f, "%d\n", &e.recipientId);
            fscanf(f, "%d\n", &e.ccRecipientId);

            fgets(e.subject, MAX_SUBJECT_LENGTH, f);
            e.subject[stringSpan(e.subject, "\n")] = 0;

            // Baca body
            idx = 0;
            while ((c = fgetc(f)) != '\n')
            {
                if (c == '\\' && (c = fgetc(f)) == 'n')
                {
                    e.body[idx++] = '\n';
                }
                else
                {
                    e.body[idx++] = c;
                }
            }
            e.body[idx] = '\0';

            Push(&draft->undoStack, e);
        }

        // Baca stack redo dengan format yang sama
        int redoCount;
        fscanf(f, "%d\n", &redoCount);
        for (int i = 0; i < redoCount; i++)
        {
            Email e;
            CreateEmail(&e);
            fscanf(f, "%d\n", &e.id);
            fscanf(f, "%d\n", &e.senderId);
            fscanf(f, "%d\n", &e.recipientId);
            fscanf(f, "%d\n", &e.ccRecipientId);

            fgets(e.subject, MAX_SUBJECT_LENGTH, f);
            e.subject[stringSpan(e.subject, "\n")] = 0;

            idx = 0;
            while ((c = fgetc(f)) != '\n')
            {
                if (c == '\\' && (c = fgetc(f)) == 'n')
                {
                    e.body[idx++] = '\n';
                }
                else
                {
                    e.body[idx++] = c;
                }
            }
            e.body[idx] = '\0';

            Push(&draft->redoStack, e);
        }
    }

    fclose(f);
}

/* *** OPERASI DRAFT DENGAN NOTIFIKASI *** */
boolean createNewDraftWithNotification(Draft *d, ListPengguna users, int senderId,
                                       Word recipientEmail, Word ccEmail, Word subject, Word body, Matrix *importanceMatrix)
{

    if (isDraftActive(*d))
    {
        printf("\nMaaf, sudah ada draft terbuat! Silahkan finalisasi draft yang sudah dibuat.\n");
        return false;
    }

    // Validasi penerima
    if (!isValidDraftRecipient(users, recipientEmail))
    {
        return false;
    }

    // Validasi CC jika ada
    if (ccEmail.Length > 0 && !isValidDraftCc(users, ccEmail))
    {
        return false;
    }

    // Validasi subject dan body
    if (!isValidDraftSubject(subject) || !isValidDraftBody(body))
    {
        return false;
    }

    // Buat draft baru
    CreateDraft(d);
    d->content.senderId = senderId;

    // Set recipient
    char recipientStr[255];
    cutWord(recipientEmail, recipientStr);
    int recipientId;
    boolean emailExists;
    findEmailID(recipientEmail, &users, &recipientId, &emailExists);
    d->content.recipientId = recipientId;

    // Set CC jika ada
    if (ccEmail.Length > 0)
    {
        char ccStr[255];
        cutWord(ccEmail, ccStr);
        int ccId;
        findEmailID(ccEmail, &users, &ccId, &emailExists);
        d->content.ccRecipientId = ccId;
    }
    else
    {
        d->content.ccRecipientId = EMAIL_MARK;
    }

    // Set subject dan body
    char subjectStr[MAX_SUBJECT_LENGTH];
    char bodyStr[MAX_BODY_LENGTH];
    cutWord(subject, subjectStr);
    cutWord(body, bodyStr);
    stringCopy(d->content.subject, subjectStr);
    stringCopy(d->content.body, bodyStr);

    // Set importance awal berdasarkan matriks kepentingan
    d->content.importance = getEmailImportance(*importanceMatrix, d->content);

    d->isActive = true;
    Push(&d->undoStack, d->content);
    clearStack(&d->redoStack);

    printf("\nDraft berhasil dibuat\n");
    return true;
}

boolean sendDraftWithNotification(Draft *d, ListDinEmail *emails,
                                  Matrix *importanceMatrix, NotificationManager *nm)
{

    if (!isDraftActive(*d))
    {
        printf("\nTidak ada draft yang sedang aktif.\n");
        return false;
    }

    // Set timestamp pengiriman
    GetCurrentDATETIME(&d->content.timestamp);

    // Update importance matrix dan nilai importance
    // updateImportanceOnSend(importanceMatrix, d->content);
    // d->content.importance = getEmailImportance(*importanceMatrix, d->content);

    // Kirim email
    if (!sendEmailWithNotification(emails, d->content, importanceMatrix,
                                   getUserNotifications(nm, d->content.recipientId)))
    {
        printf("\nGagal mengirim draft email.\n");
        return false;
    }

    // Jika ada CC, buat notifikasi untuk penerima CC
    if (d->content.ccRecipientId != EMAIL_MARK)
    {
        Notifikasi *ccNotif = getUserNotifications(nm, d->content.ccRecipientId);
        if (ccNotif != NULL)
        {
            Email ccEmail = d->content;
            ccEmail.recipientId = d->content.ccRecipientId;
            ccEmail.ccRecipientId = EMAIL_MARK;
            createEmailNotification(ccEmail, *importanceMatrix, ccNotif);
        }
    }

    printf("\nDraft Email berhasil dikirim!\n");
    CreateDraft(d); // Reset draft
    return true;
}

boolean isReplySubject(char *subject)
{
    return stringNCompare(subject, "Re[", 3);
}

boolean createReplyDraftWithNotification(Draft *d, ListDinEmail *emails, int originalEmailId, int senderId, Matrix *importanceMatrix, NotificationManager *nm, Tree emailThread)
{
    if (isDraftActive(*d))
    {
        printf("\nMaaf, sudah ada draft terbuat! Silahkan finalisasi draft yang sudah dibuat.\n");
        return false;
    }

    // Cari email original
    Email *originalEmail = NULL;
    for (int i = 0; i < emails->neff; i++)
    {
        if (emails->buffer[i].id == originalEmailId)
        {
            originalEmail = &emails->buffer[i];
            break;
        }
    }

    if (originalEmail == NULL)
    {
        printf("\nEmail yang ingin dibalas tidak ditemukan.\n");
        return false;
    }

    // Buat draft baru untuk balasan
    CreateDraft(d);
    d->content.senderId = senderId;
    d->content.recipientId = originalEmail->senderId;
    d->content.ccRecipientId = EMAIL_MARK; // CC diisi nanti oleh pengguna
    d->content.replyToId = originalEmailId;

    // Format subject untuk reply
    int depth = getEmailDepth(emailThread, originalEmailId) + 1;
    char replySubject[MAX_SUBJECT_LENGTH + 20]; // Tambahkan buffer untuk "Re[i]: "
    if (isReplySubject(originalEmail->subject))
    {
        sprintf(replySubject, "Re[%d]: %s", depth, originalEmail->subject + 6); // Skip "Re[i]: "
    }
    else
    {
        sprintf(replySubject, "Re[%d]: %s", depth, originalEmail->subject);
    }
    stringCopy(d->content.subject, replySubject);

    // Isi body kosong, nanti diisi oleh pengguna
    d->content.body[0] = '\0';

    d->isActive = true;
    Push(&d->undoStack, d->content);
    clearStack(&d->redoStack);

    return true;
}

void handleReplyNotification(Email reply, Tree *emailThread,
                             Matrix *importanceMatrix, NotificationManager *nm)
{

    // Tambahkan reply ke thread
    addReply(emailThread, reply, reply.replyToId);

    // Dapatkan notifikasi penerima
    Notifikasi *recipientNotif = getUserNotifications(nm, reply.recipientId);
    if (recipientNotif != NULL)
    {
        // Buat notifikasi dengan format khusus untuk balasan
        Notification newNotif;
        newNotif.time = DATETIMEToSeconds(reply.timestamp);
        newNotif.importance = reply.importance;

        // Format subject untuk menunjukkan ini balasan
        char notifSubject[150];
        sprintf(notifSubject, "Reply to: %s", reply.subject);
        stringCopy(newNotif.subject, notifSubject);

        enqueueNotifikasi(recipientNotif, newNotif);
    }
}