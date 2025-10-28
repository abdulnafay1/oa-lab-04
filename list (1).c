// list/list.c
//
// Implementation for linked list.
//
// <Author>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "list.h"

// Allocate a new empty list
list_t *list_alloc() { 
    list_t* mylist = (list_t *) malloc(sizeof(list_t)); 
    mylist->head = NULL;
    return mylist;
}

// Free all nodes and the list itself
void list_free(list_t *l) {
    if (l == NULL) return;
    node_t *current = l->head;
    node_t *next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    free(l);
}

// Print the list
void list_print(list_t *l) {
    if (l == NULL) {
        printf("NULL\n");
        return;
    }
    node_t *curr = l->head;
    while (curr != NULL) {
        printf("%d -> ", curr->value);
        curr = curr->next;
    }
    printf("NULL\n");
}

// Return string version of list
char * listToString(list_t *l) {
    char* buf = (char *) malloc(sizeof(char) * 1024);
    buf[0] = '\0';   // initialize empty string
    char tbuf[20];

    if (l == NULL) {
        strcat(buf, "NULL");
        return buf;
    }

    node_t* curr = l->head;
    while (curr != NULL) {
        sprintf(tbuf, "%d->", curr->value);
        strcat(buf, tbuf);
        curr = curr->next;
    }
    strcat(buf, "NULL");
    return buf;
}

// Utility: create a node on the heap
node_t * getNode(elem value) {
    node_t *mynode = (node_t *) malloc(sizeof(node_t));
    mynode->value = value;
    mynode->next = NULL;
    return mynode;
}

// Return length of list
int list_length(list_t *l) { 
    if (l == NULL) return 0;
    int count = 0;
    node_t* curr = l->head;
    while (curr != NULL) {
        count++;
        curr = curr->next;
    }
    return count;
}

// Add to back
void list_add_to_back(list_t *l, elem value) {
    if (l == NULL) return;
    node_t *n = getNode(value);
    if (l->head == NULL) {
        l->head = n;
        return;
    }
    node_t *curr = l->head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    curr->next = n;
}

// Add to front
void list_add_to_front(list_t *l, elem value) {
    if (l == NULL) return;
    node_t *cur_node = getNode(value);
    cur_node->next = l->head;
    l->head = cur_node;
}

// Add at index (0-based index)
void list_add_at_index(list_t *l, elem value, int index) {
    if (l == NULL) return;

    if (index <= 0) {
        list_add_to_front(l, value);
        return;
    }

    int length = list_length(l);
    if (index > length) {
        // out of bounds
        return;
    }

    node_t *curr = l->head;
    int i;
    for (i = 0; i < index-1 && curr->next != NULL; i++) {
        curr = curr->next;
    }
    node_t *n = getNode(value);
    n->next = curr->next;
    curr->next = n;
}

// Remove from back
elem list_remove_from_back(list_t *l) {
    if (l == NULL || l->head == NULL) return -1;

    if (l->head->next == NULL) {
        elem val = l->head->value;
        free(l->head);
        l->head = NULL;
        return val;
    }

    node_t *curr = l->head;
    while (curr->next->next != NULL) {
        curr = curr->next;
    }
    elem val = curr->next->value;
    free(curr->next);
    curr->next = NULL;
    return val;
}

// Remove from front
elem list_remove_from_front(list_t *l) {
    if (l == NULL || l->head == NULL) return -1;

    node_t *temp = l->head;
    elem val = temp->value;
    l->head = l->head->next;
    free(temp);
    return val;
}

// Remove at index (0-based index)
elem list_remove_at_index(list_t *l, int index) {
    if (l == NULL || l->head == NULL || index < 0) return -1;

    int length = list_length(l);
    if (index >= length) return -1;

    if (index == 0) return list_remove_from_front(l);

    node_t *curr = l->head;
    int i;
    for (i = 0; i < index-1 && curr->next != NULL; i++) {
        curr = curr->next;
    }
    if (curr->next == NULL) return -1;

    node_t *temp = curr->next;
    elem val = temp->value;
    curr->next = temp->next;
    free(temp);
    return val;
}

// Check if element exists in list
bool list_is_in(list_t *l, elem value) {
    if (l == NULL) return false;
    node_t *curr = l->head;
    while (curr != NULL) {
        if (curr->value == value) return true;
        curr = curr->next;
    }
    return false;
}

// Get element at index (0-based)
elem list_get_elem_at(list_t *l, int index) {
    if (l == NULL || index < 0) return -1;
    node_t *curr = l->head;
    int i = 0;
    while (curr != NULL) {
        if (i == index) return curr->value;
        curr = curr->next;
        i++;
    }
    return -1; // not found
}

// Get index of element (0-based)
int list_get_index_of(list_t *l, elem value) {
    if (l == NULL) return -1;
    node_t *curr = l->head;
    int i = 0;
    while (curr != NULL) {
        if (curr->value == value) return i;
        curr = curr->next;
        i++;
    }
    return -1; // not found
}
