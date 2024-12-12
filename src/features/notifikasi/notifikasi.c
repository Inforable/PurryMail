#include <stdio.h>
#include "notifikasi.h"
#include "../../modules/ADT/PriorityQueue/prioqueue.h"

#define MAX_NOTIFICATIONS 100

static Notification notificationStorage[MAX_NOTIFICATIONS];
static int notificationCount = 0;

void CreateNotifikasi(Notifikasi *notif) {
    CreatePQ(notif);
    notificationCount = 0;
}

boolean isNotifikasiEmpty(Notifikasi notif) {
    return isPQEmpty(notif);
}

boolean isNotifikasiFull(Notifikasi notif) {
    return isPQFull(notif) || notificationCount >= MAX_NOTIFICATIONS;
}

int lengthNotifikasi(Notifikasi notif) {
    return lengthPQ(notif);
}

int calculatePriority(Notification n) {
    return n.importance * 1000000 - n.time;
}

void copyString(char *dest, const char *src) {
    int i = 0;
    while(src[i] != '\0' && i < 99) { 
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void enqueueNotifikasi(Notifikasi *notif, Notification val) {
    if (isNotifikasiFull(*notif)) {
        printf("Notification queue is full.\n");
        return;
    }
        int priority = (val.importance >= MIN_INTERACTION_THRESHOLD ? 1000000 : 0) - val.time;
    
    enqueuePQ(notif, priority);
    
    if (notificationCount < MAX_NOTIFICATIONS) {
        notificationStorage[notificationCount] = val;
        notificationCount++;
    }
}

void dequeueNotifikasi(Notifikasi *notif, Notification *val) {
    if (isNotifikasiEmpty(*notif)) {
        printf("Notification queue is empty.\n");
        return;
    }
    int priority;
    dequeuePQ(notif, &priority);
    
    for(int i = 0; i < notificationCount; i++) {
        if (calculatePriority(notificationStorage[i]) == priority) {
            *val = notificationStorage[i];
            for(int j = i; j < notificationCount - 1; j++) {
                notificationStorage[j] = notificationStorage[j + 1];
            }
            notificationCount--;
            break;
        }
    }
}

void displayNotifikasi(Notifikasi notif) {
    printf("[");
    for(int i = IDX_HEAD(notif); i != IDX_UNDEF; i = (i + 1) % CAPACITY) {
        if (i >= notificationCount) {
            break;
        }
        Notification n = notificationStorage[i];
        printf("[%d,%d,%s]", n.time, n.importance, n.subject);
        if ((i + 1) % CAPACITY != IDX_TAIL(notif)) {
            printf(",");
        }
    }
    printf("]\n");
}