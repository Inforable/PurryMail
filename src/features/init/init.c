#include "init.h"
#include <stdio.h>
#include <stdlib.h>

int wordToInt(Word w){
    int i,res = 0;
    int s = 1;
    if (w.TabWord[0]=='-'){
        s = -1;
        i = 1;
    } else {
        i = 0;
    }
    for (; i<w.Length; i++){
        res = res*10 + (w.TabWord[i]-'0');
    }

    return res*s;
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

void readUmumConfig(char *filename, int *pagination, int *important){
    FILE *file = fopen(filename, "r");
    if (file == NULL){
        printf("File %s not found\n", filename);
        return;
    }
    STARTWORD(file, true);
    *pagination = wordToInt(currentWord);
    ADVWORD(true);
    *important = wordToInt(currentWord);
    ADVWORD(true);
    printf("Config umum berhasil dibaca\n");
}

void readPenggunaConfig(char *filename, ListPengguna *l){
    int cnt;
    FILE *file = fopen(filename, "r");
    if (file == NULL){
        printf("File %s not found\n", filename);
        return;
    }
    STARTWORD(file, true);
    cnt = wordToInt(currentWord);
    for (int i = 0; i < cnt; i++){
        ADVWORD(true);
        l->contents[i].id = wordToInt(currentWord);
        ADVWORD(true);
        cutWord(currentWord, l->contents[i].email);
        ADVWORD(true);
        cutWord(currentWord, l->contents[i].password);
    }
    ADVWORD(true);
    printf("Config pengguna berhasil dibaca\n");
}

void readEmailConfig(char *filename, ListDinEmail *le){
    int cnt;
    Email email;
    char datestring[19];
    DATETIME date;
    CreateDATETIME(&date);
    CreateEmail(&email);
    FILE *file = fopen(filename, "r");
    if (file == NULL){
        printf("File %s not found\n", filename);
        return;
    }
    STARTWORD(file, true);
    cnt = wordToInt(currentWord);
    for (int i = 0; i < cnt; i++){
        ADVWORD(true);
        EMAIL_ID(email) = wordToInt(currentWord);
        ADVWORD(true);
        SENDER_ID(email) = wordToInt(currentWord);
        ADVWORD(true);
        RECIPIENT_ID(email) = wordToInt(currentWord);
        ADVWORD(true);
        CC_RECIPIENT_ID(email) = wordToInt(currentWord);
        ADVWORD(true);
        wordToString(currentWord, datestring);
        dateTimeParser(datestring, &date);
        TIMESTAMP(email) = date;
        ADVWORD(true);
        cutWord(currentWord, SUBJECT(email));
        ADVWORD(true);
        cutWord(currentWord, BODY(email));
        ADVWORD(true);
        REPLY_TO_ID(email) = wordToInt(currentWord);
        ADVWORD(true);
        IS_READ(email) = wordToInt(currentWord);
        ADVWORD(true);
        IS_READCC(email) = wordToInt(currentWord);
        ADVWORD(true);
        IS_STARRED(email) = wordToInt(currentWord);
        ADVWORD(true);
        IMPORTANCE(email) = wordToInt(currentWord);
        insertEmail(le, email);
    }
    printf("Config email berhasil dibaca\n");
}

void saveUmumConfig(char *filename, int pagination, int important){
    FILE *file = fopen(filename, "w");
    if (file == NULL){
        printf("File %s not found\n", filename);
        return;
    }
    fprintf(file, "%d\n", pagination);
    fprintf(file, "%d", important);
    fclose(file);
    printf("Config umum berhasil disimpan\n");
}

void savePenggunaConfig(char *filename, ListPengguna l){
    FILE *file = fopen(filename, "w");
    if (file == NULL){
        printf("File %s not found\n", filename);
        return;
    }
    int cnt = ListPenggunaLength(l);
    fprintf(file, "%d\n", cnt);
    for (int i = 0; i < cnt; i++){
        fprintf(file, "%d\n", l.contents[i].id);
        fprintf(file, "%s\n", l.contents[i].email);
        if(i == cnt-1) fprintf(file, "%s", l.contents[i].password);
        else fprintf(file, "%s\n", l.contents[i].password);
    }
    fclose(file);
    printf("Config pengguna berhasil disimpan\n");
}

void saveEmailConfig(char *filename, ListDinEmail le){
    FILE *file = fopen(filename, "w");
    if (file == NULL){
        printf("File %s not found\n", filename);
        return;
    }
    int cnt = le.neff;
    fprintf(file, "%d\n", cnt);
    for (int i = 0; i < cnt; i++){
        fprintf(file, "%d\n", EMAIL_ID(le.buffer[i]));
        fprintf(file, "%d\n", SENDER_ID(le.buffer[i]));
        fprintf(file, "%d\n", RECIPIENT_ID(le.buffer[i]));
        fprintf(file, "%d\n", CC_RECIPIENT_ID(le.buffer[i]));
        fprintf(file, "%s\n", DATETIMEToString(TIMESTAMP(le.buffer[i])));
        fprintf(file, "%s\n", SUBJECT(le.buffer[i]));
        fprintf(file, "%s\n", BODY(le.buffer[i]));
        fprintf(file, "%d\n", REPLY_TO_ID(le.buffer[i]));
        fprintf(file, "%d\n", IS_READ(le.buffer[i]));
        fprintf(file, "%d\n", IS_READCC(le.buffer[i]));
        fprintf(file, "%d\n", IS_STARRED(le.buffer[i]));
        if(i == cnt-1) fprintf(file, "%d", IMPORTANCE(le.buffer[i]));
        else fprintf(file, "%d\n", IMPORTANCE(le.buffer[i]));
    }
    fclose(file);
    printf("Config email berhasil disimpan\n");
}

boolean isExist(char* dirName){
    struct stat dir;
    if (stat(dirName, &dir) == 0 && S_ISDIR(dir.st_mode)) return true;
    else return false;
}

void saveAll(ListPengguna l, ListDinEmail le, int pagination, int important){
    char* dirName = (char*) malloc(100 * sizeof(char));
    printf("Masukkan nama folder penyimpanan\n");
    Word dirWord = ReadWord();
    for(int i = 0; i <= dirWord.Length; i++){
        if(i==dirWord.Length) dirName[i] = '\0'; else dirName[i] = dirWord.TabWord[i];
    }
    if (!isExist(dirName)){
        printf("Folder %s tidak dapat ditemukan. Akan dilakukan pembuatan %s terlebih dahulu.\n", dirName, dirName);
        mkdir(dirName, 0777);
        printf("Folder %s berhasil dibuat.", dirName);
    }
    printf("\nAnda akan melakukan penyimpanan di %s.\n", dirName);
    saveUmumConfig(concatCharPtr(dirName, "/umum.config"), pagination, important);
    savePenggunaConfig(concatCharPtr(dirName, "/pengguna.config"), l);
    saveEmailConfig(concatCharPtr(dirName, "/email.config"), le);
    printf("\nPenyimpanan berhasil dilakukan!\n");
}

void loadAll(ListPengguna *l, ListDinEmail *le, int *pagination, int *important){
    char* dirName = (char*) malloc(100 * sizeof(char));
    if (dirName == NULL) {
        perror("Gagal mengalokasikan memori");
        return;
    }

    printf("Masukkan nama folder yang ingin dimuat\n");
    Word dirWord = ReadWord();
    for(int i = 0; i <= dirWord.Length; i++){
        if(i == dirWord.Length) {
            dirName[i] = '\0';
        } else {
            dirName[i] = dirWord.TabWord[i];
        }
    }

    if (!isExist(dirName)){
        printf("\nFolder %s tidak dapat ditemukan.\n", dirName);
        free(dirName);
        return;
    }

    // printf("\nAnda akan memuat data dari %s.\n", dirName); // Komentar atau hapus output ini
    readUmumConfig(concatCharPtr(dirName, "/umum.config"), pagination, important);
    readPenggunaConfig(concatCharPtr(dirName, "/pengguna.config"), l);
    readEmailConfig(concatCharPtr(dirName, "/email.config"), le);
    printf("Pemuatan berhasil dilakukan!\n"); // Komentar atau hapus output ini
    free(dirName);
}