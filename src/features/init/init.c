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

