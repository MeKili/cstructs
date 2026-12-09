#include "../include/cstructs/list.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    /* Test empty list initialization. */
    {
        list l;
        list_init(&l, sizeof(int));
        assert(list_len(&l) == 0);
        list_free(&l);
    }

    /* Test append and length. */
    {
        list l;
        list_init(&l, sizeof(int));

        int val = 42;
        assert(list_append(&l, &val) == 0);
        assert(list_len(&l) == 1);

        val = 100;
        assert(list_append(&l, &val) == 0);
        assert(list_len(&l) == 2);

        list_free(&l);
    }

    /* Test prepend and access. */
    {
        list l;
        list_init(&l, sizeof(int));

        int val = 1;
        list_append(&l, &val);
        val = 2;
        list_append(&l, &val);
        val = 3;
        list_prepend(&l, &val);

        assert(list_len(&l) == 3);
        assert(*(int *)list_at(&l, 0) == 3);
        assert(*(int *)list_at(&l, 1) == 1);
        assert(*(int *)list_at(&l, 2) == 2);

        list_free(&l);
    }

    /* Test pop_front. */
    {
        list l;
        list_init(&l, sizeof(int));

        int vals[] = {10, 20, 30};
        for (int i = 0; i < 3; i++) {
            list_append(&l, &vals[i]);
        }

        int out;
        list_pop_front(&l, &out);
        assert(out == 10);
        assert(list_len(&l) == 2);

        list_pop_front(&l, &out);
        assert(out == 20);
        assert(list_len(&l) == 1);

        list_pop_front(&l, &out);
        assert(out == 30);
        assert(list_len(&l) == 0);

        list_free(&l);
    }

    /* Test with struct elements. */
    {
        typedef struct {
            int x;
            int y;
        } point;

        list l;
        list_init(&l, sizeof(point));

        point p1 = {1, 2};
        point p2 = {3, 4};
        point p3 = {5, 6};

        list_append(&l, &p1);
        list_append(&l, &p2);
        list_prepend(&l, &p3);

        assert(list_len(&l) == 3);

        point *pt = (point *)list_at(&l, 0);
        assert(pt->x == 5 && pt->y == 6);

        pt = (point *)list_at(&l, 1);
        assert(pt->x == 1 && pt->y == 2);

        pt = (point *)list_at(&l, 2);
        assert(pt->x == 3 && pt->y == 4);

        list_free(&l);
    }

    /* Test free resets. */
    {
        list l;
        list_init(&l, sizeof(int));

        int val = 99;
        list_append(&l, &val);
        assert(list_len(&l) == 1);

        list_free(&l);
        assert(list_len(&l) == 0);

        /* Can reuse after free. */
        val = 77;
        list_append(&l, &val);
        assert(list_len(&l) == 1);
        assert(*(int *)list_at(&l, 0) == 77);

        list_free(&l);
    }

    /* Test reverse. */
    {
        list l;
        list_init(&l, sizeof(int));

        int vals[] = {1, 2, 3, 4, 5};
        for (int i = 0; i < 5; i++) {
            list_append(&l, &vals[i]);
        }

        list_reverse(&l);
        assert(list_len(&l) == 5);
        assert(*(int *)list_at(&l, 0) == 5);
        assert(*(int *)list_at(&l, 1) == 4);
        assert(*(int *)list_at(&l, 2) == 3);
        assert(*(int *)list_at(&l, 3) == 2);
        assert(*(int *)list_at(&l, 4) == 1);

        list_free(&l);
    }

    /* Test find. */
    {
        list l;
        list_init(&l, sizeof(int));

        int vals[] = {10, 20, 30, 40, 50};
        for (int i = 0; i < 5; i++) {
            list_append(&l, &vals[i]);
        }

        int gt25(const void *elem) { return *(int *)elem > 25; }

        size_t idx = list_find(&l, gt25);
        assert(idx == 2);

        int even(const void *elem) { return *(int *)elem % 2 == 0; }

        idx = list_find(&l, even);
        assert(idx == 0);

        int gt100(const void *elem) { return *(int *)elem > 100; }

        idx = list_find(&l, gt100);
        assert(idx == (size_t)-1);

        list_free(&l);
    }

    /* Test clear. */
    {
        list l;
        list_init(&l, sizeof(int));

        int vals[] = {1, 2, 3, 4, 5};
        for (int i = 0; i < 5; i++) {
            list_append(&l, &vals[i]);
        }

        assert(list_len(&l) == 5);
        list_clear(&l);
        assert(list_len(&l) == 0);

        int val = 99;
        assert(list_append(&l, &val) == 0);
        assert(list_len(&l) == 1);
        assert(*(int *)list_at(&l, 0) == 99);

        list_free(&l);
    }

    /* Test index_of. */
    {
        list l;
        list_init(&l, sizeof(int));

        int vals[] = {10, 20, 30, 40, 50};
        for (int i = 0; i < 5; i++) {
            list_append(&l, &vals[i]);
        }

        int cmp_int(const void *a, const void *b) { return *(int *)a - *(int *)b; }

        int search = 30;
        size_t idx = list_index_of(&l, &search, cmp_int);
        assert(idx == 2);

        search = 10;
        idx = list_index_of(&l, &search, cmp_int);
        assert(idx == 0);

        search = 50;
        idx = list_index_of(&l, &search, cmp_int);
        assert(idx == 4);

        search = 99;
        idx = list_index_of(&l, &search, cmp_int);
        assert(idx == (size_t)-1);

        list_free(&l);
    }

    /* Test remove_at. */
    {
        list l;
        list_init(&l, sizeof(int));

        int vals[] = {10, 20, 30, 40, 50};
        for (int i = 0; i < 5; i++) {
            list_append(&l, &vals[i]);
        }

        int out;
        assert(list_remove_at(&l, 2, &out) == 0);
        assert(out == 30);
        assert(list_len(&l) == 4);
        assert(*(int *)list_at(&l, 0) == 10);
        assert(*(int *)list_at(&l, 1) == 20);
        assert(*(int *)list_at(&l, 2) == 40);
        assert(*(int *)list_at(&l, 3) == 50);

        assert(list_remove_at(&l, 0, &out) == 0);
        assert(out == 10);
        assert(list_len(&l) == 3);
        assert(*(int *)list_at(&l, 0) == 20);

        assert(list_remove_at(&l, 2, &out) == 0);
        assert(out == 50);
        assert(list_len(&l) == 2);
        assert(*(int *)list_at(&l, 0) == 20);
        assert(*(int *)list_at(&l, 1) == 40);

        assert(list_remove_at(&l, 5, &out) == -1);
        assert(list_len(&l) == 2);

        list_free(&l);
    }

    /* Test insert_at. */
    {
        list l;
        list_init(&l, sizeof(int));

        int vals[] = {10, 30, 50};
        for (int i = 0; i < 3; i++) {
            list_append(&l, &vals[i]);
        }

        /* Insert at middle position. */
        int val = 20;
        assert(list_insert_at(&l, 1, &val) == 0);
        assert(list_len(&l) == 4);
        assert(*(int *)list_at(&l, 0) == 10);
        assert(*(int *)list_at(&l, 1) == 20);
        assert(*(int *)list_at(&l, 2) == 30);
        assert(*(int *)list_at(&l, 3) == 50);

        /* Insert at beginning. */
        val = 5;
        assert(list_insert_at(&l, 0, &val) == 0);
        assert(list_len(&l) == 5);
        assert(*(int *)list_at(&l, 0) == 5);
        assert(*(int *)list_at(&l, 1) == 10);

        /* Insert at end. */
        val = 60;
        assert(list_insert_at(&l, 5, &val) == 0);
        assert(list_len(&l) == 6);
        assert(*(int *)list_at(&l, 5) == 60);

        /* Insert at invalid position. */
        val = 99;
        assert(list_insert_at(&l, 10, &val) == -1);
        assert(list_len(&l) == 6);

        list_free(&l);
    }

    printf("test_list: ok\n");
    return 0;
}
