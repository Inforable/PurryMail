#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

void CreateStack(Stack *s)
{
    s->top = NULL;
}

boolean isStackEmpty(Stack s)
{
    return s.top == NULL;
}

StackElType getTop(Stack s)
{
    return s.top->info;
}

void push(Stack *s, StackElType x)
{
    Address p = (Address)malloc(sizeof(Node));
    if (p != NULL)
    {
        p->info = x;
        p->next = s->top;
        s->top = p;
    }
}

void pop(Stack *s, StackElType *x)
{
    if (!isStackEmpty(*s))
    {
        Address p = s->top;
        *x = p->info;
        s->top = p->next;
        free(p);
    }
}

void deallocStack(Stack *s)
{
    while (!isStackEmpty(*s))
    {
        StackElType temp;
        pop(s, &temp);
    }
}