#include <stdio.h>
#include "prioqueue.h"

void CreatePQ(PrioQueue *pq)
{
    IDX_HEAD(*pq) = IDX_UNDEF;
    IDX_TAIL(*pq) = IDX_UNDEF;
}

boolean isPQEmpty(PrioQueue pq)
{
    return ((IDX_HEAD(pq) == IDX_UNDEF) && (IDX_TAIL(pq) == IDX_UNDEF));
}

boolean isPQFull(PrioQueue pq)
{
    return ((IDX_HEAD(pq) == 0) && (IDX_TAIL(pq) == CAPACITY - 1));
}

int lengthPQ(PrioQueue pq)
{
    if (isPQEmpty(pq))
    {
        return 0;
    }
    else if (IDX_HEAD(pq) <= IDX_TAIL(pq))
    {
        return (IDX_TAIL(pq) - IDX_HEAD(pq) + 1);
    }
    else
    {
        return (IDX_TAIL(pq) - IDX_HEAD(pq) + CAPACITY + 1);
    }
}

void enqueuePQ(PrioQueue *pq, ElType val)
{
    if (isPQEmpty(*pq))
    {
        IDX_HEAD(*pq) = 0;
        IDX_TAIL(*pq) = 0;
        pq->buffer[0] = val; // Sekarang valid karena keduanya Notification
    }
    else
    {
        int newTail = (IDX_TAIL(*pq) + 1) % CAPACITY;
        IDX_TAIL(*pq) = newTail;
        pq->buffer[newTail] = val;

        // Perlu fungsi pembanding khusus untuk Notification
        int i = newTail;
        while (i != IDX_HEAD(*pq))
        {
            int prev = (i - 1 + CAPACITY) % CAPACITY;
            // Bandingkan berdasarkan importance dan time
            if (calculatePriorityPQ(pq->buffer[i]) > calculatePriorityPQ(pq->buffer[prev]))
            {
                ElType temp = pq->buffer[i];
                pq->buffer[i] = pq->buffer[prev];
                pq->buffer[prev] = temp;
                i = prev;
            }
            else
            {
                break;
            }
        }
    }
}

int calculatePriorityPQ(Notification n)
{
    return n.importance * 1000000 - n.time; // importance lebih prioritas, waktu lebih awal lebih prioritas
}

void dequeuePQ(PrioQueue *pq, ElType *val)
{
    *val = HEAD(*pq);
    if (IDX_HEAD(*pq) == IDX_TAIL(*pq))
    {
        IDX_HEAD(*pq) = IDX_UNDEF;
        IDX_TAIL(*pq) = IDX_UNDEF;
    }
    else
    {
        IDX_HEAD(*pq)
        ++;
    }
}

void displayPQ(PrioQueue pq)
{
    printf("[");
    if (!isPQEmpty(pq))
    {
        int i = IDX_HEAD(pq);
        while (i != IDX_TAIL(pq))
        {
            printf("(%d,%d,%s)", pq.buffer[i].time,
                   pq.buffer[i].importance,
                   pq.buffer[i].subject);
            printf(",");
            i = (i + 1) % CAPACITY;
        }
        // Print elemen terakhir
        printf("(%d,%d,%s)", pq.buffer[i].time,
               pq.buffer[i].importance,
               pq.buffer[i].subject);
    }
    printf("]\n");
}
