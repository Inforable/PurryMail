#include "matrix.h"
#include <stdio.h>

/* *** Konstruktor membentuk Matrix *** */
void createMatrix(int nRows, int nCols, Matrix *m)
{
    ROW_EFF(*m) = nRows;
    COL_EFF(*m) = nCols;
    for (int i = 0; i < ROW_EFF(*m); i++)
    {
        for (int j = 0; j < COL_EFF(*m); j++)
        {
            ELMT(*m, i, j) = 0;
        }
    }
}

/* *** Selektor Matrix *** */
boolean isMatrixIdxValid(int i, int j)
{
    return (i >= 0 && i < ROW_CAP && j >= 0 && j < COL_CAP);
}

IdxType getLastIdxRow(Matrix m)
{
    return ROW_EFF(m) - 1;
}

IdxType getLastIdxCol(Matrix m)
{
    return COL_EFF(m) - 1;
}

boolean isIdxEff(Matrix m, IdxType i, IdxType j)
{
    return (i >= 0 && i < ROW_EFF(m) && j >= 0 && j < COL_EFF(m));
}

ElMatriks getElmtDiagonal(Matrix m, IdxType i)
{
    if (isIdxEff(m, i, i))
    {
        return ELMT(m, i, i);
    }
    return 0; // Return 0 if index is not effective
}

void incrementImportance(Matrix *m, int fromUser, int toUser)
{
    /* Membuat indeks matriks berdasarkan ID user (asumsi ID user dimulai dari 1) */
    int fromIdx = fromUser - 1;
    int toIdx = toUser - 1;

    /* Validasi indeks */
    if (!isMatrixIdxValid(fromIdx, toIdx))
    {
        return;
    }

    /* Increment nilai kepentingan */
    ELMT(*m, fromIdx, toIdx) += 1;
}

int getImportanceValue(Matrix m, int fromUser, int toUser)
{
    /* Membuat indeks matriks berdasarkan ID user (asumsi ID user dimulai dari 1) */
    int fromIdx = fromUser - 1;
    int toIdx = toUser - 1;

    /* Validasi indeks */
    if (!isMatrixIdxValid(fromIdx, toIdx))
    {
        return -1; // atau nilai error lainnya
    }

    return ELMT(m, fromIdx, toIdx);
}

boolean isSymmetric(Matrix m)
{
    if (!isSquare(m))
    {
        return false;
    }
    int i, j;
    for (i = 0; i < ROW_EFF(m); i++)
    {
        for (j = i + 1; j < COL_EFF(m); j++)
        {
            if (ELMT(m, i, j) != ELMT(m, j, i))
            {
                return false;
            }
        }
    }
    return true;
}

boolean isSparse(Matrix m)
{
    int count = 0;
    int i, j;
    for (i = 0; i < ROW_EFF(m); i++)
    {
        for (j = 0; j < COL_EFF(m); j++)
        {
            if (ELMT(m, i, j) != 0)
            {
                count++;
            }
        }
    }
    return count <= (ROW_EFF(m) * COL_EFF(m) * 5 / 100);
}

boolean isSquare(Matrix m)
{
    return ROW_EFF(m) == COL_EFF(m);
}