#include <stdio.h>
#include <stdlib.h>
#include "mesinkata.h"

boolean EndWord;
Word currentWord;
boolean isNewLine;

void IgnoreBlanks(boolean file)
{
    isNewLine = false;
    if(!file){
        while (currentChar == BLANK || currentChar == NEWLINE)
        {
        if (currentChar == NEWLINE && !EOP)
        {
            isNewLine = true;
        }
        ADV();
        }
    }
    else{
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
    if(isNewLine || EOP){
        EndWord = true;
    }
    else if (file){
        EndWord = false;
        CopyLine();
    }
    else {
        EndWord = false;
        CopyWord();
    }
}

void ADVWORD(boolean file)
{
    IgnoreBlanks(file);
    if (EOP){
        EndWord = true;
    }
    else if (file){
        EndWord = false;
        CopyLine();
    }
    else{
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
        else{
            break;
        }
    }
}

void CopyLine(){
    int i = 0;
    currentWord.Length = 0;
    while (currentChar != NEWLINE && currentChar != EOF){
        if (i < NMax){
            if (currentChar != CARRIAGE){
                currentWord.TabWord[i] = currentChar;
                i++;
            }
        }
        ADV();
    }
    currentWord.Length = i;
}

Word ReadWord(){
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

boolean wordStringCompare(Word w, char string[]){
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

boolean stringStringCompare(char string1[], char string2[]){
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

char* concatCharPtr(char* dir1, char* dir2){

    int i,len = 0;
    while(dir1[i] != '\0'){
        i++;
        len++;
    } 
    i = 0; 
    while(dir2[i] != '\0'){
        i++; 
        len++;
    }
    
    char* string3 = (char*)malloc(sizeof(char)*(len+1)); 
    int j = 0; i = 0;

    while(dir1[i] != '\0'){
        string3[i] = dir1[i]; 
        i++;
    } while(dir2[j] != '\0'){
        string3[i] = dir2[j];
        i++;
        j++;
    } string3[len] = '\0';
    
    return string3;
}

void wordToString(Word word, char* str) {
    int i;
    for (i = 0; i < word.Length; i++) {
        str[i] = word.TabWord[i];
    }
    str[word.Length] = '\0'; // Menambahkan null terminator
}

void stringCopy(char* dest, char* src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';  // Menambahkan null terminator
}