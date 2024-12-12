// #include <stdio.h>
// #include "init.h"
// #include <stdlib.h>

// int main(){
//     int pagination, important, opt;
//     ListPengguna l;
//     ListDinEmail le;
//     int isAuthenticated = 0;

//     CreateListDinEmail(&le);
//     CreateListPengguna(&l);

//     printf("Selamat datang di PurryMail!\n");

//     // Load data terlebih dahulu
//     loadAll(&l, &le, &pagination, &important);

//     while (1) {
//         if (!isAuthenticated) {
//             printf("1. Register\n2. Login\n3. Quit\nOptions: ");
//             scanf("%d", &opt);
//             getchar(); // consume newline character

//             switch (opt) {
//                 case 1:
//                     if (handleRegister(&l)) {
//                         printf("Registrasi berhasil!\n");
//                     } else {
//                         printf("Registrasi gagal.\n");
//                     }
//                     break;
//                 case 2:
//                     if (handleLogin(&l)) {
//                         isAuthenticated = 1;
//                         printf("Login berhasil!\n");
//                     } else {
//                         printf("Login gagal.\n");
//                     }
//                     break;
//                 case 3:
//                     char save;
//                     printf("Apakah Anda ingin menyimpan perubahan? (y/n) ");
//                     scanf("%c", &save);
//                     if (save == 'y') {
//                         saveAll(l, le, pagination, important);
//                     }
//                     printf("Terima kasih telah menggunakan PurryMail!\n");
//                     return 0;
//                 default:
//                     printf("Pilihan tidak valid.\n");
//             }
//         } else {
//             printf("1. Logout\n2. Quit\n3. Daftar Inbox\nOptions: ");
//             scanf("%d", &opt);
//             getchar(); // consume newline character

//             switch (opt) {
//                 case 1:
//                     handleLogout();
//                     isAuthenticated = 0;
//                     printf("Logout berhasil!\n");
//                     break;
//                 case 2:
//                     char save;
//                     printf("Apakah Anda ingin menyimpan perubahan? (y/n) ");
//                     scanf("%c", &save);
//                     if (save == 'y') {
//                         saveAll(l, le, pagination, important);
//                     }
//                     printf("Terima kasih telah menggunakan PurryMail!\n");
//                     return 0;
//                 default:
//                     printf("Pilihan tidak valid.\n");
//             }
//         }
//     }
//     return 0;
// }

// #include <stdio.h>
// #include <stdlib.h>
// #include "modules/boolean.h"
// #include "modules/ADT/MesinKata/mesinkata.h"
// #include "modules/ADT/Datetime/datetime.h"
// #include "modules/ADT/types.h"
// #include "modules/ADT/Matrix/matrix.h"
// #include "modules/ADT/Stack/stack.h"
// #include "modules/ADT/Tree/tree.h"
// #include "modules/ADT/User/user.h"
// #include "modules/ADT/Email/email.h"
// #include "modules/ADT/Draft/draft.h"
// #include "modules/ADT/Pengguna/listpengguna.h"
// #include "features/init/init.h"
// #include "features/inbox/inbox.h"
// #include "features/notifikasi/notifikasi.h"
// #include "features/statusKepentingan/statusKepentingan.h"

// void displayMenu() {
//     printf("\nPurryMail Init Driver\n");
//     printf("1. Load Configuration\n");
//     printf("2. Test Tree Features\n");
//     printf("3. Test Matrix Features\n");
//     printf("4. Test Notification Features\n");
//     printf("5. Test Draft Features\n");
//     printf("6. Save Configuration\n");
//     printf("7. Exit\n");
//     printf("Choose option: ");
// }

// void testTreeFeatures(Tree emailThread, ListDinEmail le) {
//     printf("\n=== Testing Tree Features ===\n");
    
//     // Display all email threads
//     printf("Email Threads:\n");
//     for (int i = 0; i < le.neff; i++) {
//         Email e = le.buffer[i];
//         if (e.replyToId == EMAIL_MARK) { // Root emails
//             printf("\nThread starting with Email %d:\n", e.id);
//             ListDinEmail thread;
//             getEmailThread(emailThread, e.id, &thread);
            
//             for (int j = 0; j < thread.neff; j++) {
//                 printf("- Email %d (Depth: %d)\n", 
//                        thread.buffer[j].id,
//                        getThreadDepth(emailThread, thread.buffer[j].id));
//             }
//         }
//     }
    
//     // Test reply count
//     printf("\nReply counts:\n");
//     for (int i = 0; i < le.neff; i++) {
//         if (le.buffer[i].replyToId == EMAIL_MARK) {
//             printf("Email %d has %d replies\n", 
//                    le.buffer[i].id, 
//                    countReplies(emailThread, le.buffer[i].id));
//         }
//     }
// }

// void testMatrixFeatures(Matrix importanceMatrix) {
//     printf("\n=== Testing Matrix Features ===\n");
    
//     // Display current importance matrix
//     printf("Current Importance Matrix:\n");
//     displayImportanceMatrix(importanceMatrix);
    
//     // Test getting importance values
//     printf("\nTesting importance values:\n");
//     printf("Importance from User 1 to User 2: %d\n", 
//            getImportanceValue(importanceMatrix, 1, 2));
//     printf("Importance from User 2 to User 1: %d\n", 
//            getImportanceValue(importanceMatrix, 2, 1));
    
//     // Test matrix operations
//     printf("\nTesting matrix operations:\n");
//     printf("Is matrix symmetric: %s\n", 
//            isSymmetric(importanceMatrix) ? "Yes" : "No");
//     printf("Is matrix sparse: %s\n", 
//            isSparse(importanceMatrix) ? "Yes" : "No");
// }

// void testNotificationFeatures(NotificationManager nm, ListPengguna l) {
//     printf("\n=== Testing Notification Features ===\n");
    
//     // Test notifications for each user
//     for (int i = 0; i < ListPenggunaLength(l); i++) {
//         int userId = l.contents[i].id;
//         Notifikasi* userNotif = getUserNotifications(&nm, userId);
        
//         if (userNotif != NULL) {
//             printf("\nNotifications for User %d (%s):\n", 
//                    userId, l.contents[i].email);
            
//             if (isNotifikasiEmpty(*userNotif)) {
//                 printf("No notifications\n");
//             } else {
//                 // Create temporary notification to display without removing from queue
//                 Notifikasi tempNotif = *userNotif;
//                 while (!isNotifikasiEmpty(tempNotif)) {
//                     Notification notif;
//                     dequeueNotifikasi(&tempNotif, &notif);
//                     printf("- [%d] %s (Importance: %d)\n", 
//                            notif.time, notif.subject, notif.importance);
//                 }
//             }
//         }
//     }
// }

// void testDraftFeatures(Draft *draft, ListPengguna l) {
//     printf("\n=== Testing Draft Features ===\n");
    
//     // Test creating new draft
//     printf("Creating new draft...\n");
//     Word recipientEmail, ccEmail, subject, body;
    
//     // Simulate user input
//     printf("Testing draft creation with sample data...\n");
//     stringCopy(recipientEmail.TabWord, l.contents[1].email);
//     recipientEmail.Length = stringLength(l.contents[1].email);
    
//     ccEmail.Length = 0; // No CC
    
//     stringCopy(subject.TabWord, "Test Draft Subject");
//     subject.Length = stringLength("Test Draft Subject");
    
//     stringCopy(body.TabWord, "This is a test draft body.");
//     body.Length = stringLength("This is a test draft body.");
    
//     boolean result = createNewDraft(draft, l, 1, recipientEmail, ccEmail, subject, body);
    
//     if (result) {
//         printf("Draft created successfully\n");
//         displayDraft(*draft);
        
//         // Test undo/redo
//         printf("\nTesting undo/redo...\n");
        
//         // Modify draft
//         stringCopy(body.TabWord, "Modified draft body");
//         body.Length = stringLength("Modified draft body");
//         updateDraft(draft, l, recipientEmail, ccEmail, subject, body);
        
//         printf("After modification:\n");
//         displayDraft(*draft);
        
//         // Test undo
//         undoDraft(draft);
//         printf("\nAfter undo:\n");
//         displayDraft(*draft);
        
//         // Test redo
//         redoDraft(draft);
//         printf("\nAfter redo:\n");
//         displayDraft(*draft);
//     } else {
//         printf("Failed to create draft\n");
//     }
// }

// void handleInput(boolean carryOver) {
//     if (!carryOver) {
//         // Discard remaining input until newline or EOF
//         while (currentChar != '\n' && currentChar != EOF) {
//             ADV();
//         }
//         if (currentChar == '\n') {
//             ADV(); // Skip the newline
//         }
//     }
// }

// int readChoice() {
//     // Use mesinkata to read input
//     // Word input;
//     int choice = 0;
    
//     START(stdin, false);
//     if (currentChar == '\n') {
//         ADV();
//     }
    
//     while (currentChar != MARK && currentChar != '\n' && currentChar != EOF) {
//         if (currentChar >= '0' && currentChar <= '9') {
//             choice = choice * 10 + (currentChar - '0');
//         }
//         ADV();
//     }
    
//     // Handle input after MARK based on preference
//     handleInput(false); // Set to true for carry over
    
//     return choice;
// }

// int main() {
//     ListPengguna l;
//     ListDinEmail le;
//     Tree emailThread;
//     Matrix importanceMatrix;
//     NotificationManager nm;
//     Draft draft;
//     int pagination = 5;
//     int important = 10;
//     boolean isLoaded = false;
    
//     int choice;
//     do {
//         displayMenu();
//         scanf("%d", &choice);
//         choice = readChoice();
        
//         switch (choice) {
//             case 1: {
//                 loadAll(&l, &le, &emailThread, &importanceMatrix, &nm, &pagination, &important);
//                 isLoaded = true;
//                 printf("Load Telah berhasil");
//                 break;
//             }
//             case 2: {
//                 if (!isLoaded) {
//                     printf("Please load configuration first!\n");
//                     break;
//                 }
//                 testTreeFeatures(emailThread, le);
//                 break;
//             }
//             case 3: {
//                 if (!isLoaded) {
//                     printf("Please load configuration first!\n");
//                     break;
//                 }
//                 testMatrixFeatures(importanceMatrix);
//                 break;
//             }
//             case 4: {
//                 if (!isLoaded) {
//                     printf("Please load configuration first!\n");
//                     break;
//                 }
//                 testNotificationFeatures(nm, l);
//                 break;
//             }
//             case 5: {
//                 if (!isLoaded) {
//                     printf("Please load configuration first!\n");
//                     break;
//                 }
//                 testDraftFeatures(&draft, l);
//                 break;
//             }
//             case 6: {
//                 if (!isLoaded) {
//                     printf("Please load configuration first!\n");
//                     break;
//                 }
//                 saveAll(l, le, emailThread, importanceMatrix, nm, pagination, important);
//                 break;
//             }
//             case 7: {
//                 printf("Exiting program...\n");
//                 break;
//             }
//             default:
//                 printf("Invalid option!\n");
//         }
//     } while (choice != 7);
    
//     return 0;
// }