/* File: types.h */
#ifndef TYPES_H
#define TYPES_H

#include "../boolean.h"
#include "Datetime/datetime.h"
#include "MesinKata/mesinkata.h"
#include "Matrix/matrix.h"

/* Konstanta */
#define IDX_UNDEF -1 // From PQ
#define CAPACITY 100 // from PQ
#define CAPACITY_STATIK 20
#define IDX_MIN_STATIK 0
#define IDX_UNDEF_STATIK -1
#define IDX_UNDEF_STACK -1
#define STACK_CAPACITY 100
#define MARK_STATIK -6969
#define MAX_EMAIL_LENGTH 256
#define MAX_PASSWORD_LENGTH 21
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_EMAILS 1000
#define EMAIL_MARK -1
#define DEFAULT_PAGE_SIZE 5
#define MIN_INTERACTION_THRESHOLD 5

/* Tipe data dasar */
typedef int IdxType;

/* ADT User dan Pengguna */
typedef struct User
{
    int id;
    char email[MAX_EMAIL_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} User;

typedef struct
{
    User contents[CAPACITY_STATIK];
} ListPengguna;

/* ADT Email dan Email List */
typedef struct Email
{
    int id;
    int senderId;
    int recipientId;
    int ccRecipientId;
    DATETIME timestamp;
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    int replyToId;
    boolean isRead;
    boolean isStarred;
    int importance;
} Email;

typedef struct
{
    Email buffer[MAX_EMAILS];
    int neff;
} ListDinEmail;

/* ADT Stack untuk Draft */
typedef Email StackElType;

/* ADT Priority Queue untuk Notifikasi */
typedef struct
{
    int time;
    int importance;
    int emailId;
    char subject[MAX_SUBJECT_LENGTH];
} Notification;

typedef Notification ElType;

typedef struct
{
    StackElType buffer[100]; // STACK_CAPACITY
    int idxTop;
} Stack;

/* ADT Draft */
typedef struct Draft
{
    Email content;
    Stack undoStack;
    Stack redoStack;
    boolean isActive;
} Draft;

/* ADT Tree untuk Thread Email */
typedef struct tNode *Address;
typedef struct tNode
{
    Email info;
    Address firstChild;
    Address nextSibling;
} Node;

typedef Address Tree;

typedef struct
{
    Notification buffer[100]; // CAPACITY for PrioQueue
    int idxHead;
    int idxTail;
} PrioQueue;

typedef PrioQueue Notifikasi;

/* ADT untuk Notifikasi Manager */
typedef struct
{
    int userId;
    Notifikasi notifications;
} UserNotifications;

typedef struct
{
    UserNotifications notifData[CAPACITY_STATIK];
    int neff;
} NotificationManager;

/* ADT Inbox */
typedef struct
{
    Email *emails;
    int neff;
    int pageSize;
    int currentPage;
} Inbox;

#endif