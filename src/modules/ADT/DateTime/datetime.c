#include "datetime.h"
#include <stdio.h>
#include <time.h>

void CreateDATETIME(DATETIME *D)
{
    // Membuat tanggal default sebagai 01 januari 2024 00:00
    D->day = 1;
    D->month = 1;
    D->year = 2024;
    D->hour = 0;
    D->minute = 0;
    D->second = 0;
}

int GetDay(DATETIME D)
{
    return D.day;
}

int GetMonth(DATETIME D)
{
    return D.month;
}

int GetYear(DATETIME D)
{
    return D.year;
}

int GetHour(DATETIME D)
{
    return D.hour;
}

int GetMinute(DATETIME D)
{
    return D.minute;
}

int GetSecond(DATETIME D){
    return D.second;
}

void SetDATETIME(DATETIME *D, int day, int month, int year, int hour, int minute, int second)
{
    D->day = day;
    D->month = month;
    D->year = year;
    D->hour = hour;
    D->minute = minute;
    D->second = second;
}

void BacaDATETIME(DATETIME *D)
{
    int year, month, day, hour, minute, second;
    scanf("%d-%d-%d %d:%d:%d", &year, &month, &day, &hour, &minute, &second);
    SetDATETIME(D, day, month, year, hour, minute, second);
}

void TulisDATETIME(DATETIME D)
{
    printf("%02d-%02d-%04d @ %02d.%02d.%02d", GetDay(D), GetMonth(D), GetYear(D), GetHour(D), GetMinute(D), GetSecond(D));
}
char* DATETIMEToString(DATETIME D){
    char *res = (char*) malloc(20 * sizeof(char));
    sprintf(res, "%04d-%02d-%02d %02d.%02d.%02d", GetYear(D), GetMonth(D), GetDay(D), GetHour(D), GetMinute(D), GetSecond(D));
    return res;
}

void GetCurrentDATETIME(DATETIME *D)
{
    time_t t = time(NULL);
    struct tm *now = localtime(&t);

    SetDATETIME(D,
                now->tm_mday,        // day
                now->tm_mon + 1,     // month (0-based)
                now->tm_year + 1900, // year (counted from 1900)
                now->tm_hour,        // hour
                now->tm_min,         // minute
                now->tm_sec);        // second
}

int DATETIMEToSeconds(DATETIME D)
{
    const int BASE_YEAR = 1900;
    int totalSeconds = 0;

    // Konversi tahun ke menit
    for (int y = BASE_YEAR; y < GetYear(D); y++)
    {
        totalSeconds += (isLeapYear(y) ? 366 : 365) * 24 * 60 * 60;
    }

    // Konversi bulan ke menit
    for (int m = 1; m < GetMonth(D); m++)
    {
        totalSeconds += getDaysInMonth(m, GetYear(D)) * 24 * 60 *60;
    }

    // Konversi hari ke menit
    totalSeconds += (GetDay(D) - 1) * 24 * 60 *60;

    // Konversi jam ke menit
    totalSeconds += GetHour(D) * 60 * 60;

    // Tambahkan menit
    totalSeconds += GetMinute(D) *60;

    // Tambahkan detik
    totalSeconds += GetSecond(D);

    return totalSeconds;
}

int CompareDATETIME(DATETIME D1, DATETIME D2)
{
    int seconds1 = DATETIMEToSeconds(D1);
    int seconds2 = DATETIMEToSeconds(D2);

    if (seconds1 < seconds2)
        return -1;
    if (seconds1 > seconds2)
        return 1;
    return 0;
}

boolean isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int getDaysInMonth(int month, int year)
{
    if (month == 4 || month == 6 || month == 9 || month == 11)
    {
        return 30;
    }
    else if (month == 2)
    {
        return isLeapYear(year) ? 29 : 28;
    }
    else
    {
        return 31;
    }
}

void dateTimeParser(char datestring[19], DATETIME *parsedDateTime){
    int i = 0, res = 0;

    while(datestring[i] != '-'){
        res = res*10 + (datestring[i] - '0');
        i++;
    }
    parsedDateTime->year = res;

    res = 0;
    i++;
    while(datestring[i] != '-'){
        res = res*10 + (datestring[i] - '0');
        i++;
    }
    parsedDateTime->month = res;

    res = 0;
    i++;
    while(datestring[i] != ' '){
        res = res*10 + (datestring[i] - '0');
        i++;
    }
    parsedDateTime->day = res;

    res = 0;
    i++;
    while(datestring[i] != '.'){
        res = res*10 + (datestring[i] - '0');
        i++;
    }
    parsedDateTime->hour = res;

    res = 0;
    i++;
    while(datestring[i] != '.'){
        res = res*10 + (datestring[i] - '0');
        i++;
    }
    parsedDateTime->minute = res;

    res = 0;
    i++;
    while(datestring[i] != '\0'){
        res = res*10 + (datestring[i] - '0');
        i++;
    }
    parsedDateTime->second = res;
}