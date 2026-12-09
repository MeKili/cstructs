#include "../include/cstructs/list.h"
#include <stdlib.h>
#include <string.h>

void list_init(list *l, size_t elem_size) {
    l->head = NULL;
    l->elem_size = elem_size;
    l->len = 0;
}

int list_prepend(list *l, const void *elem) {
    list_node *node = malloc(sizeof(list_node));
    if (!node)
        return -1;

    node->data = malloc(l->elem_size);
    if (!node->data) {
        free(node);
        return -1;
    }

    memcpy(node->data, elem, l->elem_size);
    node->next = l->head;
    l->head = node;
    l->len++;

    return 0;
}

int list_append(list *l, const void *elem) {
    list_node *node = malloc(sizeof(list_node));
    if (!node)
        return -1;

    node->data = malloc(l->elem_size);
    if (!node->data) {
        free(node);
        return -1;
    }

    memcpy(node->data, elem, l->elem_size);
    node->next = NULL;
    l->len++;

    if (!l->head) {
        l->head = node;
    } else {
        list_node *curr = l->head;
        while (curr->next)
            curr = curr->next;
        curr->next = node;
    }

    return 0;
}

void list_pop_front(list *l, void *out) {
    list_node *node = l->head;
    memcpy(out, node->data, l->elem_size);
    l->head = node->next;
    free(node->data);
    free(node);
    l->len--;
}

void *list_at(const list *l, size_t i) {
    list_node *curr = l->head;
    while (i > 0) {
        curr = curr->next;
        i--;
    }
    return curr->data;
}

size_t list_len(const list *l) { return l->len; }

void list_clear(list *l) {
    list_node *curr = l->head;
    while (curr) {
        list_node *next = curr->next;
        free(curr->data);
        free(curr);
        curr = next;
    }
    l->head = NULL;
    l->len = 0;
}

void list_free(list *l) {
    list_clear(l);
}

void list_reverse(list *l) {
    list_node *prev = NULL;
    list_node *curr = l->head;
    while (curr) {
        list_node *next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    l->head = prev;
}

size_t list_find(const list *l, int (*predicate)(const void *elem)) {
    list_node *curr = l->head;
    for (size_t i = 0; curr; curr = curr->next, i++) {
        if (predicate(curr->data)) {
            return i;
        }
    }
    return (size_t)-1;
}

size_t list_index_of(const list *l, const void *elem, int (*cmp)(const void *, const void *)) {
    list_node *curr = l->head;
    for (size_t i = 0; curr; curr = curr->next, i++) {
        if (cmp(curr->data, elem) == 0) {
            return i;
        }
    }
    return (size_t)-1;
}

int list_remove_at(list *l, size_t i, void *out) {
    if (i >= l->len)
        return -1;

    if (i == 0) {
        list_pop_front(l, out);
        return 0;
    }

    list_node *prev = l->head;
    for (size_t j = 0; j < i - 1; j++) {
        prev = prev->next;
    }

    list_node *node = prev->next;
    memcpy(out, node->data, l->elem_size);
    prev->next = node->next;
    free(node->data);
    free(node);
    l->len--;

    return 0;
}

int list_insert_at(list *l, size_t i, const void *elem) {
    if (i > l->len)
        return -1;

    if (i == 0) {
        return list_prepend(l, elem);
    }

    if (i == l->len) {
        return list_append(l, elem);
    }

    list_node *node = malloc(sizeof(list_node));
    if (!node)
        return -1;

    node->data = malloc(l->elem_size);
    if (!node->data) {
        free(node);
        return -1;
    }

    memcpy(node->data, elem, l->elem_size);

    list_node *prev = l->head;
    for (size_t j = 0; j < i - 1; j++) {
        prev = prev->next;
    }

    node->next = prev->next;
    prev->next = node;
    l->len++;

    return 0;
}
