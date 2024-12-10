#ifndef __MESINKATA_H__
#define __MESINKATA_H__

#include "../../boolean.h"
#include "../MesinKarakter/mesinkarakter.h"

#define NMax 300
#define BLANK ' '
#define NEWLINE '\n'
#define CARRIAGE '\r'

typedef struct
{
   char TabWord[NMax]; /* container penyimpan kata, indeks yang dipakai [0..NMax-1] */
   int Length;
} Word;

/* State Mesin Word */
extern boolean EndWord;
extern Word currentWord;
extern boolean isNewLine;

void IgnoreBlanks(boolean file);
/* Mengabaikan satu atau beberapa BLANK
   I.S. : currentChar sembarang
   F.S. : currentChar ≠ BLANK atau currentChar = MARK */

void STARTWORD(FILE *input, boolean file);
/* I.S. : currentChar sembarang
   F.S. : EndWord = true, dan currentChar = MARK;
          atau EndWord = false, currentWord adalah kata yang sudah diakuisisi,
          currentChar karakter pertama sesudah karakter terakhir kata */

void ADVWORD(boolean file);
/* I.S. : currentChar adalah karakter pertama kata yang akan diakuisisi
   F.S. : currentWord adalah kata terakhir yang sudah diakuisisi,
          currentChar adalah karakter pertama dari kata berikutnya, mungkin MARK
          Jika currentChar = MARK, EndWord = true.
   Proses : Akuisisi kata menggunakan procedure SalinWord */

void CopyWord();
/* Mengakuisisi kata, menyimpan dalam currentWord
   I.S. : currentChar adalah karakter pertama dari kata
   F.S. : currentWord berisi kata yang sudah diakuisisi;
          currentChar = BLANK atau currentChar = MARK;
          currentChar adalah karakter sesudah karakter terakhir yang diakuisisi.
          Jika panjang kata melebihi NMax, maka sisa kata "dipotong" */

void CopyLine();
/* Mengakuisisi line, menyimpan dalam currentWord
   I.S. : currentChar adalah karakter pertama dari line
   F.S. : currentWord berisi line yang sudah diakuisisi;
          currentChar = NEWLINE atau currentChar = MARK;
          currentChar adalah karakter sesudah karakter terakhir yang diakuisisi.
          Jika panjang line melebihi NMax, maka sisa line "dipotong" */

Word ReadWord();
/* Mengembalikan Word yang diberikan pengguna melalui terminal */

int stringLength(char inputString[]);
/* Menghitung panjang string dari array karakter
I.S. : inputString terdefinisi dan diakhiri dengan null terminator
F.S. : mengembalikan panjang string, yaitu jumlah karakter sebelum null terminator */

boolean wordStringCompare(Word w, char string[]);
/* Membandingkan kesamaan antara tipe Word dengan string
I.S. : w terdefinisi, string terdefinisi dan diakhiri dengan null terminator
F.S. : mengembalikan true jika konten Word dan string identik (panjang sama dan
karakter-karakternya sama), mengembalikan false jika tidak */

boolean stringStringCompare(char string1[], char string2[]);
/* Membandingkan kesamaan antara dua buah string
I.S. : string1 dan string2 terdefinisi dan diakhiri dengan null terminator
F.S. : mengembalikan true jika kedua string identik (panjang sama dan
karakter-karakternya sama), mengembalikan false jika tidak */

char *concatCharPtr(char *dir1, char *dir2);
/* Menggabungkan dua buah string
I.S. : dir1 dan dir2 terdefinisi dan diakhiri dengan null terminator
F.S. : mengembalikan pointer ke string baru hasil penggabungan dir1 dan dir2.
String hasil berisi karakter-karakter dir1 diikuti karakter-karakter dir2
dan diakhiri dengan null terminator. Memory untuk string hasil sudah dialokasi. */

void wordToString(Word word, char *str);
/* Mengkopi Word menjadi string (array of char) dengan null terminator
   I.S. : word terdefinisi, str merupakan array karakter dengan ukuran yang cukup
   F.S. : string str berisi kopi karakter-karakter dari word dan diakhiri dengan null terminator
   Proses : Melakukan kopi karakter satu per satu */

void stringCopy(char *dest, char *src);
/* Menyalin string dari src ke dest
   I.S. : src terdefinisi, dest adalah array karakter dengan ukuran yang cukup
   F.S. : dest berisi kopi karakter-karakter dari src dan diakhiri dengan null terminator
   Proses : Melakukan kopi karakter satu per satu sampai bertemu null terminator */

boolean stringNCompare(char *str1, char *str2, int n);
/* Membandingkan n karakter pertama dari dua string
   I.S. str1 dan str2 terdefinisi, n >= 0
   F.S. Mengembalikan:
        - true jika n karakter pertama kedua string sama
        - false jika berbeda atau salah satu string lebih pendek dari n */

int stringSpan(char *str, char *reject);

#endif