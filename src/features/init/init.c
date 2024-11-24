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
    printf("Config pengguna berhasil dibaca\n");
}

