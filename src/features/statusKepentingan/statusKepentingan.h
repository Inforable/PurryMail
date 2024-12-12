#ifndef STATUSKEPENTINGAN_H
#define STATUSKEPENTINGAN_H

#include "../../modules/ADT/Matrix/matrix.h"
#include "../../modules/ADT/Email/email.h"
#include "../../modules/boolean.h"

/* ********** KELOMPOK OPERASI STATUS KEPENTINGAN********** */
void loadImportanceMatrix(Matrix *m, ListDinEmail le);

int getImportanceValue(Matrix m, int fromUser, int toUser);
/* Mendapatkan nilai kepentingan antara dua pengguna dari matriks kepentingan
   I.S. : m terdefinisi, fromUser dan toUser adalah ID pengguna yang valid (1..jumlah_pengguna)
   F.S. : Mengembalikan nilai kepentingan dari fromUser ke toUser dalam matriks m.
          Mengembalikan -1 jika indeks tidak valid */

void displayImportanceMatrix(Matrix m);
/* Menampilkan matriks kepentingan dalam format yang sesuai
   I.S. : m terdefinisi sebagai matriks kepentingan yang valid
   F.S. : Matriks kepentingan ditampilkan ke layar dengan format:
          - Header berisi ID pengguna
          - Setiap baris diawali dengan ID pengguna
          - Setiap nilai kepentingan ditampilkan dalam format 2 digit
          - Menggunakan pembatas '|' dan '-' untuk memisahkan bagian-bagian tabel */

#endif // STATUSKEPENTINGAN_H