#include "cstructs/stack.h"

#include <assert.h>
#include <stdio.h>

int main(void) {
    stack s;
    stack_init(&s, sizeof(int));
    assert(stack_len(&s) == 0);

    /* Push elements and verify top. */
    for (int i = 0; i < 50; i++) {
        assert(stack_push(&s, &i) == 0);
        assert(stack_len(&s) == (size_t)(i + 1));
        assert(*(int *)stack_top(&s) == i);
    }

    /* Pop all elements and verify LIFO order. */
    for (int i = 49; i >= 0; i--) {
        int val;
        assert(*(int *)stack_top(&s) == i);
        stack_pop(&s, &val);
        assert(val == i);
        assert(stack_len(&s) == (size_t)i);
    }
    assert(stack_len(&s) == 0);

    /* Test with larger elements (structs). */
    struct pair {
        int x;
        int y;
    } p;

    stack s2;
    stack_init(&s2, sizeof(struct pair));

    for (int i = 0; i < 20; i++) {
        p.x = i;
        p.y = i * 2;
        assert(stack_push(&s2, &p) == 0);
    }
    assert(stack_len(&s2) == 20);

    for (int i = 19; i >= 0; i--) {
        struct pair out;
        stack_pop(&s2, &out);
        assert(out.x == i);
        assert(out.y == i * 2);
    }

    stack_free(&s2);
    assert(stack_len(&s2) == 0);

    /* Test clear and reuse. */
    {
        stack s3;
        stack_init(&s3, sizeof(int));

        for (int i = 0; i < 30; i++) {
            assert(stack_push(&s3, &i) == 0);
        }
        assert(stack_len(&s3) == 30);
        size_t cap_before_clear = stack_capacity(&s3);
        stack_clear(&s3);
        assert(stack_len(&s3) == 0);
        assert(stack_capacity(&s3) == cap_before_clear);

        /* After clear, can reuse without reallocation. */
        for (int i = 0; i < 30; i++) {
            assert(stack_push(&s3, &i) == 0);
        }
        assert(stack_len(&s3) == 30);

        stack_free(&s3);
    }

    stack_free(&s);
    assert(stack_len(&s) == 0);

    /* Test reserve. */
    {
        stack s4;
        stack_init(&s4, sizeof(int));
        assert(stack_capacity(&s4) == 0);

        /* Reserve capacity before pushing. */
        assert(stack_reserve(&s4, 100) == 0);
        assert(stack_capacity(&s4) == 100);

        /* Push some elements without reallocation. */
        for (int i = 0; i < 50; i++) {
            assert(stack_push(&s4, &i) == 0);
        }
        assert(stack_len(&s4) == 50);
        assert(stack_capacity(&s4) == 100);

        /* Reserve less than current capacity is a no-op. */
        assert(stack_reserve(&s4, 50) == 0);
        assert(stack_capacity(&s4) == 100);

        /* Reserve more expands capacity. */
        assert(stack_reserve(&s4, 200) == 0);
        assert(stack_capacity(&s4) == 200);

        stack_free(&s4);
    }

    printf("test_stack: ok\n");
    return 0;
}
