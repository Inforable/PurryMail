#include "init.h"
#include <stdio.h>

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