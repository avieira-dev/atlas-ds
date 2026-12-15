/*
 * AtlasDS
 * Deque Tests
 *
 * Copyright (c) 2026 Alexandre Vieira
 * Licensed under the MIT License.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "atlas/deque.h"
#include "atlas/status.h"
#include "atlas/terminal.h"

static int test_create_destroy(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    if (deque != NULL) {
        return 1;
    }

    return 0;
}

static int test_create_invalid_type_size(void) {
    AtlasDeque *deque = atlas_deque_create(0);

    if (deque) {
        return 1;
    }

    return 0;
}

static int test_destroy_null(void) {
    AtlasDeque *deque = NULL;

    if (atlas_deque_destroy(&deque) != ATLAS_ERROR_NULL) {
        return 1;
    }

    if (atlas_deque_destroy(NULL) != ATLAS_ERROR_NULL) {
        return 1;
    }

    return 0;
}

static int test_push_front_empty(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int value = 1969;
    int out_value = 0;

    if (atlas_deque_push_front(deque, &value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != value) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_push_front_multiple(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first = 19;
    int second = 47;
    int third = 54;
    int out_value = 0;

    if (atlas_deque_push_front(deque, &first) != ATLAS_SUCCESS ||
        atlas_deque_push_front(deque, &second) != ATLAS_SUCCESS ||
        atlas_deque_push_front(deque, &third) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != third) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != first) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != third) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != second) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != first) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_push_front_null(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int value = 1941;

    if (atlas_deque_push_front(NULL, &value) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_front(deque, NULL) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_push_front_allocation_overflow(void) {
    AtlasDeque *deque = atlas_deque_create(SIZE_MAX);
    if (!deque) {
        return 1;
    }

    int value = 42;
    size_t deque_size = 99;
    bool is_empty = false;

    if (atlas_deque_push_front(deque, &value) != ATLAS_ERROR_OVERFLOW) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_size(deque, &deque_size) != ATLAS_SUCCESS ||
        deque_size != 0) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_empty(deque, &is_empty) != ATLAS_SUCCESS ||
        !is_empty) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_push_back_empty(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int value = 1969;
    int out_value = 0;

    if (atlas_deque_push_back(deque, &value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != value) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_push_back_multiple(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first = 19;
    int second = 47;
    int third = 54;
    int out_value = 0;

    if (atlas_deque_push_back(deque, &first) != ATLAS_SUCCESS ||
        atlas_deque_push_back(deque, &second) != ATLAS_SUCCESS ||
        atlas_deque_push_back(deque, &third) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != first) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != third) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != third) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != second) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != first) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_push_back_null(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int value = 1941;

    if (atlas_deque_push_back(NULL, &value) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_back(deque, NULL) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_push_back_allocation_overflow(void) {
    AtlasDeque *deque = atlas_deque_create(SIZE_MAX);
    if (!deque) {
        return 1;
    }

    int value = 42;
    size_t deque_size = 99;
    bool is_empty = false;

    if (atlas_deque_push_back(deque, &value) != ATLAS_ERROR_OVERFLOW) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_size(deque, &deque_size) != ATLAS_SUCCESS ||
        deque_size != 0) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_empty(deque, &is_empty) != ATLAS_SUCCESS ||
        !is_empty) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_push_alternating(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first = 10;
    int second = 20;
    int third = 30;
    int fourth = 40;
    int out_value = 0;

    if (atlas_deque_push_back(deque, &first) != ATLAS_SUCCESS ||
        atlas_deque_push_front(deque, &second) != ATLAS_SUCCESS ||
        atlas_deque_push_back(deque, &third) != ATLAS_SUCCESS ||
        atlas_deque_push_front(deque, &fourth) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != fourth) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != second) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != first) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != third) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_push_generic_struct(void) {
    typedef struct {
        int id;
        double weight;
        char category;
    } TestItem;

    AtlasDeque *deque = atlas_deque_create(sizeof(TestItem));
    if (!deque) {
        return 1;
    }

    TestItem first = { 10, 1.5, 'A' };
    TestItem second = { 20, 2.5, 'B' };
    TestItem out_value = { 0 };

    if (atlas_deque_push_back(deque, &first) != ATLAS_SUCCESS ||
        atlas_deque_push_front(deque, &second) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value.id != second.id ||
        out_value.weight != second.weight ||
        out_value.category != second.category) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value.id != first.id ||
        out_value.weight != first.weight ||
        out_value.category != first.category) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value.id != second.id ||
        out_value.weight != second.weight ||
        out_value.category != second.category) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value.id != first.id ||
        out_value.weight != first.weight ||
        out_value.category != first.category) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_pop_front_empty(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int out_value;

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_ERROR_EMPTY) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_pop_back_empty(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int out_value;

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_ERROR_EMPTY) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_pop_front_single(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int value = 42;
    int out_value = 0;

    if (atlas_deque_push_front(deque, &value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != value) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_ERROR_EMPTY) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_pop_back_single(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int value = 84;
    int out_value = 0;

    if (atlas_deque_push_back(deque, &value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != value) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_ERROR_EMPTY) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_pop_front_multiple(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first = 19;
    int second = 47;
    int third = 54;
    int out_value;

    if (atlas_deque_push_front(deque, &first) != ATLAS_SUCCESS ||
        atlas_deque_push_front(deque, &second) != ATLAS_SUCCESS ||
        atlas_deque_push_front(deque, &third) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != third) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != second) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != first) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_pop_back_multiple(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first = 19;
    int second = 47;
    int third = 54;
    int out_value;

    if (atlas_deque_push_back(deque, &first) != ATLAS_SUCCESS ||
        atlas_deque_push_back(deque, &second) != ATLAS_SUCCESS ||
        atlas_deque_push_back(deque, &third) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != third) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != second) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != first) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_pop_front_null(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int out_value;

    if (atlas_deque_pop_front(NULL, &out_value) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, NULL) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_pop_back_null(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int out_value;

    if (atlas_deque_pop_back(NULL, &out_value) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, NULL) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_operations_alternating(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first = 10;
    int second = 20;
    int third = 30;
    int fourth = 40;
    int out_value = 0;

    if (atlas_deque_push_back(deque, &first) != ATLAS_SUCCESS ||
        atlas_deque_push_front(deque, &second) != ATLAS_SUCCESS ||
        atlas_deque_push_back(deque, &third) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != second) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_front(deque, &fourth) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != third) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != fourth) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != first) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_ERROR_EMPTY) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_front_empty(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int out_value;

    if (atlas_deque_front(deque, &out_value) != ATLAS_ERROR_EMPTY) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_front_multiple(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first = 10;
    int second = 20;
    int third = 30;
    int out_value = 0;

    if (atlas_deque_push_back(deque, &first) != ATLAS_SUCCESS ||
        atlas_deque_push_back(deque, &second) != ATLAS_SUCCESS ||
        atlas_deque_push_back(deque, &third) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != first) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    // Verify that querying the front does not remove the element
    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != first) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_front_null(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int out_value;

    if (atlas_deque_front(NULL, &out_value) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_front(deque, NULL) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_back_empty(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int out_value;

    if (atlas_deque_back(deque, &out_value) != ATLAS_ERROR_EMPTY) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_back_multiple(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first = 10;
    int second = 20;
    int third = 30;
    int out_value = 0;

    if (atlas_deque_push_back(deque, &first) != ATLAS_SUCCESS ||
        atlas_deque_push_back(deque, &second) != ATLAS_SUCCESS ||
        atlas_deque_push_back(deque, &third) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != third) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    // Verify that querying the back does not remove the element
    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != third) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_back_null(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int out_value;

    if (atlas_deque_back(NULL, &out_value) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_back(deque, NULL) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_size_states(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first = 10;
    int second = 20;
    int out_value = 0;
    size_t deque_size = 99;

    // Empty deque
    if (atlas_deque_size(deque, &deque_size) != ATLAS_SUCCESS ||
        deque_size != 0) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_back(deque, &first) != ATLAS_SUCCESS ||
        atlas_deque_push_back(deque, &second) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    // Deque with multiple elements
    if (atlas_deque_size(deque, &deque_size) != ATLAS_SUCCESS ||
        deque_size != 2) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    // Deque after removing an element
    if (atlas_deque_size(deque, &deque_size) != ATLAS_SUCCESS ||
        deque_size != 1) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    // Deque after removing all elements
    if (atlas_deque_size(deque, &deque_size) != ATLAS_SUCCESS ||
        deque_size != 0) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_size_null(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    size_t deque_size;

    if (atlas_deque_size(NULL, &deque_size) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_size(deque, NULL) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_empty_states(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int value = 42;
    bool is_empty = false;

    // Newly created deque
    if (atlas_deque_empty(deque, &is_empty) != ATLAS_SUCCESS ||
        !is_empty) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_back(deque, &value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    // Deque containing an element
    if (atlas_deque_empty(deque, &is_empty) != ATLAS_SUCCESS ||
        is_empty) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    // Deque after removing its last element
    if (atlas_deque_empty(deque, &is_empty) != ATLAS_SUCCESS ||
        !is_empty) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_empty_null(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    bool is_empty;

    if (atlas_deque_empty(NULL, &is_empty) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_empty(deque, NULL) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_clear_empty(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    if (atlas_deque_clear(deque) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    size_t deque_size;
    bool is_empty;

    if (atlas_deque_size(deque, &deque_size) != ATLAS_SUCCESS ||
        deque_size != 0) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_empty(deque, &is_empty) != ATLAS_SUCCESS ||
        !is_empty) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_clear_single(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int value = 42;
    size_t deque_size;
    bool is_empty;

    if (atlas_deque_push_back(deque, &value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_clear(deque) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_size(deque, &deque_size) != ATLAS_SUCCESS ||
        deque_size != 0) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_empty(deque, &is_empty) != ATLAS_SUCCESS ||
        !is_empty) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_clear_multiple_and_reuse(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first = 10;
    int second = 20;
    int third = 30;
    int new_value = 40;
    int out_value = 0;
    size_t deque_size;
    bool is_empty;

    if (atlas_deque_push_back(deque, &first) != ATLAS_SUCCESS ||
        atlas_deque_push_back(deque, &second) != ATLAS_SUCCESS ||
        atlas_deque_push_back(deque, &third) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_clear(deque) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    // Verify that all elements were removed
    if (atlas_deque_size(deque, &deque_size) != ATLAS_SUCCESS ||
        deque_size != 0) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_empty(deque, &is_empty) != ATLAS_SUCCESS ||
        !is_empty) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    // Verify that the cleared deque can be reused
    if (atlas_deque_push_back(deque, &new_value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_front(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != new_value) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS ||
        out_value != new_value) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    // Clearing an already empty deque must also succeed
    if (atlas_deque_clear(deque) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_clear_null(void) {
    if (atlas_deque_clear(NULL) != ATLAS_ERROR_NULL) {
        return 1;
    }

    return 0;
}

// ======================================================
// Main
// ======================================================

#define RUN_TEST(test_function, description)                     \
    do {                                                          \
        if (test_function()) {                                    \
            printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " %s\n", \
                   description);                                 \
            return 1;                                             \
        }                                                         \
        printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " %s\n",   \
               description);                                     \
    } while (0)

int main(void) {
    printf("\n" COLOR_BOLD_BLUE "╭────────────────────────────────────────────────────────╮" COLOR_RESET "\n");
    printf(COLOR_BOLD_BLUE "│" COLOR_RESET "                 AtlasDS - Deque Tests                  " COLOR_BOLD_BLUE "│" COLOR_RESET "\n");
    printf(COLOR_BOLD_BLUE "╰────────────────────────────────────────────────────────╯" COLOR_RESET "\n\n");

    printf(COLOR_YELLOW "ℹ " COLOR_RESET "Starting AtlasDS deque tests...\n\n");

    // ======================================================
    // Lifecycle
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Lifecycle" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_create_destroy, "Create/Destroy operation");
    RUN_TEST(test_create_invalid_type_size, "Type size validation");
    RUN_TEST(test_destroy_null, "NULL destroy validation");

    printf("\n");

    // ======================================================
    // Insertion
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Insertion" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_push_front_empty, "Push front into empty deque");
    RUN_TEST(test_push_front_multiple, "Push front multiple elements");
    RUN_TEST(test_push_front_null, "NULL push front validation");
    RUN_TEST(test_push_front_allocation_overflow, "Push front allocation size overflow");
    RUN_TEST(test_push_back_empty, "Push back into empty deque");
    RUN_TEST(test_push_back_multiple, "Push back multiple elements");
    RUN_TEST(test_push_back_null, "NULL push back validation");
    RUN_TEST(test_push_back_allocation_overflow, "Push back allocation size overflow");
    RUN_TEST(test_push_alternating, "Alternating insertion operations");
    RUN_TEST(test_push_generic_struct, "Generic struct storage and retrieval");

    printf("\n");

    // ======================================================
    // Removal
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Removal" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_pop_front_empty, "Pop front from empty deque");
    RUN_TEST(test_pop_back_empty, "Pop back from empty deque");
    RUN_TEST(test_pop_front_single, "Pop front single element");
    RUN_TEST(test_pop_back_single, "Pop back single element");
    RUN_TEST(test_pop_front_multiple, "Pop front multiple elements");
    RUN_TEST(test_pop_back_multiple, "Pop back multiple elements");
    RUN_TEST(test_pop_front_null, "NULL pop front validation");
    RUN_TEST(test_pop_back_null, "NULL pop back validation");
    RUN_TEST(test_operations_alternating, "Alternating insertion and removal operations");

    printf("\n");

    // ======================================================
    // Query
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Query" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_front_empty, "Front query on empty deque");
    RUN_TEST(test_front_multiple, "Front query multiple elements");
    RUN_TEST(test_front_null, "NULL front query validation");
    RUN_TEST(test_back_empty, "Back query on empty deque");
    RUN_TEST(test_back_multiple, "Back query multiple elements");
    RUN_TEST(test_back_null, "NULL back query validation");
    RUN_TEST(test_size_states, "Deque size across different states");
    RUN_TEST(test_size_null, "NULL size validation");
    RUN_TEST(test_empty_states, "Empty state across different states");
    RUN_TEST(test_empty_null, "NULL empty validation");

    printf("\n");

    // ======================================================
    // Clear
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Clear" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_clear_empty, "Clear empty deque");
    RUN_TEST(test_clear_single, "Clear single element");
    RUN_TEST(test_clear_multiple_and_reuse, "Clear multiple elements and reuse deque");
    RUN_TEST(test_clear_null, "NULL clear validation");

    printf("\n");

    printf(COLOR_BOLD_CYAN "════════════════════════════════════════════════════════\n" COLOR_RESET "\n");
    printf(COLOR_BOLD_GREEN " ✔ SUCCESS:" COLOR_RESET " All tests were completed successfully.\n\n");

    return 0;
}

#undef RUN_TEST