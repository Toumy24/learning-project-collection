#include<stdio.h>
#include<stdlib.h>

typedef struct node
{
    int data;
    struct node *next;
} node;

typedef struct
{
    node *top;
} lstack;

lstack new_stack(){
    lstack s;
    s.top = NULL;
    return s;
}

int empty(lstack s){
    return s.top == NULL;
}

void push(lstack *s, int x){
    node *p = malloc(sizeof(node));
    p->data = x;
    p->next = s->top;
    s->top = p;
}

int pop(lstack *s){
    node *p = s->top;
    int x = p->data;
    s->top = p->next;
    free(p);
    return x;
}

int top(lstack s){
    return s.top->data;
}
