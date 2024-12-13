#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "init.h"
#include "../../modules/ADT/Tree/tree.h"
#include "../../modules/ADT/User/user.h"
#include "../../modules/ADT/Email/email.h"
#include "../../modules/ADT/Pengguna/listpengguna.h"

/* Helper Functions */
int wordToInt(Word w)
{
    int i, res = 0;
    int s = 1;
    if (w.TabWord[0] == '-')
    {
        s = -1;
        i = 1;
    }
    else
    {
        i = 0;
    }
    for (; i < w.Length; i++)
    {
        res = res * 10 + (w.TabWord[i] - '0');
    }
    return res * s;
}

void cutWord(Word w, char *res)
{
    if (w.Length == 0)
    {
        res[0] = '\0';
        return;
    }
    int i;
    for (i = 0; i < w.Length; i++)
    {
        res[i] = w.TabWord[i];
    }
    res[w.Length] = '\0';
}

/* Config Reading Functions */
void readUmumConfig(char *filename, int *pagination, int *importanceThreshold)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("File %s not found\n", filename);
        return;
    }
    STARTWORD(file, true);
    *pagination = wordToInt(currentWord);
    ADVWORD(true);
    *importanceThreshold = wordToInt(currentWord);
    ADVWORD(true);
    // printf("Config umum berhasil dibaca\n");
}

void readPenggunaConfig(char *filename, ListPengguna *l)
{
    int cnt;
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("File %s not found\n", filename);
        return;
    }
    STARTWORD(file, true);
    cnt = wordToInt(currentWord);
    for (int i = 0; i < cnt; i++)
    {
        ADVWORD(true);
        l->contents[i].id = wordToInt(currentWord);
        ADVWORD(true);
        cutWord(currentWord, l->contents[i].email);
        ADVWORD(true);
        cutWord(currentWord, l->contents[i].password);
    }
    ADVWORD(true);
    // printf("Config pengguna berhasil dibaca\n");
}

void readEmailConfig(char *filename, ListDinEmail *le, Tree *emailThread)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("File %s not found\n", filename);
        return;
    }
    Email email;
    CreateEmail(&email);
    STARTWORD(file, true);
    int cnt = wordToInt(currentWord);

    for (int i = 0; i < cnt; i++)
    {
        // Read basic email info
        ADVWORD(true);
        email.id = wordToInt(currentWord);
        ADVWORD(true);
        email.senderId = wordToInt(currentWord);
        ADVWORD(true);
        email.recipientId = wordToInt(currentWord);
        ADVWORD(true);
        email.ccRecipientId = wordToInt(currentWord);

        // Read timestamp
        ADVWORD(true);
        char dateString[20];
        cutWord(currentWord, dateString);
        dateTimeParser(dateString, &email.timestamp);

        // Read subject and body
        ADVWORD(true);
        cutWord(currentWord, email.subject);
        ADVWORD(true);
        cutWord(currentWord, email.body);

        // Read reply info and status
        ADVWORD(true);
        email.replyToId = wordToInt(currentWord);
        ADVWORD(true);
        email.isRead = wordToInt(currentWord);
        ADVWORD(true);
        email.isStarred = wordToInt(currentWord);
        ADVWORD(true);
        email.importance = wordToInt(currentWord);

        // Add to list and thread tree
        insertEmail(le, email);
        // addReply(emailThread, email, email.replyToId);
    }
    ADVWORD(true);
    // printf("Config email berhasil dibaca\n");
}

/* Config Saving Functions */
void saveUmumConfig(char *filename, int pagination, int importanceThreshold)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("Error creating file %s\n", filename);
        return;
    }
    fprintf(file, "%d\n%d", pagination, importanceThreshold);
    fclose(file);
    // printf("Config umum berhasil disimpan\n");
}

void savePenggunaConfig(char *filename, ListPengguna l)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("Error creating file %s\n", filename);
        return;
    }

    int cnt = ListPenggunaLength(l);
    fprintf(file, "%d\n", cnt);

    for (int i = 0; i < cnt; i++)
    {
        fprintf(file, "%d\n%s\n", l.contents[i].id, l.contents[i].email);
        if (i == cnt - 1)
        {
            fprintf(file, "%s", l.contents[i].password);
        }
        else
        {
            fprintf(file, "%s\n", l.contents[i].password);
        }
    }

    fclose(file);
    // printf("Config pengguna berhasil disimpan\n");
}

void saveEmailConfig(char *filename, ListDinEmail le, Tree emailThread)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("Error creating file %s\n", filename);
        return;
    }

    fprintf(file, "%d\n", le.neff);

    for (int i = 0; i < le.neff; i++)
    {
        Email e = le.buffer[i];
        fprintf(file, "%d\n", e.id);
        fprintf(file, "%d\n", e.senderId);
        fprintf(file, "%d\n", e.recipientId);
        fprintf(file, "%d\n", e.ccRecipientId);
        fprintf(file, "%s\n", DATETIMEToString(e.timestamp));
        fprintf(file, "%s\n", e.subject);

        // Handle newlines in body using escape characters
        for (int j = 0; e.body[j] != '\0'; j++)
        {
            if (e.body[j] == '\n')
            {
                fprintf(file, "\\n");
            }
            else
            {
                fprintf(file, "%c", e.body[j]);
            }
        }
        fprintf(file, "\n");

        fprintf(file, "%d\n", e.replyToId);
        fprintf(file, "%d\n", e.isRead);
        fprintf(file, "%d\n", e.isStarred);

        if (i == le.neff - 1)
        {
            fprintf(file, "%d", e.importance);
        }
        else
        {
            fprintf(file, "%d\n", e.importance);
        }
    }

    fclose(file);
    // printf("Config email berhasil disimpan\n");
}

/* File System Functions */
boolean isExist(char *dirName)
{
    struct stat dir;
    return (stat(dirName, &dir) == 0 && S_ISDIR(dir.st_mode));
}

/* Main Save/Load Functions */
void saveAll(char *dirName, ListPengguna l, ListDinEmail le, Tree emailThread, Matrix importanceMatrix,
             NotificationManager nm, int pagination, int importanceThreshold)
{
    if (!isExist(dirName))
    {
        printf("Folder %s tidak dapat ditemukan. Akan dilakukan pembuatan %s terlebih dahulu.\n",
               dirName, dirName);
        mkdir(dirName, 0777);
        printf("Folder %s berhasil dibuat.\n", dirName);
    }

    printf("\nAnda akan melakukan penyimpanan di %s.\n", dirName);
    saveUmumConfig(concatCharPtr(dirName, "/umum.config"), pagination, importanceThreshold);
    savePenggunaConfig(concatCharPtr(dirName, "/pengguna.config"), l);
    saveEmailConfig(concatCharPtr(dirName, "/email.config"), le, emailThread);

    // free(dirName);
    // printf("\nPenyimpanan berhasil dilakukan!\n");
}

void loadAll(char *dirName, ListPengguna *l, ListDinEmail *le, Tree *emailThread, Matrix *importanceMatrix,
             NotificationManager *nm, int *pagination, int *importanceThreshold)
{
    // Initialize all data structures
    // CreateListPengguna(l);
    // CreateListDinEmail(le);
    // CreateTree(emailThread);
    // createMatrix(CAPACITY_STATIK, CAPACITY_STATIK, importanceMatrix);
    // CreateNotificationManager(nm);

    // Read configurations
    readUmumConfig(concatCharPtr(dirName, "/umum.config"), pagination, importanceThreshold);
    readPenggunaConfig(concatCharPtr(dirName, "/pengguna.config"), l);
    readEmailConfig(concatCharPtr(dirName, "/email.config"), le, emailThread);

    for (int i = 0; i < le->neff; i++)
    {
        Email e = le->buffer[i];
        if (!e.isRead)
        { // Jika email belum dibaca
            // Dapatkan queue notifikasi untuk penerima utama
            Notifikasi *recipientNotif = getUserNotifications(nm, e.recipientId);
            if (recipientNotif == NULL)
            {
                // Jika belum ada notifikasi untuk user ini, buat dulu
                addUserNotifications(nm, e.recipientId);
                recipientNotif = getUserNotifications(nm, e.recipientId);
            }

            // Buat notifikasi untuk email unread
            if (recipientNotif != NULL)
            {
                // Hitung importance berdasarkan matriks
                e.importance = getEmailImportance(*importanceMatrix, e);
                createEmailNotification(e, *importanceMatrix, recipientNotif);
            }

            // Jika ada CC dan juga belum dibaca
            if (e.ccRecipientId != EMAIL_MARK)
            {
                Notifikasi *ccNotif = getUserNotifications(nm, e.ccRecipientId);
                if (ccNotif == NULL)
                {
                    addUserNotifications(nm, e.ccRecipientId);
                    ccNotif = getUserNotifications(nm, e.ccRecipientId);
                }
                if (ccNotif != NULL)
                {
                    createEmailNotification(e, *importanceMatrix, ccNotif);
                }
            }
        }
    }

    // Initialize notifications for each user
    // for (int i = 0; i < ListPenggunaLength(*l); i++)
    // {
    //     addUserNotifications(nm, l->contents[i].id);
    // }

    // free(dirName);
    // printf("Pemuatan berhasil dilakukan!\n");
}