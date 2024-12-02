#ifndef DATETIME_H
#define DATETIME_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../../boolean.h"

typedef struct {
    int day;        // 1-31
    int month;      // 1-12
    int year;       // YYYY
    int hour;       // 0-23
    int minute;     // 0-59
    int second;    // 0-59
} DATETIME;

/* *** Konstruktor DATETIME *** */
void CreateDATETIME(DATETIME *D);
/* Membentuk sebuah DATETIME dari komponen-komponennya */

/* *** Operasi Primitif DATETIME *** */
int GetDay(DATETIME D);
/* Mengembalikan nilai day dari DATETIME */

int GetMonth(DATETIME D);
/* Mengembalikan nilai month dari DATETIME */

int GetYear(DATETIME D);
/* Mengembalikan nilai year dari DATETIME */

int GetHour(DATETIME D);
/* Mengembalikan nilai hour dari DATETIME */

int GetMinute(DATETIME D);
/* Mengembalikan nilai minute dari DATETIME */

int GetSecond(DATETIME D);

void SetDATETIME(DATETIME *D, int day, int month, int year, int hour, int minute, int second);
/* Mengubah nilai D dengan nilai sesuai parameter */

void BacaDATETIME(DATETIME *D);
/* Membaca nilai datetime dari user dengan format "YYYY-MM-DD HH:MM" */

void TulisDATETIME(DATETIME D);
/* Menulis nilai datetime dengan format "DD-MM-YYYY @ HH.MM" */

void GetCurrentDATETIME(DATETIME *D);
/* Mengisi nilai DATETIME dengan waktu sekarang */

int DATETIMEToSeconds(DATETIME D);
/* Mengkonversi DATETIME menjadi menit sejak 1 Januari 0000 00:00 */

char* DATETIMEToString(DATETIME D);

int CompareDATETIME(DATETIME D1, DATETIME D2);
/* Membandingkan dua DATETIME, mengembalikan: */
/* -1 jika D1 < D2 */
/* 0 jika D1 = D2 */
/* 1 jika D1 > D2 */

boolean isTahunKabisat(int year);
/* Mengembalikan True jika tahun kabisan dan sebaliknya*/

int getDaysInMonth(int month, int year);
/* Mendapatkan jumlah hari dalam suatu bulan*/

boolean isLeapYear(int year);


void dateTimeParser(char datestring[19], DATETIME *parsedDateTime);
#endif