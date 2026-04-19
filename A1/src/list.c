/*
Name: Rihan Kabir
Login: rihan@uoguelph.ca
Student Number: 1344481
Date: 2025/9/26
*/

#include <stdlib.h>
#include "list.h"
#include "mem.h"

struct list *list_new( void ){
    
    struct list *lst = malloc(sizeof(struct list));
    lst->head = 0;
    lst->current = 0;

    return lst;
}

void list_start( struct list *list ){
    list->current = list->head;
}

void list_next( struct list *list ){
    int next = get_next(list->current + 1);
    list->current = next;
}

int list_get( struct list *list ){
    return get_value(list->current);
}

void list_push( struct list *list, int value ){
    int node = mem_alloc(2); 
    set_value(node, value);
    set_next(node + 1, list->head); 
    list->head = node;
}

void list_append( struct list *list, int value ){
    int node = mem_alloc(2);
    set_value(node, value);
    set_next(node + 1, 0); 

    if (list->head == 0) {
        list->head = node;
        return;
    }

    int cur = list->head;
    while (1) {
        int nxt = get_next(cur + 1);
        if (nxt == 0) {
            set_next(cur + 1, node);
            break;
        }
        cur = nxt;
    }
}

void list_pop(struct list *list) {
    int old = list->head;
    int newhead = get_next(old + 1);
    list->head = newhead;
    mem_free(old);
}

void list_truncate(struct list *list) {
    int cur = list->head;
    int prev = 0;

    while (1) {
        int nxt = get_next(cur + 1);
        if (nxt == 0) {
            if (prev == 0) {
                mem_free(cur);
                list->head = 0;
            } else {
                set_next(prev + 1, 0);
                mem_free(cur);
            }
            break;
        }
        prev = cur;
        cur = nxt;
    }
}

void list_free(struct list *list) {
    int cur = list->head;
    while (cur != 0) {
        int nxt = get_next(cur + 1);
        mem_free(cur);
        cur = nxt;
    }
    free(list);
}
