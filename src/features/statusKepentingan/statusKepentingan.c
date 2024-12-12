#include <stdio.h>
#include "statusKepentingan.h"

void loadImportanceMatrix(Matrix *m, ListDinEmail le) {
    for(int i = 0; i < le.neff; i++) {
        Email e = le.buffer[i];
        incrementImportance(m, e.senderId, e.recipientId);
        // if(e.ccRecipientId != -1) {
        //     incrementImportance(m, e.senderId, e.ccRecipientId);
        // }
    }
}

void displayImportanceMatrix(Matrix m) {
    int borderLength = 6 + (COL_EFF(m) * 5);

    printf("[");
    for(int i = 0; i < borderLength; i++) {
        printf("-");
    }
    printf("]\n");

    printf("| ID |");
    for(int j = 0; j < COL_EFF(m); j++) {
        printf(" %02d |", j + 1);
    }
    printf("\n");

    printf("[");
    for(int i = 0; i < borderLength; i++) {
        printf("-");
    }
    printf("]\n");

    for(int i = 0; i < ROW_EFF(m); i++) {
        printf("| %02d |", i + 1);
        for(int j = 0; j < COL_EFF(m); j++) {
            printf(" %02d |", ELMT(m, i, j));
        }
        printf("\n");
    }

    printf("[");
    for(int i = 0; i < borderLength; i++) {
        printf("-");
    }
    printf("]\n");
}