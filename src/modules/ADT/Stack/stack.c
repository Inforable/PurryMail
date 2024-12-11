#include <stdio.h>
#include "stack.h"

/* *** Konstruktor/Kreator *** */
void CreateStack(Stack *s)
{
    s->idxTop = IDX_UNDEF_STACK;
}

/* *** Validator *** */
boolean isEmptyStack(Stack s)
{
    return s.idxTop == IDX_UNDEF_STACK;
}

boolean isFull(Stack s)
{
    return s.idxTop == STACK_CAPACITY - 1;
}

/* *** Primitif Add/Delete *** */
void Push(Stack *s, StackElType val)
{
    if (!isFull(*s))
    {
        s->idxTop++;
        s->buffer[s->idxTop] = val;
    }
}

boolean Pop(Stack *s, StackElType *val)
{
    if (isEmptyStack(*s))
    {
        return false;
    }
    *val = s->buffer[s->idxTop];
    s->idxTop--;
    return true;
}

/* *** Operator Tambahan untuk UNDO/REDO *** */
boolean Peek(Stack s, StackElType *val)
{
    if (isEmptyStack(s))
    {
        return false;
    }
    *val = s.buffer[s.idxTop];
    return true;
}

void clearStack(Stack *s)
{
    s->idxTop = IDX_UNDEF_STACK;
}

int stackLength(Stack s)
{
    return s.idxTop + 1;
}