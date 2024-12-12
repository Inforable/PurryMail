#include <stdio.h>
#include <stdlib.h>
#include "tree.h"
#include "../Datetime/datetime.h"
#include "../Email/email.h"
#include "../User/user.h"
#include "../Matrix/matrix.h"

/* *** Konstruktor *** */
void CreateTree(Tree *t)
{
    *t = NULL;
}

Address newNode(Email val)
{
    Address p = (Address)malloc(sizeof(Node));
    if (p != NULL)
    {
        p->info = val;
        p->firstChild = NULL;
        p->nextSibling = NULL;
    }
    return p;
}

/* *** Primitif-primitif *** */
boolean isTreeEmpty(Tree t)
{
    return t == NULL;
}

Address findEmailNode(Tree t, int emailId)
{
    if (isTreeEmpty(t))
    {
        return NULL;
    }

    // Cek node saat ini
    if (t->info.id == emailId)
    {
        return t;
    }

    // Cari di anak-anaknya
    Address child = t->firstChild;
    while (child != NULL)
    {
        Address found = findEmailNode(child, emailId);
        if (found != NULL)
        {
            return found;
        }
        child = child->nextSibling;
    }

    return NULL;
}

void addReply(Tree *t, Email reply, int parentId)
{
    if (isTreeEmpty(*t))
    {
        if (reply.replyToId == EMAIL_MARK)
        {
            // Email original
            *t = newNode(reply);
        }
        return;
    }

    Address parent = findEmailNode(*t, parentId);
    if (parent != NULL)
    {
        Address newReply = newNode(reply);
        if (parent->firstChild == NULL)
        {
            parent->firstChild = newReply;
        }
        else
        {
            Address sibling = parent->firstChild;
            while (sibling->nextSibling != NULL)
            {
                sibling = sibling->nextSibling;
            }
            sibling->nextSibling = newReply;
        }
    }
}

void collectThread(Tree t, ListDinEmail *thread)
{
    if (t == NULL)
        return;

    // Tambahkan email saat ini ke thread
    insertEmail(thread, t->info);

    // Proses anak-anaknya secara rekursif
    Address child = t->firstChild;
    while (child != NULL)
    {
        collectThread(child, thread);
        child = child->nextSibling;
    }
}

void getEmailThread(Tree t, int emailId, ListDinEmail *thread)
{
    CreateListDinEmail(thread);

    // Temukan node email yang dimaksud
    Address emailNode = findEmailNode(t, emailId);
    if (emailNode != NULL)
    {
        // Kumpulkan semua email dalam thread
        collectThread(emailNode, thread);
    }
}

void displayEmailThread(Tree t, int emailId)
{
    ListDinEmail thread;
    getEmailThread(t, emailId, &thread);

    // Tampilkan header
    printf("[----------------------------[ Baca Pesan ]---------------------------]\n");
    printf("| Inbox ID: EMAIL%03d                                                  |\n", emailId);

    // Tampilkan setiap email dalam thread
    for (int i = 0; i < thread.neff; i++)
    {
        Email e = thread.buffer[i];

        // Tampilkan subject untuk setiap email dalam thread
        if (i > 0)
        {
            printf("[%s]\n", e.subject);
            printf("[---------------------------------------------------------------------]\n");
        }

        // Tampilkan isi email
        printf("%s\n", e.body);
        printf("[---------------------------------------------------------------------]\n");
    }
}

int countReplies(Tree t, int emailId)
{
    Address emailNode = findEmailNode(t, emailId);
    if (emailNode == NULL)
        return 0;

    int count = 0;
    Address child = emailNode->firstChild;
    while (child != NULL)
    {
        count++;
        count += countReplies(child, child->info.id);
        child = child->nextSibling;
    }

    return count;
}

int getThreadDepth(Tree t, int emailId)
{
    Address emailNode = findEmailNode(t, emailId);
    if (emailNode == NULL)
        return 0;

    int maxDepth = 1; // Current node counts as depth 1
    Address child = emailNode->firstChild;

    while (child != NULL)
    {
        int childDepth = getThreadDepth(child, child->info.id);
        if (childDepth + 1 > maxDepth)
        {
            maxDepth = childDepth + 1;
        }
        child = child->nextSibling;
    }

    return maxDepth;
}

void deallocTreeRec(Address node)
{
    if (node == NULL)
        return;

    // Dealokasi anak-anak terlebih dahulu
    deallocTreeRec(node->firstChild);
    deallocTreeRec(node->nextSibling);

    // Dealokasi node saat ini
    free(node);
}

void deallocTree(Tree *t)
{
    deallocTreeRec(*t);
    *t = NULL;
}

void addReplyWithNotification(Tree *t, Email reply, int parentId,
                              Matrix *importanceMatrix, NotificationManager *nm)
{

    // Tambahkan reply ke tree seperti biasa
    addReply(t, reply, parentId);

    // Update importance matrix
    updateImportanceOnSend(importanceMatrix, reply);

    // Dapatkan node parent untuk informasi thread
    Address parentNode = findEmailNode(*t, parentId);
    if (parentNode != NULL)
    {
        // Set importance level berdasarkan thread context
        int threadDepth = getThreadDepthForNotification(*t, parentId);
        reply.importance = getEmailImportance(*importanceMatrix, reply);

        // Buat notifikasi untuk penerima utama
        Notifikasi *recipientNotif = getUserNotifications(nm, reply.recipientId);
        if (recipientNotif != NULL)
        {
            Notification newNotif;
            newNotif.time = GetSecond(reply.timestamp);
            newNotif.importance = reply.importance;

            // Format subject khusus untuk reply
            char threadSubject[150];
            sprintf(threadSubject, "Re[%d]: %s", threadDepth + 1, parentNode->info.subject);
            stringCopy(newNotif.subject, threadSubject);

            enqueueNotifikasi(recipientNotif, newNotif);
        }

        // Notify thread participants
        notifyThreadParticipants(*t, reply, importanceMatrix, nm);
    }
}

void notifyThreadParticipants(Tree t, Email newEmail, Matrix *importanceMatrix,
                              NotificationManager *nm)
{

    // Kumpulkan semua partisipan dalam thread
    int participants[100]; // Asumsi maksimal 100 partisipan
    int participantCount = 0;
    collectThreadParticipants(t, participants, &participantCount);

    // Buat notifikasi untuk setiap partisipan (kecuali pengirim)
    for (int i = 0; i < participantCount; i++)
    {
        int participantId = participants[i];

        // Skip pengirim email saat ini
        if (participantId == newEmail.senderId)
        {
            continue;
        }

        // Hanya notify jika importance level cukup
        int importance = getImportanceValue(*importanceMatrix, newEmail.senderId, participantId);
        if (importance >= MIN_INTERACTION_THRESHOLD)
        {
            Notifikasi *participantNotif = getUserNotifications(nm, participantId);
            if (participantNotif != NULL)
            {
                Notification newNotif;
                newNotif.time = GetSecond(newEmail.timestamp);
                newNotif.importance = importance;

                // Format subject untuk thread update
                char threadNotifSubject[150];
                sprintf(threadNotifSubject, "New reply in thread: %s", newEmail.subject);
                stringCopy(newNotif.subject, threadNotifSubject);

                enqueueNotifikasi(participantNotif, newNotif);
            }
        }
    }
}

void addUniqueParticipant(int userId, int participants[], int *count)
{
    if (userId == EMAIL_MARK)
        return;

    for (int i = 0; i < *count; i++)
    {
        if (participants[i] == userId)
            return;
    }
    participants[(*count)++] = userId;
}

void collectThreadParticipants(Tree t, int participants[], int *count)
{
    if (t == NULL)
        return;

    // Add sender and recipient of current node
    addUniqueParticipant(t->info.senderId, participants, count);
    addUniqueParticipant(t->info.recipientId, participants, count);

    // Add CC recipient if exists
    if (t->info.ccRecipientId != EMAIL_MARK)
    {
        addUniqueParticipant(t->info.ccRecipientId, participants, count);
    }

    // Recursively process children
    Address child = t->firstChild;
    while (child != NULL)
    {
        collectThreadParticipants(child, participants, count);
        child = child->nextSibling;
    }
}

int getThreadDepthForNotification(Tree t, int emailId)
{
    Address node = findEmailNode(t, emailId);
    if (node == NULL)
        return 0;

    int depth = 1;
    Address current = node;

    // Traverse up the tree until root
    while (current->info.replyToId != EMAIL_MARK)
    {
        Address parent = findEmailNode(t, current->info.replyToId);
        if (parent == NULL)
            break;
        depth++;
        current = parent;
    }

    return depth;
}

void updateThreadImportance(Tree t, Matrix *importanceMatrix)
{
    if (t == NULL)
        return;

    // Update importance untuk node saat ini
    t->info.importance = getEmailImportance(*importanceMatrix, t->info);

    // Rekursif untuk semua anak
    Address child = t->firstChild;
    while (child != NULL)
    {
        updateThreadImportance(child, importanceMatrix);
        child = child->nextSibling;
    }
}

boolean isUserInThread(Tree t, int userId)
{
    if (t == NULL)
        return false;

    // Cek node saat ini
    if (t->info.senderId == userId ||
        t->info.recipientId == userId ||
        t->info.ccRecipientId == userId)
    {
        return true;
    }

    // Cek anak-anak
    Address child = t->firstChild;
    while (child != NULL)
    {
        if (isUserInThread(child, userId))
        {
            return true;
        }
        child = child->nextSibling;
    }

    return false;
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