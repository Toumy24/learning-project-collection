#include<stdio.h>
#include<stdlib.h>

#define MAXN 10000

typedef struct
{
    int data[MAXN];
    int top;
} stack;

stack new_stack(){
    stack s;
    s.top = -1;
    return s;
}

int empty(stack s){
    return s.top == -1;
}

void push(stack *s, int x){
    s->data[++s->top] = x;
}

int pop(stack *s){
    return s->data[s->top--];
}

int top(stack s){
    return s.data[s.top];
}
