#include <stdio.h>
#include <stdlib.h>
#include "tree.h"

/* *** Konstruktor *** */
void CreateTree(Tree *t) {
    *t = NULL;
}

Address newNode(Email val) {
    Address p = (Address)malloc(sizeof(Node));
    if (p != NULL) {
        p->info = val;
        p->firstChild = NULL;
        p->nextSibling = NULL;
    }
    return p;
}

/* *** Primitif-primitif *** */
boolean isTreeEmpty(Tree t) {
    return t == NULL;
}

Address findEmailNode(Tree t, int emailId) {
    if (isTreeEmpty(t)) {
        return NULL;
    }
    
    // Cek node saat ini
    if (t->info.id == emailId) {
        return t;
    }
    
    // Cari di anak-anaknya
    Address child = t->firstChild;
    while (child != NULL) {
        Address found = findEmailNode(child, emailId);
        if (found != NULL) {
            return found;
        }
        child = child->nextSibling;
    }
    
    return NULL;
}

void addReply(Tree *t, Email reply, int parentId) {
    if (isTreeEmpty(*t)) {
        if (reply.replyToId == EMAIL_MARK) {
            // Email original
            *t = newNode(reply);
        }
        return;
    }
    
    Address parent = findEmailNode(*t, parentId);
    if (parent != NULL) {
        Address newReply = newNode(reply);
        if (parent->firstChild == NULL) {
            parent->firstChild = newReply;
        } else {
            Address sibling = parent->firstChild;
            while (sibling->nextSibling != NULL) {
                sibling = sibling->nextSibling;
            }
            sibling->nextSibling = newReply;
        }
    }
}

void collectThread(Tree t, ListDinEmail *thread) {
    if (t == NULL) return;
    
    // Tambahkan email saat ini ke thread
    insertEmail(thread, t->info);
    
    // Proses anak-anaknya secara rekursif
    Address child = t->firstChild;
    while (child != NULL) {
        collectThread(child, thread);
        child = child->nextSibling;
    }
}

void getEmailThread(Tree t, int emailId, ListDinEmail *thread) {
    CreateListDinEmail(thread);
    
    // Temukan node email yang dimaksud
    Address emailNode = findEmailNode(t, emailId);
    if (emailNode != NULL) {
        // Kumpulkan semua email dalam thread
        collectThread(emailNode, thread);
    }
}

void displayEmailThread(Tree t, int emailId) {
    ListDinEmail thread;
    getEmailThread(t, emailId, &thread);
    
    // Tampilkan header
    printf("[----------------------------[ Baca Pesan ]---------------------------]\n");
    printf("| Inbox ID: EMAIL%03d                                                  |\n", emailId);
    
    // Tampilkan setiap email dalam thread
    for (int i = 0; i < thread.neff; i++) {
        Email e = thread.buffer[i];
        
        // Tampilkan subject untuk setiap email dalam thread
        if (i > 0) {
            printf("[%s]\n", e.subject);
            printf("[---------------------------------------------------------------------]\n");
        }
        
        // Tampilkan isi email
        printf("%s\n", e.body);
        printf("[---------------------------------------------------------------------]\n");
    }
}

int countReplies(Tree t, int emailId) {
    Address emailNode = findEmailNode(t, emailId);
    if (emailNode == NULL) return 0;
    
    int count = 0;
    Address child = emailNode->firstChild;
    while (child != NULL) {
        count++;
        count += countReplies(child, child->info.id);
        child = child->nextSibling;
    }
    
    return count;
}

int getThreadDepth(Tree t, int emailId) {
    Address emailNode = findEmailNode(t, emailId);
    if (emailNode == NULL) return 0;
    
    int maxDepth = 1;  // Current node counts as depth 1
    Address child = emailNode->firstChild;
    
    while (child != NULL) {
        int childDepth = getThreadDepth(child, child->info.id);
        if (childDepth + 1 > maxDepth) {
            maxDepth = childDepth + 1;
        }
        child = child->nextSibling;
    }
    
    return maxDepth;
}

void deallocTreeRec(Address node) {
    if (node == NULL) return;
    
    // Dealokasi anak-anak terlebih dahulu
    deallocTreeRec(node->firstChild);
    deallocTreeRec(node->nextSibling);
    
    // Dealokasi node saat ini
    free(node);
}

void deallocTree(Tree *t) {
    deallocTreeRec(*t);
    *t = NULL;
}