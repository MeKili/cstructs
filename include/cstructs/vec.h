#ifndef CSTRUCTS_VEC_H
#define CSTRUCTS_VEC_H

#include <stddef.h>

/* A generic dynamic array that stores fixed-size elements by value. */
typedef struct {
    unsigned char *data;
    size_t elem_size;
    size_t len;
    size_t cap;
} vec;

/* Initialise an empty vector for elements of `elem_size` bytes. */
void vec_init(vec *v, size_t elem_size);

/* Append a copy of `*elem` to the vector. Returns 0 on success, -1 on allocation failure. */
int vec_push(vec *v, const void *elem);

/* Remove and return the last element into `*out`. Behaviour is undefined if `vec_len(v) == 0`. */
void vec_pop(vec *v, void *out);

/* Return a pointer to element `i`. Behaviour is undefined if `i >= vec_len(v)`. */
void *vec_at(const vec *v, size_t i);

/* Return a pointer to the first element. Behaviour is undefined if `vec_len(v) == 0`. */
void *vec_first(const vec *v);

/* Return a pointer to the last element. Behaviour is undefined if `vec_len(v) == 0`. */
void *vec_last(const vec *v);

/* Number of elements currently stored. */
size_t vec_len(const vec *v);

/* Current capacity (allocated slots, may be > len). */
size_t vec_capacity(const vec *v);

/* Clear all elements without freeing storage. */
void vec_clear(vec *v);

/* Remove the element at index `i`, shifting subsequent elements.
 * Returns 0 on success, -1 if i >= len. Behaviour is undefined if vector is empty and i == 0. */
int vec_remove(vec *v, size_t i);

/* Insert a copy of `*elem` at index `i`, shifting subsequent elements.
 * Returns 0 on success, -1 if i > len or on allocation failure. */
int vec_insert(vec *v, size_t i, const void *elem);

/* Free the vector's storage and reset it to the empty state. */
void vec_free(vec *v);

/* Reverse the order of all elements in the vector. */
void vec_reverse(vec *v);

/* Reserve capacity for at least `new_cap` elements. Returns 0 on success, -1 on allocation failure.
 * If the current capacity is already >= new_cap, this is a no-op. */
int vec_reserve(vec *v, size_t new_cap);

/* Shrink the capacity to exactly match the number of elements (free excess storage).
 * Returns 0 on success, -1 on allocation failure. */
int vec_shrink_to_fit(vec *v);

/* Swap elements at indices i and j. Returns 0 on success, -1 if either index is out of bounds. */
int vec_swap(vec *v, size_t i, size_t j);

/* Find the index of the first element equal to `elem` according to `cmp`.
 * Returns the index of the first matching element, or (size_t)-1 if not found. */
size_t vec_index_of(const vec *v, const void *elem, int (*cmp)(const void *, const void *));

/* Find the first element matching a predicate.
 * Returns the index of the first matching element, or (size_t)-1 if not found. */
size_t vec_find(const vec *v, int (*predicate)(const void *elem));

/* Sort elements in-place using merge sort. Returns 0 on success, -1 on allocation failure. */
int vec_sort(vec *v, int (*cmp)(const void *, const void *));

/* Binary search in a sorted vector.
 * Returns 1 if found and sets *out_idx to the index, 0 if not found. */
int vec_binary_search(const vec *v, const void *key, int (*cmp)(const void *, const void *),
                      size_t *out_idx);

/* Extend vector `dst` by appending all elements from vector `src`.
 * Both vectors must have the same element size. Returns 0 on success, -1 on allocation failure. */
int vec_extend(vec *dst, const vec *src);

#endif /* CSTRUCTS_VEC_H */
