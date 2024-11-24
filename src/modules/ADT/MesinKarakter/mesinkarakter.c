/* File: mesinkarakter.c */
/* Implementasi Mesin Karakter */

#include "mesinkarakter.h"
#include <stdio.h>

char currentChar;
boolean EOP;

FILE *pita;
boolean isFile;
static int nilaiKembali;

void START(FILE *input, boolean file)
{
    pita = input;
    isFile = file;
    ADV();
}

void ADV()
{
    if (!isFile){
        nilaiKembali = fscanf(pita, "%c", &currentChar);
        EOP = (currentChar == MARK);
    }
    else{
        currentChar = fgetc(pita);
        EOP = currentChar == EOF;
        if (EOP){
            fclose(pita);
        }
    }
}