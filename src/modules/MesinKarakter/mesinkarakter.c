/* File: mesinkarakter.c */
/* Implementasi Mesin Karakter */

#include "mesinkarakter.h"
#include <stdio.h>

char currentChar;
boolean EOP;

static FILE *pita;
static int nilaiKembali;

void START()
{
    pita = stdin;
    ADV();
}

void ADV()
{
    nilaiKembali = fscanf(pita, "%c", &currentChar);
    EOP = (currentChar == MARK);
    if (EOP)
    {
        fclose(pita);
    }
}