#include <stdio.h>
#include "matrix.h"

void createMatrix(int nRows, int nCols, Matrix *m) {
    ROW_EFF(*m) = nRows;
    COL_EFF(*m) = nCols;
}

boolean isMatrixIdxValid(int i, int j) {
    return (i >= 0 && i < ROW_CAP && j >= 0 && j < COL_CAP);
}

IdxType getLastIdxRow(Matrix m) {
    return ROW_EFF(m) - 1;
}

IdxType getLastIdxCol(Matrix m) {
    return COL_EFF(m) - 1;
}

boolean isIdxEff(Matrix m, IdxType i, IdxType j) {
    return (i >= 0 && i <= getLastIdxRow(m) && j >= 0 && j <= getLastIdxCol(m));
}

ElType getElmtDiagonal(Matrix m, IdxType i) {
    return ELMT(m, i, i);
}

void copyMatrix(Matrix mIn, Matrix *mOut) {
    createMatrix(ROW_EFF(mIn), COL_EFF(mIn), mOut);
    int i, j;
    for (i = 0; i < ROW_EFF(mIn); i++) {
        for (j = 0; j < COL_EFF(mIn); j++) {
            ELMT(*mOut, i, j) = ELMT(mIn, i, j);
        }
    }
}

void readMatrix(Matrix *m, int nRow, int nCol) {
    createMatrix(nRow, nCol, m);
    int i, j;
    for (i = 0; i < nRow; i++) {
        for (j = 0; j < nCol; j++) {
            scanf("%d", &ELMT(*m, i, j));
        }
    }
}

void displayMatrix(Matrix m) {
    int i, j;
    for (i = 0; i < ROW_EFF(m); i++) {
        for (j = 0; j < COL_EFF(m); j++) {
            printf("%d", ELMT(m, i, j));
            if (j < COL_EFF(m) - 1) printf(" ");
        }
        if (i < ROW_EFF(m) - 1) printf("\n");
    }
}

Matrix addMatrix(Matrix m1, Matrix m2) {
    Matrix m;
    createMatrix(ROW_EFF(m1), COL_EFF(m1), &m);
    int i, j;
    for (i = 0; i < ROW_EFF(m); i++) {
        for (j = 0; j < COL_EFF(m); j++) {
            ELMT(m, i, j) = ELMT(m1, i, j) + ELMT(m2, i, j);
        }
    }
    return m;
}

Matrix subtractMatrix(Matrix m1, Matrix m2) {
    Matrix m;
    createMatrix(ROW_EFF(m1), COL_EFF(m1), &m);
    int i, j;
    for (i = 0; i < ROW_EFF(m); i++) {
        for (j = 0; j < COL_EFF(m); j++) {
            ELMT(m, i, j) = ELMT(m1, i, j) - ELMT(m2, i, j);
        }
    }
    return m;
}

Matrix multiplyMatrix(Matrix m1, Matrix m2) {
    Matrix m;
    createMatrix(ROW_EFF(m1), COL_EFF(m2), &m);
    int i, j, k;
    for (i = 0; i < ROW_EFF(m1); i++) {
        for (j = 0; j < COL_EFF(m2); j++) {
            ELMT(m, i, j) = 0;
            for (k = 0; k < COL_EFF(m1); k++) {
                ELMT(m, i, j) += ELMT(m1, i, k) * ELMT(m2, k, j);
            }
        }
    }
    return m;
}

Matrix multiplyMatrixWithMod(Matrix m1, Matrix m2, int mod) {
    Matrix m;
    createMatrix(ROW_EFF(m1), COL_EFF(m2), &m);
    int i, j, k;
    for (i = 0; i < ROW_EFF(m1); i++) {
        for (j = 0; j < COL_EFF(m2); j++) {
            ELMT(m, i, j) = 0;
            for (k = 0; k < COL_EFF(m1); k++) {
                ELMT(m, i, j) = (ELMT(m, i, j) + (ELMT(m1, i, k) * ELMT(m2, k, j) % mod)) % mod;
            }
        }
    }
    return m;
}

Matrix multiplyByConst(Matrix m, ElType x) {
    Matrix mOut;
    createMatrix(ROW_EFF(m), COL_EFF(m), &mOut);
    int i, j;
    for (i = 0; i < ROW_EFF(m); i++) {
        for (j = 0; j < COL_EFF(m); j++) {
            ELMT(mOut, i, j) = ELMT(m, i, j) * x;
        }
    }
    return mOut;
}

void pMultiplyByConst(Matrix *m, ElType k) {
    int i, j;
    for (i = 0; i < ROW_EFF(*m); i++) {
        for (j = 0; j < COL_EFF(*m); j++) {
            ELMT(*m, i, j) *= k;
        }
    }
}

boolean isMatrixEqual(Matrix m1, Matrix m2) {
    if (ROW_EFF(m1) != ROW_EFF(m2) || COL_EFF(m1) != COL_EFF(m2)) {
        return false;
    }
    int i, j;
    for (i = 0; i < ROW_EFF(m1); i++) {
        for (j = 0; j < COL_EFF(m1); j++) {
            if (ELMT(m1, i, j) != ELMT(m2, i, j)) {
                return false;
            }
        }
    }
    return true;
}

boolean isMatrixNotEqual(Matrix m1, Matrix m2) {
    return !isMatrixEqual(m1, m2);
}

boolean isMatrixSizeEqual(Matrix m1, Matrix m2) {
    return ROW_EFF(m1) == ROW_EFF(m2) && COL_EFF(m1) == COL_EFF(m2);
}

int countElmt(Matrix m) {
    return ROW_EFF(m) * COL_EFF(m);
}

boolean isSquare(Matrix m) {
    return ROW_EFF(m) == COL_EFF(m);
}

boolean isSymmetric(Matrix m) {
    if (!isSquare(m)) {
        return false;
    }
    int i, j;
    for (i = 0; i < ROW_EFF(m); i++) {
        for (j = i + 1; j < COL_EFF(m); j++) {
            if (ELMT(m, i, j) != ELMT(m, j, i)) {
                return false;
            }
        }
    }
    return true;
}

boolean isIdentity(Matrix m) {
    if (!isSquare(m)) {
        return false;
    }
    int i, j;
    for (i = 0; i < ROW_EFF(m); i++) {
        for (j = 0; j < COL_EFF(m); j++) {
            if ((i == j && ELMT(m, i, j) != 1) || (i != j && ELMT(m, i, j) != 0)) {
                return false;
            }
        }
    }
    return true;
}

boolean isSparse(Matrix m) {
    int count = 0;
    int i, j;
    for (i = 0; i < ROW_EFF(m); i++) {
        for (j = 0; j < COL_EFF(m); j++) {
            if (ELMT(m, i, j) != 0) {
                count++;
            }
        }
    }
    return count <= (ROW_EFF(m) * COL_EFF(m) * 5 / 100);
}

Matrix negation(Matrix m) {
    return multiplyByConst(m, -1);
}

void pNegation(Matrix *m) {
    pMultiplyByConst(m, -1);
}

float determinant(Matrix m) {
    if (!isSquare(m)) {
        return 0;
    }
    int n = ROW_EFF(m);
    if (n == 1) {
        return ELMT(m, 0, 0);
    }
    if (n == 2) {
        return ELMT(m, 0, 0) * ELMT(m, 1, 1) - ELMT(m, 0, 1) * ELMT(m, 1, 0);
    }
    float det = 0;
    Matrix submatrix;
    int i, j, k;
    int sign = 1;
    for (i = 0; i < n; i++) {
        createMatrix(n-1, n-1, &submatrix);
        for (j = 1; j < n; j++) {
            int col = 0;
            for (k = 0; k < n; k++) {
                if (k != i) {
                    ELMT(submatrix, j-1, col) = ELMT(m, j, k);
                    col++;
                }
            }
        }
        det += sign * ELMT(m, 0, i) * determinant(submatrix);
        sign = -sign;
    }
    return det;
}

Matrix transpose(Matrix m) {
    Matrix mOut;
    createMatrix(COL_EFF(m), ROW_EFF(m), &mOut);
    int i, j;
    for (i = 0; i < ROW_EFF(m); i++) {
        for (j = 0; j < COL_EFF(m); j++) {
            ELMT(mOut, j, i) = ELMT(m, i, j);
        }
    }
    return mOut;
}

void pTranspose(Matrix *m) {
    Matrix temp = transpose(*m);
    *m = temp;
}


void incrementImportance(Matrix *m, int fromUser, int toUser) {
    /* Membuat indeks matriks berdasarkan ID user (asumsi ID user dimulai dari 1) */
    int fromIdx = fromUser - 1;
    int toIdx = toUser - 1;
    
    /* Validasi indeks */
    if (!isMatrixIdxValid(fromIdx, toIdx)) {
        return;
    }
    
    /* Increment nilai kepentingan */
    ELMT(*m, fromIdx, toIdx) += 1;
}

int getImportanceValue(Matrix m, int fromUser, int toUser) {
    /* Membuat indeks matriks berdasarkan ID user (asumsi ID user dimulai dari 1) */
    int fromIdx = fromUser - 1;
    int toIdx = toUser - 1;
    
    /* Validasi indeks */
    if (!isMatrixIdxValid(fromIdx, toIdx)) {
        return -1; // atau nilai error lainnya
    }
    
    return ELMT(m, fromIdx, toIdx);
}

void displayImportanceMatrix(Matrix m) {
    int i, j;
    int n = ROW_EFF(m);
    
    // Buat separator sesuai jumlah pengguna
    for (i = 0; i < n + 1; i++) {
        printf("-----");
    }
    printf("\n");
    
    // Header ID
    printf("| ID |");
    for (i = 0; i < n; i++) {
        printf(" %02d |", i + 1);
    }
    printf("\n");
    
    // Separator
    for (i = 0; i < n + 1; i++) {
        printf("-----");
    }
    printf("\n");
    
    // Isi matriks
    for (i = 0; i < n; i++) {
        printf("| %02d |", i + 1);
        for (j = 0; j < n; j++) {
            printf(" %02d |", ELMT(m, i, j));
        }
        printf("\n");
    }
    
    // Separator penutup
    for (i = 0; i < n + 1; i++) {
        printf("-----");
    }
    printf("\n");
}