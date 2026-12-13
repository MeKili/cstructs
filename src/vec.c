#include "../include/cstructs/vec.h"
#include "../include/cstructs/sort.h"

#include <stdlib.h>
#include <string.h>

void vec_init(vec *v, size_t elem_size) {
    v->data = NULL;
    v->elem_size = elem_size;
    v->len = 0;
    v->cap = 0;
}

int vec_push(vec *v, const void *elem) {
    if (v->len == v->cap) {
        size_t new_cap = v->cap == 0 ? 4 : v->cap * 2;
        unsigned char *new_data = realloc(v->data, new_cap * v->elem_size);
        if (new_data == NULL) {
            return -1;
        }
        v->data = new_data;
        v->cap = new_cap;
    }
    memcpy(v->data + v->len * v->elem_size, elem, v->elem_size);
    v->len++;
    return 0;
}

void vec_pop(vec *v, void *out) {
    memcpy(out, v->data + (v->len - 1) * v->elem_size, v->elem_size);
    v->len--;
}

void *vec_at(const vec *v, size_t i) { return v->data + i * v->elem_size; }

void *vec_first(const vec *v) { return v->data; }

void *vec_last(const vec *v) { return v->data + (v->len - 1) * v->elem_size; }

size_t vec_len(const vec *v) { return v->len; }

size_t vec_capacity(const vec *v) { return v->cap; }

void vec_clear(vec *v) { v->len = 0; }

int vec_remove(vec *v, size_t i) {
    if (i >= v->len) {
        return -1;
    }
    if (i < v->len - 1) {
        memmove(v->data + i * v->elem_size, v->data + (i + 1) * v->elem_size,
                (v->len - i - 1) * v->elem_size);
    }
    v->len--;
    return 0;
}

int vec_insert(vec *v, size_t i, const void *elem) {
    if (i > v->len) {
        return -1;
    }
    if (v->len == v->cap) {
        size_t new_cap = v->cap == 0 ? 4 : v->cap * 2;
        unsigned char *new_data = realloc(v->data, new_cap * v->elem_size);
        if (new_data == NULL) {
            return -1;
        }
        v->data = new_data;
        v->cap = new_cap;
    }
    if (i < v->len) {
        memmove(v->data + (i + 1) * v->elem_size, v->data + i * v->elem_size,
                (v->len - i) * v->elem_size);
    }
    memcpy(v->data + i * v->elem_size, elem, v->elem_size);
    v->len++;
    return 0;
}

void vec_free(vec *v) {
    free(v->data);
    v->data = NULL;
    v->len = 0;
    v->cap = 0;
}

void vec_reverse(vec *v) {
    unsigned char *tmp = malloc(v->elem_size);
    if (tmp == NULL) {
        return;
    }
    for (size_t i = 0; i < v->len / 2; i++) {
        size_t j = v->len - 1 - i;
        memcpy(tmp, v->data + i * v->elem_size, v->elem_size);
        memcpy(v->data + i * v->elem_size, v->data + j * v->elem_size, v->elem_size);
        memcpy(v->data + j * v->elem_size, tmp, v->elem_size);
    }
    free(tmp);
}

int vec_reserve(vec *v, size_t new_cap) {
    if (new_cap <= v->cap) {
        return 0;
    }
    unsigned char *new_data = realloc(v->data, new_cap * v->elem_size);
    if (new_data == NULL) {
        return -1;
    }
    v->data = new_data;
    v->cap = new_cap;
    return 0;
}

int vec_shrink_to_fit(vec *v) {
    if (v->len == v->cap) {
        return 0;
    }
    if (v->len == 0) {
        free(v->data);
        v->data = NULL;
        v->cap = 0;
        return 0;
    }
    unsigned char *new_data = realloc(v->data, v->len * v->elem_size);
    if (new_data == NULL) {
        return -1;
    }
    v->data = new_data;
    v->cap = v->len;
    return 0;
}

int vec_swap(vec *v, size_t i, size_t j) {
    if (i >= v->len || j >= v->len) {
        return -1;
    }
    if (i == j) {
        return 0;
    }
    unsigned char *tmp = malloc(v->elem_size);
    if (tmp == NULL) {
        return -1;
    }
    memcpy(tmp, v->data + i * v->elem_size, v->elem_size);
    memcpy(v->data + i * v->elem_size, v->data + j * v->elem_size, v->elem_size);
    memcpy(v->data + j * v->elem_size, tmp, v->elem_size);
    free(tmp);
    return 0;
}

size_t vec_index_of(const vec *v, const void *elem, int (*cmp)(const void *, const void *)) {
    for (size_t i = 0; i < v->len; i++) {
        if (cmp(v->data + i * v->elem_size, elem) == 0) {
            return i;
        }
    }
    return (size_t)-1;
}

size_t vec_find(const vec *v, int (*predicate)(const void *elem)) {
    for (size_t i = 0; i < v->len; i++) {
        if (predicate(v->data + i * v->elem_size)) {
            return i;
        }
    }
    return (size_t)-1;
}

int vec_sort(vec *v, int (*cmp)(const void *, const void *)) {
    return sort_merge(v->data, v->len, v->elem_size, cmp);
}

int vec_binary_search(const vec *v, const void *key, int (*cmp)(const void *, const void *),
                      size_t *out_idx) {
    return sort_bsearch(v->data, v->len, v->elem_size, key, cmp, out_idx);
}

int vec_extend(vec *dst, const vec *src) {
    if (dst->elem_size != src->elem_size) {
        return -1;
    }
    if (src->len == 0) {
        return 0;
    }
    if (vec_reserve(dst, dst->len + src->len) != 0) {
        return -1;
    }
    memcpy(dst->data + dst->len * dst->elem_size, src->data, src->len * src->elem_size);
    dst->len += src->len;
    return 0;
}
