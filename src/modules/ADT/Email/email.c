#include <stdio.h>
#include <string.h>
#include "email.h"
#include "init.h"


/* *** KREATOR *** */
void CreateEmail(Email *email)
{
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

void CreateListDinEmail(ListDinEmail *l)
{
    l->neff = 0;
    for (int i = 0; i < MAX_EMAILS; i++)
    {
        CreateEmail(&(l->buffer[i]));
    }
}

/* *** MANAJEMEN MEMORI *** */
void insertEmail(ListDinEmail *l, Email val)
{
    if (l->neff < MAX_EMAILS)
    {
        l->buffer[l->neff] = val;
        l->neff++;
    }
}

/* *** KONSTRUKTOR DRAFT *** */
Email createDraft(int senderId, int recipientId, int ccRecipientId,
                  char *subject, char *body)
{
    Email draft;
    CreateEmail(&draft);

    draft.senderId = senderId;
    draft.recipientId = recipientId;
    draft.ccRecipientId = ccRecipientId;

    stringCopy(draft.subject, subject);
    stringCopy(draft.body, body);

    draft.replyToId = EMAIL_MARK;
    draft.isRead = false;
    draft.isStarred = false;

    return draft;
}

/* *** OPERASI DRAFT *** */
boolean isValidRecipient(ListPengguna l, int recipientId)
{
    // Validasi ID penerima ada dalam list pengguna
    for (int i = 0; i < ListPenggunaLength(l); i++)
    {
        if (l.contents[i].id == recipientId)
        {
            return true;
        }
    }
    return false;
}

/* *** OPERASI INBOX *** */
void markAsRead(ListDinEmail *l, int emailId)
{
    for (int i = 0; i < l->neff; i++)
    {
        if (l->buffer[i].id == emailId)
        {
            l->buffer[i].isRead = true;
            break;
        }
    }
}

void sortByTimestamp(ListDinEmail *l)
{
    // Implementasi sorting (misalnya bubble sort) berdasarkan timestamp
    for (int i = 0; i < l->neff - 1; i++)
    {
        for (int j = 0; j < l->neff - i - 1; j++)
        {
            if (isDatetimeLess(TIMESTAMP(l->buffer[j + 1]), TIMESTAMP(l->buffer[j])))
            {
                Email temp = l->buffer[j];
                l->buffer[j] = l->buffer[j + 1];
                l->buffer[j + 1] = temp;
            }
        }
    }
}

void getUnreadEmails(ListDinEmail l, ListDinEmail *unread)
{
    CreateListDinEmail(unread);
    for (int i = 0; i < l.neff; i++)
    {
        if (!l.buffer[i].isRead)
        {
            insertEmail(unread, l.buffer[i]);
        }
    }
}

void displayEmail(Email e, Tree emailThread)
{
    printf("[----------------------------[ Baca Pesan ]---------------------------]\n");
    printf("| Inbox ID: EMAIL%03d                                                  |\n", e.id);
    printf("| Subject: %-52s|\n", e.subject);
    printf("| Pengirim: USER%03d                                                   |\n", e.senderId);
    if (e.ccRecipientId != EMAIL_MARK)
    {
        printf("| Cc: USER%03d                                                        |\n", e.ccRecipientId);
    }
    printf("| Timestamp: ");
    TulisDATETIME(e.timestamp);
    printf("                                       |\n");
    printf("[---------------------------------------------------------------------]\n\n");

    // If this is a reply, display the thread history
    if (e.replyToId != EMAIL_MARK && emailThread != NULL)
    {
        displayReplyThread(emailThread, e.id);
    }

    // Display current email body
    printf("%s\n", e.body);
    printf("[---------------------------------------------------------------------]\n");
}

void displayInbox(ListDinEmail l, int page, int itemsPerPage)
{
    int startIdx = (page - 1) * itemsPerPage;
    int endIdx = startIdx + itemsPerPage;
    if (endIdx > l.neff)
        endIdx = l.neff;

    int totalPages = (l.neff + itemsPerPage - 1) / itemsPerPage;

    printf("[------------------ Anda memiliki %d pesan pada Inbox ----------------]\n", l.neff);
    printf("[---------------------------[ Daftar Inbox ]--------------------------]\n");
    printf("[---------------------------------------------------------------------]\n");
    printf("| Email ID | Subject  | Pengirim       | Status  | Timestamp          |\n");

    for (int i = startIdx; i < endIdx; i++)
    {
        Email e = l.buffer[i];
        printf("| EMAIL%03d | %-8s | USER%03d       | %-7s | ",
               e.id, e.subject, e.senderId,
               e.isRead ? "Read" : "Unread");
        TulisDATETIME(e.timestamp);
        printf(" |\n");
    }

    printf("[---------------------------------------------------------------------]\n");
    printf("[--------------------         Page [%d]/[%d]        --------------------]\n",
           page, totalPages);
    printf("[---------------------------------------------------------------------]\n");
}

void displayDraft(Draft d)
{
    if (!isDraftActive(d))
    {
        printf("\nTidak ada draft yang sedang aktif.\n");
        return;
    }

    printf("\nEmail Penerima: USER%03d\n", d.content.recipientId);
    printf("Penerima CC: %s\n",
           d.content.ccRecipientId == EMAIL_MARK ? "*Tidak Ada*" : "USER%03d");
    printf("Subjek: %s\n", d.content.subject);
    printf("Body:\n%s\n", d.content.body);
}

void displayDraftPrompts()
{
    printf("Masukkan Email Penerima: ");
    printf("Masukkan Penerima CC: ");
    printf("Masukkan Subjek: ");
    printf("Masukkan Body:\n");
}

/* *** OPERASI STARRED EMAIL (BONUS) *** */
void toggleStar(ListDinEmail *l, int emailId)
{
    for (int i = 0; i < l->neff; i++)
    {
        if (l->buffer[i].id == emailId)
        {
            l->buffer[i].isStarred = !l->buffer[i].isStarred;
            break;
        }
    }
}

void getStarredEmails(ListDinEmail l, ListDinEmail *starred)
{
    CreateListDinEmail(starred);
    for (int i = 0; i < l.neff; i++)
    {
        if (l.buffer[i].isStarred)
        {
            insertEmail(starred, l.buffer[i]);
        }
    }
}

/* *** VALIDASI *** */
boolean isValidEmailId(ListDinEmail l, int emailId)
{
    for (int i = 0; i < l.neff; i++)
    {
        if (l.buffer[i].id == emailId)
        {
            return true;
        }
    }
    return false;
}

boolean isValidSubject(char *subject)
{
    int len = stringLength(subject);
    return len > 0 && len < MAX_SUBJECT_LENGTH;
}

boolean isValidBody(char *body)
{
    int len = stringLength(body);
    return len > 0 && len < MAX_BODY_LENGTH;
}

void generateEmailId(Email *email)
{
    static int nextId = 1;
    email->id = nextId++;
}

void formatReplySubject(char *subject, int depth)
{
    char temp[MAX_SUBJECT_LENGTH];
    stringCopy(temp, subject);
    sprintf(subject, "Re[%d]: %s", depth, temp);
}

int getEmailDepth(char *subject)
{
    int depth = 0;
    // Format: "Re[X]: Subject"
    if (stringNCompare(subject, "Re[", 3))
    {
        // Cari angka setelah "Re["
        int i = 3; // posisi setelah "Re["
        int num = 0;

        // Baca angka sampai bertemu ']'
        while (subject[i] != ']' && subject[i] != '\0')
        {
            if (subject[i] >= '0' && subject[i] <= '9')
            {
                num = num * 10 + (subject[i] - '0');
            }
            i++;
        }
        depth = num;
    }
    return depth;
}

boolean isValidDraft(Email draft)
{
    return draft.recipientId != EMAIL_MARK &&
           isValidSubject(draft.subject) &&
           isValidBody(draft.body);
}

void copyEmail(Email *dest, Email src)
{
    *dest = src; // Karena semua field adalah tipe dasar, copy langsung aman
}

void updateImportanceOnSend(Matrix *importanceMatrix, Email email)
{
    // Update importance sender -> recipient
    incrementImportance(importanceMatrix, email.senderId, email.recipientId);

    // If there's a CC recipient, update importance sender -> CC
    if (email.ccRecipientId != EMAIL_MARK)
    {
        incrementImportance(importanceMatrix, email.senderId, email.ccRecipientId);
    }
}

boolean isEmailImportant(Matrix importanceMatrix, Email email, int minImportance)
{
    // Check importance between sender and recipient
    int importanceToRecipient = getImportanceValue(importanceMatrix, email.senderId, email.recipientId);

    // If there's a CC, check importance between sender and CC
    if (email.ccRecipientId != EMAIL_MARK)
    {
        int importanceToCc = getImportanceValue(importanceMatrix, email.senderId, email.ccRecipientId);
        return importanceToRecipient >= minImportance || importanceToCc >= minImportance;
    }

    return importanceToRecipient >= minImportance;
}

int getEmailImportance(Matrix importanceMatrix, Email email)
{
    int importance = getImportanceValue(importanceMatrix, email.senderId, email.recipientId);

    if (email.ccRecipientId != EMAIL_MARK)
    {
        int ccImportance = getImportanceValue(importanceMatrix, email.senderId, email.ccRecipientId);
        if (ccImportance > importance)
        {
            importance = ccImportance;
        }
    }

    return importance;
}

/* Modify the existing sendEmail function */
boolean sendEmail(ListDinEmail *l, Email draft, Matrix *importanceMatrix)
{
    if (l->neff >= MAX_EMAILS)
    {
        return false;
    }

    // Generate email ID and set timestamp
    generateEmailId(&draft);
    GetCurrentDATETIME(&draft.timestamp);

    // Update importance matrix and get importance value
    updateImportanceOnSend(importanceMatrix, draft);
    draft.importance = getEmailImportance(*importanceMatrix, draft);

    // Add email to list
    insertEmail(l, draft);

    return true;
}

void displayReplyThread(Tree t, int emailId)
{
    ListDinEmail thread;
    getEmailThread(t, emailId, &thread);

    // Display all parent emails in the thread except the current one
    for (int i = 0; i < thread.neff - 1; i++)
    {
        Email e = thread.buffer[i];
        printf("[%s]\n", e.subject);
        printf("[---------------------------------------------------------------------]\n");
        printf("%s\n", e.body);
        printf("[---------------------------------------------------------------------]\n\n");
    }
}

int calculateReplyDepth(Tree t, int emailId)
{
    ListDinEmail thread;
    getEmailThread(t, emailId, &thread);
    return thread.neff; // The depth is the number of emails in the thread
}

void formatReplySubject(char *subject, int depth)
{
    char temp[MAX_SUBJECT_LENGTH];
    stringCopy(temp, subject);

    // If the subject is already a reply, extract the original subject
    if (stringNCompare(temp, "Re[", 3))
    {
        // Find the original subject after ": "
        char *originalSubject = strstr(temp, ": ");
        if (originalSubject != NULL)
        {
            originalSubject += 2; // Skip ": "
            sprintf(subject, "Re[%d]: %s", depth, originalSubject);
            return;
        }
    }

    // If it's a new reply
    sprintf(subject, "Re[%d]: %s", depth, temp);
}

void handleReply(Tree *emailTree, Email originalEmail, Draft *draft)
{
    if (isDraftActive(*draft))
    {
        printf("\nMaaf, sudah ada draft terbuat! Silahkan finalisasi draft yang sudah dibuat.\n");
        return;
    }

    // Calculate reply depth
    int depth = calculateReplyDepth(*emailTree, originalEmail.id);

    // Create new draft
    CreateDraft(draft);
    draft->content.senderId = originalEmail.recipientId; // Balasan dari penerima original
    draft->content.recipientId = originalEmail.senderId; // Ke pengirim original
    draft->content.ccRecipientId = EMAIL_MARK;           // CC dikosongkan untuk diisi manual
    draft->content.replyToId = originalEmail.id;         // Set reference ke email yang dibalas

    // Format subject dengan depth yang sesuai
    char newSubject[MAX_SUBJECT_LENGTH];
    stringCopy(newSubject, originalEmail.subject);
    formatReplySubject(newSubject, depth);
    stringCopy(draft->content.subject, newSubject);

    // Aktifkan draft
    draft->isActive = true;

    // Simpan versi awal di undoStack
    Push(&draft->undoStack, draft->content);
    clearStack(&draft->redoStack);
}

boolean createReplyDraft(Draft *d, Tree *emailTree, ListDinEmail *emails, int originalEmailId, int senderId)
{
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

    handleReply(emailTree, *originalEmail, d);
    return true;
}

/* *** NOTIFICATION RELATED FUNCTIONS *** */

void createEmailNotification(Email e, Matrix importanceMatrix, Notifikasi *notif)
{
    if (!isNotificationWorthy(e, importanceMatrix))
    {
        return;
    }

    // Buat notifikasi baru
    Notification newNotif;

    // Convert DATETIME ke detik untuk timestamp notifikasi
    newNotif.time = DATETIMEToSeconds(e.timestamp);

    // Set importance berdasarkan status email
    newNotif.importance = e.importance;

    // Copy subject
    stringCopy(newNotif.subject, e.subject);

    // Masukkan ke queue notifikasi
    enqueueNotifikasi(notif, newNotif);
}

boolean isNotificationWorthy(Email e, Matrix importanceMatrix)
{
    // Email harus belum dibaca
    if (e.isRead)
    {
        return false;
    }

    // Cek importance level berdasarkan matriks kepentingan
    int importance = getImportanceValue(importanceMatrix, e.senderId, e.recipientId);
    if (importance < MIN_INTERACTION_THRESHOLD)
    {
        return false;
    }

    // Jika ada CC, cek juga importance untuk CC
    if (e.ccRecipientId != EMAIL_MARK)
    {
        int ccImportance = getImportanceValue(importanceMatrix, e.senderId, e.ccRecipientId);
        if (ccImportance >= MIN_INTERACTION_THRESHOLD)
        {
            return true;
        }
    }

    return true;
}

boolean sendEmailWithNotification(ListDinEmail *l, Email draft, Matrix *importanceMatrix, Notifikasi *notif)
{
    if (l->neff >= MAX_EMAILS)
    {
        return false;
    }

    // Set timestamp pengiriman
    GetCurrentDATETIME(&draft.timestamp);

    // Generate ID email
    generateEmailId(&draft);

    // Update importance matrix dan set nilai importance email
    updateImportanceOnSend(importanceMatrix, draft);
    draft.importance = getEmailImportance(*importanceMatrix, draft);

    // Tambahkan ke list email
    insertEmail(l, draft);

    // Buat notifikasi untuk penerima utama
    createEmailNotification(draft, *importanceMatrix, notif);

    // Jika ada CC, buat notifikasi terpisah untuk penerima CC
    if (draft.ccRecipientId != EMAIL_MARK)
    {
        // Buat salinan email untuk CC dengan recipientId yang berbeda
        Email ccEmail = draft;
        ccEmail.recipientId = draft.ccRecipientId;
        ccEmail.ccRecipientId = EMAIL_MARK;
        createEmailNotification(ccEmail, *importanceMatrix, notif);
    }

    return true;
}

/* Modifikasi fungsi yang sudah ada untuk mendukung notifikasi */

