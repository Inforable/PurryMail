#include <stdio.h>
#include "init.h"
#include <stdlib.h>

int main(){
    int pagination, important;
    readUmumConfig("../config/umum.config", &pagination, &important);
    printf("Pagination: %d\n", pagination);
    printf("Important: %d\n", important);
}