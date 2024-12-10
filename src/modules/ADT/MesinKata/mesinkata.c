#include <stdio.h>
#include <stdlib.h>
#include "mesinkata.h"

boolean EndWord;
Word currentWord;
boolean isNewLine;

void IgnoreBlanks(boolean file)
{
    isNewLine = false;
    if (!file)
    {
        while (currentChar == BLANK || currentChar == NEWLINE)
        {
            if (currentChar == NEWLINE && !EOP)
            {
                isNewLine = true;
            }
            ADV();
        }
    }
    else
    {
        if (currentChar == BLANK || currentChar == NEWLINE)
        {
            if (!EOP)
            {
                isNewLine = true;
            }
            ADV();
        }
    }
}

void STARTWORD(FILE *input, boolean file)
{
    START(input, file);
    if (isNewLine || EOP)
    {
        EndWord = true;
    }
    else if (file)
    {
        EndWord = false;
        CopyLine();
    }
    else
    {
        EndWord = false;
        CopyWord();
    }
}

void ADVWORD(boolean file)
{
    IgnoreBlanks(file);
    if (EOP)
    {
        EndWord = true;
    }
    else if (file)
    {
        EndWord = false;
        CopyLine();
    }
    else
    {
        EndWord = false;
        CopyWord();
    }
}

void CopyWord()
{
    currentWord.Length = 0;
    while (currentChar != BLANK && currentChar != MARK && currentChar != EOF)
    {
        if (currentWord.Length < NMax)
        {
            currentWord.TabWord[currentWord.Length++] = currentChar;
            ADV();
        }
        else
        {
            break;
        }
    }
}

void CopyLine()
{
    int i = 0;
    currentWord.Length = 0;
    while (currentChar != NEWLINE && currentChar != EOF)
    {
        if (i < NMax)
        {
            if (currentChar != CARRIAGE)
            {
                currentWord.TabWord[i] = currentChar;
                i++;
            }
        }
        ADV();
    }
    currentWord.Length = i;
}

Word ReadWord()
{
    START(stdin, false);
    if (currentChar == '\n')
    { // to consume enter
        ADV();
    }
    currentWord.Length = 0;
    while (currentChar != MARK)
    {
        if (currentWord.Length < NMax)
        { // jika lebih akan terpotong
            currentWord.TabWord[currentWord.Length] = currentChar;
            currentWord.Length += 1;
            ADV();
        }
        else
            break;
    }
    currentWord.TabWord[currentWord.Length] = '\0';
    return currentWord;
}

int stringLength(char inputString[])
{
    int lengthString = 0;
    while (inputString[lengthString] != '\0')
    {
        lengthString += 1;
    }
    return lengthString;
}

boolean wordStringCompare(Word w, char string[])
{
    if (w.Length != stringLength(string))
    {
        return false;
    }
    else
    {
        int i;
        for (i = 0; i < w.Length; i++)
        {
            if (w.TabWord[i] != string[i])
            {
                return false;
            }
        }
    }
    return true;
}

boolean stringStringCompare(char string1[], char string2[])
{
    if (stringLength(string1) != stringLength(string2))
    {
        return false;
    }
    else
    {
        int i;
        for (i = 0; string1[i] != 0; i++)
        {
            if (string1[i] != string2[i])
            {
                return false;
            }
        }
    }
    return true;
}

char *concatCharPtr(char *dir1, char *dir2)
{
    if (dir1 == NULL || dir2 == NULL)
        return NULL;

    int len1 = 0, len2 = 0;

    while (dir1[len1] != '\0')
        len1++;
    while (dir2[len2] != '\0')
        len2++;

    char *string3 = (char *)malloc(sizeof(char) * (len1 + len2 + 1));
    if (string3 == NULL)
        return NULL;

    for (int i = 0; i < len1; i++)
    {
        string3[i] = dir1[i];
    }

    for (int j = 0; j < len2; j++)
    {
        string3[len1 + j] = dir2[j];
    }

    string3[len1 + len2] = '\0';

    return string3;
}

void wordToString(Word word, char *str)
{
    int i;
    for (i = 0; i < word.Length; i++)
    {
        str[i] = word.TabWord[i];
    }
    str[word.Length] = '\0'; // Menambahkan null terminator
}

void stringCopy(char *dest, char *src)
{
    int i = 0;
    while (src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0'; // Menambahkan null terminator
}

boolean stringNCompare(char *str1, char *str2, int n)
{
    int i;

    // Jika n <= 0, dianggap sama
    if (n <= 0)
        return true;

    for (i = 0; i < n; i++)
    {
        // Jika salah satu string habis sebelum n karakter
        if (str1[i] == '\0' || str2[i] == '\0')
        {
            return false;
        }

        // Jika karakter berbeda
        if (str1[i] != str2[i])
        {
            return false;
        }
    }

    return true;
}

int stringSpan(char *str, char *reject) {
    int len = 0;
    
    // If either string is NULL, return 0
    if (str == NULL || reject == NULL) {
        return 0;
    }

    // For each character in str
    for (len = 0; str[len] != '\0'; len++) {
        // Check if current character exists in reject set
        for (int j = 0; reject[j] != '\0'; j++) {
            if (str[len] == reject[j]) {
                // Found a character from reject set, return current length
                return len;
            }
        }
    }

    // No characters from reject set found, return total length
    return len;
}