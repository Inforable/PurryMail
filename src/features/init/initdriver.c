#include <stdio.h>
#include "init.h"
#include <stdlib.h>

int main(){
    int pagination, important, opt;
    ListPengguna l;
    ListDinEmail le;
    int isAuthenticated = 0;

    CreateListDinEmail(&le);
    CreateListPengguna(&l);

    printf("Selamat datang di PurryMail!\n");

    // Load data terlebih dahulu
    loadAll(&l, &le, &pagination, &important);

    while (1) {
        if (!isAuthenticated) {
            printf("1. Register\n2. Login\n3. Quit\nOptions: ");
            scanf("%d", &opt);
            getchar(); // consume newline character

            switch (opt) {
                case 1:
                    if (handleRegister(&l)) {
                        printf("Registrasi berhasil!\n");
                    } else {
                        printf("Registrasi gagal.\n");
                    }
                    break;
                case 2:
                    if (handleLogin(&l)) {
                        isAuthenticated = 1;
                        printf("Login berhasil!\n");
                    } else {
                        printf("Login gagal.\n");
                    }
                    break;
                case 3:
                    char save;
                    printf("Apakah Anda ingin menyimpan perubahan? (y/n) ");
                    scanf("%c", &save);
                    if (save == 'y') {
                        saveAll(l, le, pagination, important);
                    }
                    printf("Terima kasih telah menggunakan PurryMail!\n");
                    return 0;
                default:
                    printf("Pilihan tidak valid.\n");
            }
        } else {
            printf("1. Logout\n2. Quit\n3. Daftar Inbox\nOptions: ");
            scanf("%d", &opt);
            getchar(); // consume newline character

            switch (opt) {
                case 1:
                    handleLogout();
                    isAuthenticated = 0;
                    printf("Logout berhasil!\n");
                    break;
                case 2:
                    char save;
                    printf("Apakah Anda ingin menyimpan perubahan? (y/n) ");
                    scanf("%c", &save);
                    if (save == 'y') {
                        saveAll(l, le, pagination, important);
                    }
                    printf("Terima kasih telah menggunakan PurryMail!\n");
                    return 0;
                default:
                    printf("Pilihan tidak valid.\n");
            }
        }
    }
    return 0;
}