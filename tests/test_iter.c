#include "cstructs/iter.h"

#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int double_int(const void *in, void *out) {
    int val = *(const int *)in;
    *(int *)out = val * 2;
    return 0;
}

int is_even(const void *elem) { return (*(const int *)elem) % 2 == 0; }

int add_to_sum(void *acc, const void *elem) {
    int *sum_ptr = (int *)acc;
    *sum_ptr += *(const int *)elem;
    return 0;
}

int count_func(const void *elem) {
    (void)elem;
    return 0;
}

int main(void) {
    int arr[] = {1, 2, 3, 4, 5};
    size_t n = 5;
    size_t elem_size = sizeof(int);

    {
        void *mapped = NULL;
        assert(iter_map(arr, n, elem_size, double_int, &mapped) == 0);
        assert(mapped != NULL);

        int *result = (int *)mapped;
        assert(result[0] == 2);
        assert(result[1] == 4);
        assert(result[2] == 6);
        assert(result[3] == 8);
        assert(result[4] == 10);

        free(mapped);
    }

    {
        void *filtered = NULL;
        int count = iter_filter(arr, n, elem_size, is_even, &filtered);
        assert(count == 2);
        assert(filtered != NULL);

        int *result = (int *)filtered;
        assert(result[0] == 2);
        assert(result[1] == 4);

        free(filtered);
    }

    {
        void *empty_map = NULL;
        assert(iter_map(NULL, 0, elem_size, double_int, &empty_map) == 0);
        assert(empty_map == NULL);
    }

    {
        void *empty_filter = NULL;
        int count = iter_filter(NULL, 0, elem_size, is_even, &empty_filter);
        assert(count == 0);
        assert(empty_filter == NULL);
    }

    { assert(iter_foreach(arr, n, elem_size, count_func) == 0); }

    {
        size_t idx = iter_find(arr, n, elem_size, is_even);
        assert(idx == 1);
    }

    {
        int no_match_predicate(const void *elem) { return (*(const int *)elem) > 100; }
        size_t idx = iter_find(arr, n, elem_size, no_match_predicate);
        assert(idx == (size_t)-1);
    }

    {
        size_t idx = iter_find(arr, 0, elem_size, is_even);
        assert(idx == (size_t)-1);
    }

    {
        size_t count = iter_count(arr, n, elem_size, is_even);
        assert(count == 2);
    }

    {
        int no_match_predicate(const void *elem) { return (*(const int *)elem) > 100; }
        size_t count = iter_count(arr, n, elem_size, no_match_predicate);
        assert(count == 0);
    }

    {
        size_t count = iter_count(arr, 0, elem_size, is_even);
        assert(count == 0);
    }

    {
        int all_match_predicate(const void *elem) {
            (void)elem;
            return 1;
        }
        size_t count = iter_count(arr, n, elem_size, all_match_predicate);
        assert(count == n);
    }

    {
        int result = iter_any(arr, n, elem_size, is_even);
        assert(result == 1);
    }

    {
        int no_match_predicate(const void *elem) { return (*(const int *)elem) > 100; }
        int result = iter_any(arr, n, elem_size, no_match_predicate);
        assert(result == 0);
    }

    {
        int result = iter_any(arr, 0, elem_size, is_even);
        assert(result == 0);
    }

    {
        int all_even(const void *elem) { return (*(const int *)elem) % 2 == 0; }
        int result = iter_all(arr, n, elem_size, all_even);
        assert(result == 0);
    }

    {
        int all_positive(const void *elem) { return (*(const int *)elem) > 0; }
        int result = iter_all(arr, n, elem_size, all_positive);
        assert(result == 1);
    }

    {
        int all_match(const void *elem) {
            (void)elem;
            return 1;
        }
        int result = iter_all(arr, n, elem_size, all_match);
        assert(result == 1);
    }

    {
        int no_match(const void *elem) {
            (void)elem;
            return 0;
        }
        int result = iter_all(arr, n, elem_size, no_match);
        assert(result == 0);
    }

    {
        int result = iter_all(arr, 0, elem_size, is_even);
        assert(result == 1);
    }

    {
        int sum = 0;
        assert(iter_reduce(arr, n, elem_size, &sum, add_to_sum) == 0);
        assert(sum == 15);
    }

    {
        int product = 1;
        int multiply(void *acc, const void *elem) {
            int *prod_ptr = (int *)acc;
            *prod_ptr *= *(const int *)elem;
            return 0;
        }
        assert(iter_reduce(arr, n, elem_size, &product, multiply) == 0);
        assert(product == 120);
    }

    {
        int sum2 = 0;
        assert(iter_reduce(arr, 0, elem_size, &sum2, add_to_sum) == 0);
        assert(sum2 == 0);
    }

    {
        int value = 5;
        int result = iter_reduce(&value, 1, elem_size, &value, add_to_sum);
        assert(result == 0);
        assert(value == 10);
    }

    {
        typedef struct {
            int max;
        } acc_t;

        int find_max(void *acc, const void *elem) {
            acc_t *acc_ptr = (acc_t *)acc;
            int val = *(const int *)elem;
            if (val > acc_ptr->max) {
                acc_ptr->max = val;
            }
            return 0;
        }

        acc_t acc = {.max = INT_MIN};
        assert(iter_reduce(arr, n, elem_size, &acc, find_max) == 0);
        assert(acc.max == 5);
    }

    {
        int error_sum(void *acc, const void *elem) {
            int *sum_ptr = (int *)acc;
            int val = *(const int *)elem;
            if (val > 3) {
                return -1;
            }
            *sum_ptr += val;
            return 0;
        }

        int sum = 0;
        assert(iter_reduce(arr, n, elem_size, &sum, error_sum) == -1);
        assert(sum == 6);
    }

    printf("test_iter: ok\n");
    return 0;
}
