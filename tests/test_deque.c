#include <assert.h>
#include <cstructs/deque.h>
#include <stdio.h>
#include <string.h>

static int int_cmp(const void *a, const void *b) {
    int va = *(int *)a;
    int vb = *(int *)b;
    return va - vb;
}

int main(void) {
    deque d;
    deque_init(&d, sizeof(int));

    assert(deque_len(&d) == 0);

    int x = 42;
    deque_push_back(&d, &x);
    assert(deque_len(&d) == 1);
    assert(*(int *)deque_at(&d, 0) == 42);

    x = 10;
    deque_push_front(&d, &x);
    assert(deque_len(&d) == 2);
    assert(*(int *)deque_at(&d, 0) == 10);
    assert(*(int *)deque_at(&d, 1) == 42);

    x = 99;
    deque_push_back(&d, &x);
    assert(deque_len(&d) == 3);
    assert(*(int *)deque_at(&d, 2) == 99);

    int out;
    deque_pop_front(&d, &out);
    assert(out == 10);
    assert(deque_len(&d) == 2);
    assert(*(int *)deque_at(&d, 0) == 42);
    assert(*(int *)deque_at(&d, 1) == 99);

    deque_pop_back(&d, &out);
    assert(out == 99);
    assert(deque_len(&d) == 1);
    assert(*(int *)deque_at(&d, 0) == 42);

    deque_pop_front(&d, &out);
    assert(out == 42);
    assert(deque_len(&d) == 0);

    deque_free(&d);

    deque_init(&d, sizeof(int));
    for (int i = 0; i < 100; i++) {
        if (i % 2 == 0) {
            deque_push_back(&d, &i);
        } else {
            deque_push_front(&d, &i);
        }
    }

    assert(deque_len(&d) == 100);

    for (size_t i = 0; i < deque_len(&d); i++) {
        int *elem = (int *)deque_at(&d, i);
        assert(elem != NULL);
    }

    while (deque_len(&d) > 0) {
        deque_pop_back(&d, &out);
    }
    assert(deque_len(&d) == 0);

    deque_free(&d);

    deque_init(&d, sizeof(int));
    for (int i = 1; i <= 10; i++) {
        deque_push_back(&d, &i);
    }

    for (int i = 1; i <= 10; i++) {
        assert(*(int *)deque_at(&d, i - 1) == i);
    }

    for (int i = 0; i < 10; i++) {
        deque_pop_front(&d, &out);
        assert(out == i + 1);
    }

    deque_free(&d);

    deque_init(&d, sizeof(int));
    for (int i = 1; i <= 10; i++) {
        deque_push_front(&d, &i);
    }

    assert(*(int *)deque_at(&d, 0) == 10);
    assert(*(int *)deque_at(&d, 9) == 1);

    deque_free(&d);

    deque_init(&d, sizeof(double));
    double dx = 3.14;
    deque_push_back(&d, &dx);
    dx = 2.71;
    deque_push_front(&d, &dx);

    double dout;
    deque_pop_front(&d, &dout);
    assert(dout == 2.71);
    deque_pop_front(&d, &dout);
    assert(dout == 3.14);

    deque_free(&d);

    deque_init(&d, sizeof(int));
    assert(deque_capacity(&d) == 0);

    int val = 1;
    deque_push_back(&d, &val);
    size_t cap_after_push = deque_capacity(&d);
    assert(cap_after_push > 0);
    assert(deque_len(&d) == 1);

    for (int i = 2; i <= 10; i++) {
        deque_push_back(&d, &i);
    }
    assert(deque_len(&d) == 10);
    assert(deque_capacity(&d) >= 10);

    size_t cap_before_clear = deque_capacity(&d);
    deque_clear(&d);
    assert(deque_len(&d) == 0);
    assert(deque_capacity(&d) == cap_before_clear);

    deque_free(&d);

    deque_init(&d, sizeof(int));
    deque_reverse(&d);
    assert(deque_len(&d) == 0);
    deque_free(&d);

    deque_init(&d, sizeof(int));
    int single = 42;
    deque_push_back(&d, &single);
    deque_reverse(&d);
    assert(deque_len(&d) == 1);
    assert(*(int *)deque_at(&d, 0) == 42);
    deque_free(&d);

    deque_init(&d, sizeof(int));
    for (int i = 1; i <= 5; i++) {
        deque_push_back(&d, &i);
    }
    deque_reverse(&d);
    assert(deque_len(&d) == 5);
    assert(*(int *)deque_at(&d, 0) == 5);
    assert(*(int *)deque_at(&d, 1) == 4);
    assert(*(int *)deque_at(&d, 2) == 3);
    assert(*(int *)deque_at(&d, 3) == 2);
    assert(*(int *)deque_at(&d, 4) == 1);
    deque_free(&d);

    deque_init(&d, sizeof(int));
    for (int i = 1; i <= 6; i++) {
        deque_push_back(&d, &i);
    }
    deque_reverse(&d);
    assert(deque_len(&d) == 6);
    assert(*(int *)deque_at(&d, 0) == 6);
    assert(*(int *)deque_at(&d, 1) == 5);
    assert(*(int *)deque_at(&d, 5) == 1);
    deque_free(&d);

    deque_init(&d, sizeof(int));
    for (int i = 1; i <= 8; i++) {
        deque_push_back(&d, &i);
    }
    for (int i = 0; i < 3; i++) {
        deque_pop_front(&d, &out);
    }
    for (int i = 20; i <= 22; i++) {
        deque_push_back(&d, &i);
    }
    deque_reverse(&d);
    assert(deque_len(&d) == 8);
    assert(*(int *)deque_at(&d, 0) == 22);
    assert(*(int *)deque_at(&d, 1) == 21);
    assert(*(int *)deque_at(&d, 7) == 4);
    deque_free(&d);

    deque_init(&d, sizeof(int));
    int search_val = 5;
    assert(deque_index_of(&d, &search_val, int_cmp) == (size_t)-1);
    deque_free(&d);

    deque_init(&d, sizeof(int));
    int single_val = 42;
    deque_push_back(&d, &single_val);
    assert(deque_index_of(&d, &single_val, int_cmp) == 0);
    int not_found = 100;
    assert(deque_index_of(&d, &not_found, int_cmp) == (size_t)-1);
    deque_free(&d);

    deque_init(&d, sizeof(int));
    for (int i = 1; i <= 10; i++) {
        deque_push_back(&d, &i);
    }
    int search = 1;
    assert(deque_index_of(&d, &search, int_cmp) == 0);
    search = 10;
    assert(deque_index_of(&d, &search, int_cmp) == 9);
    search = 5;
    assert(deque_index_of(&d, &search, int_cmp) == 4);
    search = 100;
    assert(deque_index_of(&d, &search, int_cmp) == (size_t)-1);
    deque_free(&d);

    deque_init(&d, sizeof(int));
    int values[] = {1, 2, 2, 3, 2, 4};
    for (size_t i = 0; i < 6; i++) {
        deque_push_back(&d, &values[i]);
    }
    int dup_search = 2;
    assert(deque_index_of(&d, &dup_search, int_cmp) == 1);
    deque_free(&d);

    deque_init(&d, sizeof(int));
    for (int i = 1; i <= 5; i++) {
        deque_push_front(&d, &i);
    }
    int front_search = 5;
    assert(deque_index_of(&d, &front_search, int_cmp) == 0);
    front_search = 1;
    assert(deque_index_of(&d, &front_search, int_cmp) == 4);
    deque_free(&d);

    deque_init(&d, sizeof(int));
    int first = 42;
    deque_push_back(&d, &first);
    assert(*(int *)deque_front(&d) == 42);
    assert(*(int *)deque_back(&d) == 42);
    deque_free(&d);

    deque_init(&d, sizeof(int));
    int a = 1, b = 2, c = 3;
    deque_push_back(&d, &a);
    deque_push_back(&d, &b);
    deque_push_back(&d, &c);
    assert(*(int *)deque_front(&d) == 1);
    assert(*(int *)deque_back(&d) == 3);
    deque_free(&d);

    deque_init(&d, sizeof(int));
    for (int i = 1; i <= 10; i++) {
        deque_push_back(&d, &i);
    }
    for (int i = 0; i < 3; i++) {
        deque_pop_front(&d, &out);
    }
    assert(*(int *)deque_front(&d) == 4);
    assert(*(int *)deque_back(&d) == 10);
    deque_free(&d);

    deque_init(&d, sizeof(int));
    assert(deque_capacity(&d) == 0);
    assert(deque_reserve(&d, 20) == 0);
    assert(deque_capacity(&d) == 20);
    deque_free(&d);

    deque_init(&d, sizeof(int));
    for (int i = 1; i <= 5; i++) {
        deque_push_back(&d, &i);
    }
    size_t old_cap = deque_capacity(&d);
    assert(deque_reserve(&d, old_cap) == 0);
    assert(deque_capacity(&d) == old_cap);
    assert(deque_len(&d) == 5);
    deque_free(&d);

    deque_init(&d, sizeof(int));
    for (int i = 1; i <= 5; i++) {
        deque_push_back(&d, &i);
    }
    assert(deque_reserve(&d, 50) == 0);
    assert(deque_capacity(&d) == 50);
    assert(deque_len(&d) == 5);
    for (int i = 1; i <= 5; i++) {
        assert(*(int *)deque_at(&d, i - 1) == i);
    }
    deque_free(&d);

    deque_init(&d, sizeof(int));
    for (int i = 1; i <= 10; i++) {
        deque_push_back(&d, &i);
    }
    for (int i = 0; i < 3; i++) {
        deque_pop_front(&d, &out);
    }
    for (int i = 11; i <= 13; i++) {
        deque_push_back(&d, &i);
    }
    assert(deque_reserve(&d, 50) == 0);
    assert(deque_capacity(&d) == 50);
    assert(deque_len(&d) == 10);
    assert(*(int *)deque_at(&d, 0) == 4);
    assert(*(int *)deque_at(&d, 9) == 13);
    deque_free(&d);

    printf("test_deque: ok\n");
    return 0;
}
