/*
Name: Rihan Kabir
Login: rihan@uoguelph.ca
Student Number: 1344481
Date: 2025/9/26
*/

#include <stdlib.h>
#include "array.h"
#include "mem.h"

struct array *array_new( int size ){
    
    struct array *arr = malloc(sizeof(struct array));
    arr->elements = 0;
    arr->addr = mem_alloc(size);

    return arr;
}

int array_get( struct array *ptr, int index ){
    return get_value(ptr->addr + index);

}

void array_push( struct array *ptr, int value ){

    for(int i = ptr->elements - 1; i >= 0; i--){
        int temp = get_value(ptr->addr + i);
        set_value(ptr->addr + i + 1, temp);
    }

    set_value(ptr->addr, value);
    ptr->elements += 1;
}

void array_append( struct array *ptr, int value ){
    set_value(ptr->addr + ptr->elements, value);
    ptr->elements += 1;
}

void array_pop( struct array *ptr ){

    for(int i = 1; i <= ptr->elements-1; i++){
        int temp = get_value(ptr->addr + i);
        set_value(ptr->addr + i - 1, temp);
    }

    ptr->elements -= 1;
}

void array_truncate( struct array *ptr ){
    ptr->elements -= 1;
}

void array_free( struct array *ptr ){
    mem_free(ptr->addr);
    free(ptr);
}
