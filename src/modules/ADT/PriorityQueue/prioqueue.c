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
        pq->buffer[0] = val;
    }
    else
    {
        int newTail;
        if (IDX_TAIL(*pq) == CAPACITY - 1)
        {
            newTail = 0;
        }
        else
        {
            newTail = IDX_TAIL(*pq) + 1;
        }
        IDX_TAIL(*pq) = newTail;
        pq->buffer[newTail] = val;
        int i = newTail;
        while (i != IDX_HEAD(*pq))
        {
            int prev;
            if (i == 0)
            {
                prev = CAPACITY - 1;
            }
            else
            {
                prev = i - 1;
            }
            if (pq->buffer[i] > pq->buffer[prev])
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
    if (isPQEmpty(pq))
    {
        printf("[]\n");
    }
    else
    {
        printf("[");
        int i = IDX_HEAD(pq);
        while (i != IDX_TAIL(pq))
        {
            printf("%d,", pq.buffer[i]);

            if (i == CAPACITY - 1)
            {
                i = 0;
            }
            else
            {
                i++;
            }
        }
        printf("%d]\n", pq.buffer[i]);
    }
}
