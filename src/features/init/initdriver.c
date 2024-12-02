#include <stdio.h>
#include "init.h"
#include <stdlib.h>

int main(){
    int pagination, important;
    ListPengguna l;
    ListDinEmail le;
    CreateListDinEmail(&le);
    CreateListPengguna(&l);
    readUmumConfig("../../../config/umum.config", &pagination, &important);
    readPenggunaConfig("../../../config/pengguna.config", &l);
    readEmailConfig("../../../config/email.config", &le);
    printf("Pagination: %d\n", pagination);
    printf("Important: %d\n", important);
    printf("Jumlah Pengguna: %d\n", ListPenggunaLength(l));
    for (int i = 0; i < ListPenggunaLength(l); i++){
        printf("ID: %d\n", l.contents[i].id);
        printf("Email: %s\n", l.contents[i].email);
        printf("Password: %s\n", l.contents[i].password);
    }
    printf("Jumlah Email: %d\n", le.neff);
    printf("ID: %d\n", le.buffer[0].id);
}