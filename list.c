#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

// Allocate memory for a new list
list_t* list_alloc() {
    list_t *list = (list_t*)malloc(sizeof(list_t));
    list->head = NULL;
    return list;
}

// Free all nodes and the list itself
void list_free(list_t *l) {
    if (l == NULL) return;
    
    node_t *current = l->head;
    while (current != NULL) {
        node_t *temp = current;
        current = current->next;
        free(temp);
    }
    free(l);
}

// Print the list to stdout
void list_print(list_t *l) {
    if (l == NULL || l->head == NULL) {
        printf("[]\n");
        return;
    }
    
    printf("[");
    node_t *current = l->head;
    while (current != NULL) {
        printf("%d", current->value);
        if (current->next != NULL) {
            printf(", ");
        }
        current = current->next;
    }
    printf("]\n");
}

// Convert list to string format
char* listToString(list_t *l) {
    static char result[1024];
    
    if (l == NULL || l->head == NULL) {
        sprintf(result, "[]");
        return result;
    }
    
    sprintf(result, "[");
    node_t *current = l->head;
    while (current != NULL) {
        char temp[20];
        sprintf(temp, "%d", current->value);
        strcat(result, temp);
        if (current->next != NULL) {
            strcat(result, ", ");
        }
        current = current->next;
    }
    strcat(result, "]");
    return result;
}

// Return the length of the list
int list_length(list_t *l) {
    if (l == NULL) return 0;
    
    int count = 0;
    node_t *current = l->head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

// Add element to the back of the list
void list_add_to_back(list_t *l, int value) {
    if (l == NULL) return;
    
    node_t *new_node = (node_t*)malloc(sizeof(node_t));
    new_node->value = value;
    new_node->next = NULL;
    
    if (l->head == NULL) {
        l->head = new_node;
        return;
    }
    
    node_t *current = l->head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
}

// Add element to the front of the list
void list_add_to_front(list_t *l, int value) {
    if (l == NULL) return;
    
    node_t *new_node = (node_t*)malloc(sizeof(node_t));
    new_node->value = value;
    new_node->next = l->head;
    l->head = new_node;
}

// Add element at specific index
void list_add_at_index(list_t *l, int index, int value) {
    if (l == NULL || index < 0) return;
    
    if (index == 0) {
        list_add_to_front(l, value);
        return;
    }
    
    node_t *current = l->head;
    for (int i = 0; i < index - 1 && current != NULL; i++) {
        current = current->next;
    }
    
    if (current == NULL) return;
    
    node_t *new_node = (node_t*)malloc(sizeof(node_t));
    new_node->value = value;
    new_node->next = current->next;
    current->next = new_node;
}

// Remove element from the back
int list_remove_from_back(list_t *l) {
    if (l == NULL || l->head == NULL) return -1;
    
    if (l->head->next == NULL) {
        int value = l->head->value;
        free(l->head);
        l->head = NULL;
        return value;
    }
    
    node_t *current = l->head;
    while (current->next->next != NULL) {
        current = current->next;
    }
    
    int value = current->next->value;
    free(current->next);
    current->next = NULL;
    return value;
}

// Remove element from the front
int list_remove_from_front(list_t *l) {
    if (l == NULL || l->head == NULL) return -1;
    
    node_t *temp = l->head;
    int value = temp->value;
    l->head = l->head->next;
    free(temp);
    return value;
}

// Remove element at specific index
int list_remove_at_index(list_t *l, int index) {
    if (l == NULL || l->head == NULL || index < 0) return -1;
    
    if (index == 0) {
        return list_remove_from_front(l);
    }
    
    node_t *current = l->head;
    for (int i = 0; i < index - 1 && current != NULL; i++) {
        current = current->next;
    }
    
    if (current == NULL || current->next == NULL) return -1;
    
    node_t *temp = current->next;
    int value = temp->value;
    current->next = temp->next;
    free(temp);
    return value;
}

// Get element at specific index
int list_get_elem_at(list_t *l, int index) {
    if (l == NULL || l->head == NULL || index < 0) return -1;
    
    node_t *current = l->head;
    for (int i = 0; i < index && current != NULL; i++) {
        current = current->next;
    }
    
    if (current == NULL) return -1;
    return current->value;
}

// Check if value exists in list
int list_is_in(list_t *l, int value) {
    if (l == NULL) return 0;
    
    node_t *current = l->head;
    while (current != NULL) {
        if (current->value == value) return 1;
        current = current->next;
    }
    return 0;
}

// Get index of value (-1 if not found)
int list_get_index_of(list_t *l, int value) {
    if (l == NULL) return -1;
    
    node_t *current = l->head;
    int index = 0;
    while (current != NULL) {
        if (current->value == value) return index;
        current = current->next;
        index++;
    }
    return -1;
}