#include "../../modules/ADT/MesinKata/mesinkata.h"
#include "../../modules/ADT/Pengguna/listpengguna.h"
#include <stdio.h>

int wordToInt(Word w);

void cutWord(Word w, char *res);

void readUmumConfig(char *filename, int *pagination, int *important);

void readPenggunaConfig(char *filename, ListPengguna *l);