#ifndef MATRIX_H
#define MATRIX_H

#include "../../boolean.h"

/* Ukuran maksimum baris dan kolom */
#define ROW_CAP 100
#define COL_CAP 100

typedef int IdxType; /* Index baris, kolom */
typedef int ElMatriks;
typedef struct
{
   ElMatriks mem[ROW_CAP][COL_CAP];
   int rowEff; /* banyaknya/ukuran baris yg terdefinisi */
   int colEff; /* banyaknya/ukuran kolom yg terdefinisi */
} Matrix;
/* rowEff >= 1 dan colEff >= 1 */
/* Indeks matriks yang digunakan: [0..ROW_CAP-1][0..COL_CAP-1] */
/* Memori matriks yang dipakai selalu di "ujung kiri atas" */

/* *** Selektor *** */
#define ROW_EFF(M) (M).rowEff
#define COL_EFF(M) (M).colEff
#define ELMT(M, i, j) (M).mem[(i)][(j)]

/* *** Konstruktor membentuk Matrix *** */
void createMatrix(int nRows, int nCols, Matrix *m);
/* Membentuk sebuah Matrix "kosong" yang siap diisi berukuran nRow x nCol di "ujung kiri" memori */
/* I.S. nRow dan nCol adalah valid untuk memori matriks yang dibuat */
/* F.S. Matriks m sesuai dengan definisi di atas terbentuk */

/* *** Selektor "Dunia Matrix" *** */
boolean isMatrixIdxValid(int i, int j);
/* Mengirimkan true jika i, j adalah index yang valid untuk matriks apa pun */

IdxType getLastIdxRow(Matrix m);
/* Mengirimkan Index baris terbesar m */

IdxType getLastIdxCol(Matrix m);
/* Mengirimkan Index kolom terbesar m */

boolean isIdxEff(Matrix m, IdxType i, IdxType j);
/* Mengirimkan true jika i, j adalah Index efektif bagi m */

ElMatriks getElmtDiagonal(Matrix m, IdxType i);
/* Mengirimkan elemen m(i,i) */

void incrementImportance(Matrix *m, int fromUser, int toUser);
/* Menambah nilai kepentingan dari fromUser ke toUser sebesar 1 */

int getImportanceValue(Matrix m, int fromUser, int toUser);
/* Mendapatkan nilai kepentingan dari fromUser ke toUser */

void displayImportanceMatrix(Matrix m);
/* Menampilkan matriks dengan format sesuai spesifikasi status kepentingan */

boolean isSparse(Matrix m);
/* Mengirimkan true jika m adalah matriks sparse: matriks “jarang” dengan definisi:
   hanya maksimal 5% dari memori matriks yang efektif bukan bernilai 0 */

boolean isSymmetric(Matrix m);
/* Mengirimkan true jika m adalah matriks simetri : isSquare(m)
   dan untuk setiap elemen m, m(i,j)=m(j,i) */

boolean isSquare(Matrix m);
#endif