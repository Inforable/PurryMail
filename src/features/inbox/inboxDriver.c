#include <stdio.h>
#include <stdlib.h>
#include "inbox.h"

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

Word ReadWord() {
    Word word;
    word.Length = 0;
    char c;
    while ((c = getchar()) != '\n' && c != EOF) {
        if (word.Length < NMax) {
            word.TabWord[word.Length++] = c;
        }
    }
    word.TabWord[word.Length] = '\0';
    return word;
}

boolean wordStringCompare(Word w, char string[]) {
    if (w.Length != stringLength(string)) {
        return false;
    } else {
        int i;
        for (i = 0; i < w.Length; i++) {
            if (w.TabWord[i] != string[i]) {
                return false;
            }
        }
    }
    return true;
}

int stringLength(char inputString[]) {
    int lengthString = 0;
    while (inputString[lengthString] != '\0') {
        lengthString += 1;
    }
    return lengthString;
}

void readCommand(Word *command) {
    *command = ReadWord();
}

int main() {
    Inbox inbox;
    CreateInbox(&inbox, 5); // Inisialisasi inbox dengan ukuran halaman 5

    // Membuat beberapa email untuk pengujian
    Email email1 = {1, 101, 201, EMAIL_MARK, {17, 10, 2024, 19, 0}, "Subyek1", "Isi email 1", EMAIL_MARK, false, false, false, 0};
    Email email2 = {2, 102, 202, EMAIL_MARK, {17, 10, 2024, 18, 59}, "Subyek2", "Isi email 2", EMAIL_MARK, false, false, false, 0};
    Email email3 = {3, 103, 203, EMAIL_MARK, {17, 10, 2024, 18, 58}, "Subyek3", "Isi email 3", EMAIL_MARK, false, false, false, 0};
    Email email4 = {4, 104, 204, EMAIL_MARK, {17, 10, 2024, 18, 57}, "Subyek4", "Isi email 4", EMAIL_MARK, false, false, false, 0};
    Email email5 = {5, 105, 205, EMAIL_MARK, {17, 10, 2024, 18, 56}, "Subyek5", "Isi email 5", EMAIL_MARK, false, false, false, 0};
    Email email6 = {6, 106, 206, EMAIL_MARK, {17, 10, 2024, 18, 55}, "Subyek6", "Isi email 6", EMAIL_MARK, false, false, false, 0};

    // Menambahkan email ke dalam inbox
    AddEmail(&inbox, email1);
    AddEmail(&inbox, email2);
    AddEmail(&inbox, email3);
    AddEmail(&inbox, email4);
    AddEmail(&inbox, email5);
    AddEmail(&inbox, email6);

    Word command;
    int emailID;

    while (1) {
        printf("Masukkan perintah (DAFTAR_INBOX, LANJUT, SEBELUM, BACA_PESAN <ID_EMAIL>, KELUAR): ");
        readCommand(&command);

        if (wordStringCompare(command, "DAFTAR_INBOX")) {
            clearScreen();
            DisplayInbox(&inbox);
        } else if (wordStringCompare(command, "LANJUT")) {
            clearScreen();
            NextPage(&inbox);
        } else if (wordStringCompare(command, "SEBELUM")) {
            clearScreen();
            PreviousPage(&inbox);
        } else if (wordStringCompare(command, "BACA_PESAN")) {
            printf("Masukkan ID Email: ");
            scanf("%d", &emailID);
            clearScreen();
            ReadEmail(&inbox, emailID);
            // Clear input buffer to avoid issues with subsequent inputs
            while ((getchar()) != '\n' && getchar() != EOF);
        } else if (wordStringCompare(command, "KELUAR")) {
            break;
        } else {
            printf("Perintah tidak dikenal.\n");
        }
    }

    // Membersihkan memori yang dialokasikan
    free(INBOX_EMAILS(inbox));

    return 0;
}