// list/list.c
// 
// Implementation for linked list.
//
// <Author>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

list_t *list_alloc() { return NULL; }
void list_free(list_t *l) {}

char* listToString(list_t* l) {
    // Static buffer: simple for this assignment, no malloc/free needed
    // (Server just reads this string and sends it.)
    static char str[1024];

    str[0] = '\0';  // start as empty string

    if (l == NULL || l->head == NULL) {
        // empty list -> empty string
        return str;
    }

    node_t* curr = l->head;
    char temp[32];

    while (curr != NULL) {
        // append current value
        snprintf(temp, sizeof(temp), "%d", curr->value);
        strcat(str, temp);

        // put a space between elements (but not after the last one)
        if (curr->next != NULL) {
            strcat(str, " ");
        }

        curr = curr->next;
    }

    return str;
}

void list_print(list_t *l) {}
int list_length(list_t *l) { return -1; }

void list_add_to_back(list_t *l, elem value) {}
void list_add_to_front(list_t *l, elem value) {}
void list_add_at_index(list_t *l, elem value, int index) {}

elem list_remove_from_back(list_t *l) { return -1; }
elem list_remove_from_front(list_t *l) { return -1; }
elem list_remove_at_index(list_t *l, int index) { return -1; }

bool list_is_in(list_t *l, elem value) { return false; }
elem list_get_elem_at(list_t *l, int index) { return -1; }
int list_get_index_of(list_t *l, elem value) { return -1; }