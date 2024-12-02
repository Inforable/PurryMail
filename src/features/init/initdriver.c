#include <stdio.h>
#include "init.h"
#include <stdlib.h>

int main(){
    int pagination, important, opt;
    ListPengguna l;
    ListDinEmail le;
    CreateListDinEmail(&le);
    CreateListPengguna(&l);
    printf("1. Load\n2. Save\nOptions: "); ReadWord(); opt = wordToInt(currentWord);
    if(opt == 1){
        loadAll(&l, &le, &pagination, &important);
    }else if(opt == 2){
        saveAll(l, le, pagination, important);
    }
    printf("Pagination: %d\n", pagination);
    printf("Important: %d\n", important);
    printf("Jumlah Pengguna: %d\n", ListPenggunaLength(l));
    for (int i = 0; i < ListPenggunaLength(l); i++){
        printf("ID: %d\n", l.contents[i].id);
        printf("Email: %s\n", l.contents[i].email);
        printf("Password: %s\n", l.contents[i].password);
    }
    printf("Jumlah Email: %d\n", le.neff);
}