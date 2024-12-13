#include <stdio.h>
#include "notifikasi.h"
#include "../../modules/ADT/PriorityQueue/prioqueue.h"

#define MAX_NOTIFICATIONS 100

static Notification notificationStorage[MAX_NOTIFICATIONS];
static int notificationCount = 0;

void CreateNotifikasi(Notifikasi *notif)
{
    CreatePQ(notif);
    notificationCount = 0;
}

boolean isNotifikasiEmpty(Notifikasi notif)
{
    return isPQEmpty(notif);
}

boolean isNotifikasiFull(Notifikasi notif)
{
    return isPQFull(notif) || notificationCount >= MAX_NOTIFICATIONS;
}

int lengthNotifikasi(Notifikasi notif)
{
    return lengthPQ(notif);
}

int calculatePriority(Notification n)
{
    return n.importance * 1000000 - n.time;
}

void copyString(char *dest, const char *src)
{
    int i = 0;
    while (src[i] != '\0' && i < 99)
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void enqueueNotifikasi(Notifikasi *notif, Notification val)
{
    if (isPQFull(*notif))
    {
        return;
    }

    if (isPQEmpty(*notif))
    {
        IDX_HEAD(*notif) = 0;
        IDX_TAIL(*notif) = 0;
        notif->buffer[0] = val;
    }
    else
    {
        int newTail = (IDX_TAIL(*notif) + 1) % CAPACITY;
        IDX_TAIL(*notif) = newTail;
        notif->buffer[newTail] = val;

        // Sort berdasarkan prioritas
        int i = newTail;
        while (i != IDX_HEAD(*notif))
        {
            int prev = (i - 1 + CAPACITY) % CAPACITY;
            if (calculatePriority(notif->buffer[i]) > calculatePriority(notif->buffer[prev]))
            {
                Notification temp = notif->buffer[i];
                notif->buffer[i] = notif->buffer[prev];
                notif->buffer[prev] = temp;
                i = prev;
            }
            else
            {
                break;
            }
        }
    }
}

void dequeueNotifikasi(Notifikasi *notif, Notification *val)
{
    if (!isNotifikasiEmpty(*notif))
    {
        *val = notif->buffer[IDX_HEAD(*notif)];
        if (IDX_HEAD(*notif) == IDX_TAIL(*notif))
        {
            IDX_HEAD(*notif) = IDX_UNDEF;
            IDX_TAIL(*notif) = IDX_UNDEF;
        }
        else
        {
            IDX_HEAD(*notif) = (IDX_HEAD(*notif) + 1) % CAPACITY;
        }
    }
}

void displayNotifikasi(Notifikasi notif)
{
    printf("[");
    for (int i = IDX_HEAD(notif); i != IDX_UNDEF; i = (i + 1) % CAPACITY)
    {
        if (i >= notificationCount)
        {
            break;
        }
        Notification n = notificationStorage[i];
        printf("[%d,%d,%s]", n.time, n.importance, n.subject);
        if ((i + 1) % CAPACITY != IDX_TAIL(notif))
        {
            printf(",");
        }
    }
    printf("]\n");
}