/*
 * AtlasDS
 * Dynamic Array Tests
 *
 * Copyright (c) 2026 Alexandre Vieira
 * Licensed under the MIT License.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "atlas/array.h"
#include "atlas/status.h"
#include "atlas/terminal.h"

static int test_create_destroy(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    atlas_array_destroy(&arr);

    if (arr != NULL) {
        return 1;
    }

    return 0;
}

static int test_create_overflow(void) {
    size_t max_capacity = SIZE_MAX / sizeof(int);

    if (max_capacity == SIZE_MAX) {
        return 0;
    }

    AtlasArray *arr = atlas_array_create(max_capacity + 1);
    if (arr != NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    return 0;
}

static int test_initial_state(void) {
    size_t initial_capacity = 3;
    AtlasArray *arr = atlas_array_create(initial_capacity);
    if (!arr) {
        return 1;
    }

    if (atlas_array_size(arr) != 0) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_capacity(arr) != initial_capacity) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_destroy_null(void) {
    AtlasArray *arr = NULL;

    atlas_array_destroy(NULL);
    atlas_array_destroy(&arr);

    return 0;
}

static int test_push_and_resize(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    int values[] = {5, 10, 15, 20};
    size_t total = sizeof(values) / sizeof(values[0]);

    for (size_t i = 0; i < total; i++) {
        if (atlas_array_push(arr, values[i]) != ATLAS_SUCCESS) {
            atlas_array_destroy(&arr);
            return 1;
        }
    }

    if (atlas_array_size(arr) != total) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_capacity(arr) != 6) {
        atlas_array_destroy(&arr);
        return 1;
    }

    for (size_t i = 0; i < total; i++) {
        int value = 0;
        if (atlas_array_get(arr, i, &value) != ATLAS_SUCCESS || value != values[i]) {
            atlas_array_destroy(&arr);
            return 1;
        }
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_insert_middle(void) {
    AtlasArray *arr = atlas_array_create(4);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 20);
    atlas_array_push(arr, 30);
    atlas_array_push(arr, 40);

    if (atlas_array_insert(arr, 2, 99) != ATLAS_SUCCESS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    int expected[] = {10, 20, 99, 30, 40};
    for (size_t i = 0; i < 5; i++) {
        int value = 0;
        if (atlas_array_get(arr, i, &value) != ATLAS_SUCCESS || value != expected[i]) {
            atlas_array_destroy(&arr);
            return 1;
        }
    }

    if (atlas_array_size(arr) != 5) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_insert_begin(void) {
    AtlasArray *arr = atlas_array_create(4);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 20);
    atlas_array_push(arr, 30);

    if (atlas_array_insert(arr, 0, 99) != ATLAS_SUCCESS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    int expected[] = {99, 10, 20, 30};
    for (size_t i = 0; i < 4; i++) {
        int value = 0;
        if (atlas_array_get(arr, i, &value) != ATLAS_SUCCESS || value != expected[i]) {
            atlas_array_destroy(&arr);
            return 1;
        }
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_insert_end(void) {
    AtlasArray *arr = atlas_array_create(4);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 20);
    atlas_array_push(arr, 30);

    if (atlas_array_insert(arr, atlas_array_size(arr), 99) != ATLAS_SUCCESS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    int expected[] = {10, 20, 30, 99};
    for (size_t i = 0; i < 4; i++) {
        int value = 0;
        if (atlas_array_get(arr, i, &value) != ATLAS_SUCCESS || value != expected[i]) {
            atlas_array_destroy(&arr);
            return 1;
        }
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_insertion_validation(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    if (atlas_array_push(NULL, 10) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_insert(NULL, 0, 10) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_insert(arr, 999, 10) != ATLAS_ERROR_BOUNDS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_erase_middle(void) {
    AtlasArray *arr = atlas_array_create(5);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 20);
    atlas_array_push(arr, 30);
    atlas_array_push(arr, 40);
    atlas_array_push(arr, 50);

    if (atlas_array_erase(arr, 2) != ATLAS_SUCCESS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    int expected[] = {10, 20, 40, 50};
    for (size_t i = 0; i < 4; i++) {
        int value = 0;
        if (atlas_array_get(arr, i, &value) != ATLAS_SUCCESS || value != expected[i]) {
            atlas_array_destroy(&arr);
            return 1;
        }
    }

    if (atlas_array_size(arr) != 4) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_erase_begin(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 20);
    atlas_array_push(arr, 30);

    if (atlas_array_erase(arr, 0) != ATLAS_SUCCESS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    int expected[] = {20, 30};
    for (size_t i = 0; i < 2; i++) {
        int value = 0;
        if (atlas_array_get(arr, i, &value) != ATLAS_SUCCESS || value != expected[i]) {
            atlas_array_destroy(&arr);
            return 1;
        }
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_erase_end(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 20);
    atlas_array_push(arr, 30);

    if (atlas_array_erase(arr, 2) != ATLAS_SUCCESS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    int expected[] = {10, 20};
    for (size_t i = 0; i < 2; i++) {
        int value = 0;
        if (atlas_array_get(arr, i, &value) != ATLAS_SUCCESS || value != expected[i]) {
            atlas_array_destroy(&arr);
            return 1;
        }
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_erase_single(void) {
    AtlasArray *arr = atlas_array_create(1);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);

    if (atlas_array_erase(arr, 0) != ATLAS_SUCCESS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_size(arr) != 0) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_erase_validation(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);

    if (atlas_array_erase(NULL, 0) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_erase(arr, 999) != ATLAS_ERROR_BOUNDS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_pop(void) {
    AtlasArray *arr = atlas_array_create(2);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 99);

    int removed = 0;
    if (atlas_array_pop(arr, &removed) != ATLAS_SUCCESS || removed != 99) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_size(arr) != 1) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_pop_validation(void) {
    AtlasArray *arr = atlas_array_create(2);
    if (!arr) {
        return 1;
    }

    int dummy = 0;

    if (atlas_array_pop(NULL, &dummy) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_pop(arr, NULL) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_pop(arr, &dummy) != ATLAS_ERROR_EMPTY) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_get_elements(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    int values[] = {5, 10, 15};
    for (size_t i = 0; i < 3; i++) {
        atlas_array_push(arr, values[i]);
    }

    for (size_t i = 0; i < 3; i++) {
        int value = 0;
        if (atlas_array_get(arr, i, &value) != ATLAS_SUCCESS || value != values[i]) {
            atlas_array_destroy(&arr);
            return 1;
        }
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_get_validation(void) {
    AtlasArray *arr = atlas_array_create(2);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);

    int value = 0;
    if (atlas_array_get(arr, 999, &value) != ATLAS_ERROR_BOUNDS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_get(NULL, 0, &value) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_get(arr, 0, NULL) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_front_back(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 20);
    atlas_array_push(arr, 30);

    int front = 0;
    int back = 0;

    if (atlas_array_front(arr, &front) != ATLAS_SUCCESS || front != 10) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_back(arr, &back) != ATLAS_SUCCESS || back != 30) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_front_back_validation(void) {
    AtlasArray *arr = atlas_array_create(2);
    if (!arr) {
        return 1;
    }

    int dummy = 0;

    if (atlas_array_front(NULL, &dummy) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_front(arr, NULL) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_front(arr, &dummy) != ATLAS_ERROR_EMPTY) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_back(NULL, &dummy) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_back(arr, NULL) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_back(arr, &dummy) != ATLAS_ERROR_EMPTY) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_find_existing(void) {
    AtlasArray *arr = atlas_array_create(5);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 20);
    atlas_array_push(arr, 30);
    atlas_array_push(arr, 20);

    size_t index = 999;
    if (atlas_array_find(arr, &index, 20) != ATLAS_SUCCESS || index != 1) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_find_missing(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 20);

    size_t index = 777;
    if (atlas_array_find(arr, &index, 99) != ATLAS_ERROR_NOT_FOUND) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (index != 777) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_find_validation(void) {
    AtlasArray *arr = atlas_array_create(2);
    if (!arr) {
        return 1;
    }

    size_t index = 0;

    if (atlas_array_find(NULL, &index, 10) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_find(arr, NULL, 10) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_contains_existing(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 20);

    bool contains = false;
    if (atlas_array_contains(arr, &contains, 20) != ATLAS_SUCCESS || !contains) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_contains_missing(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 20);

    bool contains = true;
    if (atlas_array_contains(arr, &contains, 99) != ATLAS_SUCCESS || contains) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_contains_validation(void) {
    AtlasArray *arr = atlas_array_create(2);
    if (!arr) {
        return 1;
    }

    bool dummy = false;

    if (atlas_array_contains(NULL, &dummy, 10) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_contains(arr, NULL, 10) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_reserve(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    size_t requested = atlas_array_capacity(arr) + 10;
    if (atlas_array_reserve(arr, requested) != ATLAS_SUCCESS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_capacity(arr) != requested) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_reserve_idempotent(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    size_t requested = atlas_array_capacity(arr) + 10;
    atlas_array_reserve(arr, requested);

    if (atlas_array_reserve(arr, requested - 5) != ATLAS_SUCCESS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_capacity(arr) != requested) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_reserve_overflow(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    size_t max_capacity = SIZE_MAX / sizeof(int);
    if (max_capacity == SIZE_MAX) {
        atlas_array_destroy(&arr);
        return 0;
    }

    size_t original_capacity = atlas_array_capacity(arr);
    size_t requested_capacity = max_capacity + 1;

    if (atlas_array_reserve(arr, requested_capacity) != ATLAS_ERROR_OVERFLOW) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_capacity(arr) != original_capacity) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_reserve_validation(void) {
    if (atlas_array_reserve(NULL, 100) != ATLAS_ERROR_NULL) {
        return 1;
    }

    return 0;
}

static int test_shrink_to_fit(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 20);
    atlas_array_push(arr, 30);
    atlas_array_push(arr, 40);

    if (atlas_array_shrink_to_fit(arr) != ATLAS_SUCCESS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_capacity(arr) != atlas_array_size(arr)) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_shrink_to_fit_idempotent(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_shrink_to_fit(arr);

    size_t capacity_before = atlas_array_capacity(arr);
    if (atlas_array_shrink_to_fit(arr) != ATLAS_SUCCESS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_capacity(arr) != capacity_before) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_shrink_to_fit_validation(void) {
    if (atlas_array_shrink_to_fit(NULL) != ATLAS_ERROR_NULL) {
        return 1;
    }

    return 0;
}

static int test_swap(void) {
    AtlasArray *arr = atlas_array_create(4);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 20);
    atlas_array_push(arr, 30);
    atlas_array_push(arr, 40);

    if (atlas_array_swap(arr, 0, 3) != ATLAS_SUCCESS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    int value = 0;
    atlas_array_get(arr, 0, &value);
    if (value != 40) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_get(arr, 3, &value);
    if (value != 10) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_swap_idempotent(void) {
    AtlasArray *arr = atlas_array_create(4);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 20);

    size_t size_before = atlas_array_size(arr);
    size_t capacity_before = atlas_array_capacity(arr);

    if (atlas_array_swap(arr, 1, 1) != ATLAS_SUCCESS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_size(arr) != size_before || atlas_array_capacity(arr) != capacity_before) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_swap_validation(void) {
    AtlasArray *arr = atlas_array_create(2);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);

    if (atlas_array_swap(NULL, 0, 1) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_swap(arr, 999, 0) != ATLAS_ERROR_BOUNDS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_copy(void) {
    AtlasArray *src = atlas_array_create(4);
    AtlasArray *dest = atlas_array_create(1);
    if (!src || !dest) {
        atlas_array_destroy(&src);
        atlas_array_destroy(&dest);
        return 1;
    }

    atlas_array_push(src, 10);
    atlas_array_push(src, 20);
    atlas_array_push(src, 30);
    atlas_array_push(src, 40);

    if (atlas_array_copy(src, dest) != ATLAS_SUCCESS) {
        atlas_array_destroy(&src);
        atlas_array_destroy(&dest);
        return 1;
    }

    if (atlas_array_size(dest) != 4) {
        atlas_array_destroy(&src);
        atlas_array_destroy(&dest);
        return 1;
    }

    for (size_t i = 0; i < 4; i++) {
        int src_value = 0;
        int dest_value = 0;
        atlas_array_get(src, i, &src_value);
        atlas_array_get(dest, i, &dest_value);
        if (src_value != dest_value) {
            atlas_array_destroy(&src);
            atlas_array_destroy(&dest);
            return 1;
        }
    }

    atlas_array_destroy(&src);
    atlas_array_destroy(&dest);
    return 0;
}

static int test_copy_preserves_source(void) {
    AtlasArray *src = atlas_array_create(2);
    AtlasArray *dest = atlas_array_create(1);
    if (!src || !dest) {
        atlas_array_destroy(&src);
        atlas_array_destroy(&dest);
        return 1;
    }

    atlas_array_push(src, 10);
    atlas_array_copy(src, dest);
    atlas_array_set(dest, 0, 999);

    int original = 0;
    atlas_array_get(src, 0, &original);
    if (original != 10) {
        atlas_array_destroy(&src);
        atlas_array_destroy(&dest);
        return 1;
    }

    atlas_array_destroy(&src);
    atlas_array_destroy(&dest);
    return 0;
}

static int test_copy_from_empty(void) {
    AtlasArray *empty_src = atlas_array_create(2);
    AtlasArray *dest = atlas_array_create(3);
    if (!empty_src || !dest) {
        atlas_array_destroy(&empty_src);
        atlas_array_destroy(&dest);
        return 1;
    }

    atlas_array_push(dest, 1);
    atlas_array_push(dest, 2);

    if (atlas_array_copy(empty_src, dest) != ATLAS_SUCCESS) {
        atlas_array_destroy(&empty_src);
        atlas_array_destroy(&dest);
        return 1;
    }

    if (atlas_array_size(dest) != 0) {
        atlas_array_destroy(&empty_src);
        atlas_array_destroy(&dest);
        return 1;
    }

    atlas_array_destroy(&empty_src);
    atlas_array_destroy(&dest);
    return 0;
}

static int test_copy_validation(void) {
    AtlasArray *arr = atlas_array_create(2);
    if (!arr) {
        return 1;
    }

    if (atlas_array_copy(NULL, arr) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_copy(arr, NULL) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_copy(arr, arr) != ATLAS_ERROR_INVALID_ARGUMENT) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_clone(void) {
    AtlasArray *src = atlas_array_create(6);
    if (!src) {
        return 1;
    }

    atlas_array_push(src, 10);
    atlas_array_push(src, 20);
    atlas_array_push(src, 30);
    atlas_array_push(src, 40);

    AtlasArray *clone = atlas_array_clone(src);
    if (!clone) {
        atlas_array_destroy(&src);
        return 1;
    }

    if (atlas_array_size(clone) != 4 || atlas_array_capacity(clone) != 6) {
        atlas_array_destroy(&clone);
        atlas_array_destroy(&src);
        return 1;
    }

    atlas_array_destroy(&clone);
    atlas_array_destroy(&src);
    return 0;
}

static int test_clone_empty(void) {
    AtlasArray *src = atlas_array_create(3);
    if (!src) {
        return 1;
    }

    AtlasArray *clone = atlas_array_clone(src);
    if (!clone) {
        atlas_array_destroy(&src);
        return 1;
    }

    if (atlas_array_size(clone) != 0 || atlas_array_capacity(clone) != 3) {
        atlas_array_destroy(&clone);
        atlas_array_destroy(&src);
        return 1;
    }

    atlas_array_destroy(&clone);
    atlas_array_destroy(&src);
    return 0;
}

static int test_clone_null(void) {
    if (atlas_array_clone(NULL) != NULL) {
        return 1;
    }

    return 0;
}

static int test_set(void) {
    AtlasArray *arr = atlas_array_create(3);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);

    if (atlas_array_set(arr, 0, 25) != ATLAS_SUCCESS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    int value = 0;
    if (atlas_array_get(arr, 0, &value) != ATLAS_SUCCESS || value != 25) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_set_validation(void) {
    AtlasArray *arr = atlas_array_create(2);
    if (!arr) {
        return 1;
    }

    if (atlas_array_set(NULL, 0, 123) != ATLAS_ERROR_NULL) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_set(arr, atlas_array_size(arr), 123) != ATLAS_ERROR_BOUNDS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_clear(void) {
    AtlasArray *arr = atlas_array_create(4);
    if (!arr) {
        return 1;
    }

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 20);

    size_t capacity_before = atlas_array_capacity(arr);
    if (atlas_array_clear(arr) != ATLAS_SUCCESS) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_size(arr) != 0) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (atlas_array_capacity(arr) != capacity_before) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
    return 0;
}

static int test_clear_validation(void) {
    if (atlas_array_clear(NULL) != ATLAS_ERROR_NULL) {
        return 1;
    }

    return 0;
}

static int test_empty_state(void) {
    AtlasArray *arr = atlas_array_create(2);
    if (!arr) {
        return 1;
    }

    bool is_empty = false;
    if (atlas_array_empty(arr, &is_empty) != ATLAS_SUCCESS || !is_empty) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_push(arr, 99);

    if (atlas_array_empty(arr, &is_empty) != ATLAS_SUCCESS || is_empty) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_destroy(&arr);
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
    printf(COLOR_BOLD_BLUE "│" COLOR_RESET "            AtlasDS - Dynamic Array Tests               " COLOR_BOLD_BLUE "│" COLOR_RESET "\n");
    printf(COLOR_BOLD_BLUE "╰────────────────────────────────────────────────────────╯" COLOR_RESET "\n\n");

    printf(COLOR_YELLOW "ℹ " COLOR_RESET "Starting AtlasDS dynamic array tests...\n\n");

    // ======================================================
    // Lifecycle
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Lifecycle" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_create_destroy, "Create/Destroy operation");
    RUN_TEST(test_create_overflow, "Create capacity overflow validation");
    RUN_TEST(test_initial_state, "Initial size/capacity validation");
    RUN_TEST(test_destroy_null, "NULL destroy validation");

    printf("\n");

    // ======================================================
    // Insertion
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Insertion" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_push_and_resize, "Push and automatic resize");
    RUN_TEST(test_insert_middle, "Insert in middle");
    RUN_TEST(test_insert_begin, "Insert at beginning");
    RUN_TEST(test_insert_end, "Insert at end");
    RUN_TEST(test_insertion_validation, "NULL/bounds insertion validation");

    printf("\n");

    // ======================================================
    // Removal
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Removal" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_erase_middle, "Erase in middle");
    RUN_TEST(test_erase_begin, "Erase at beginning");
    RUN_TEST(test_erase_end, "Erase at end");
    RUN_TEST(test_erase_single, "Erase single element");
    RUN_TEST(test_erase_validation, "NULL/bounds erase validation");
    RUN_TEST(test_pop, "Pop last element");
    RUN_TEST(test_pop_validation, "NULL/empty pop validation");

    printf("\n");

    // ======================================================
    // Access
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Access" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_get_elements, "Element retrieval");
    RUN_TEST(test_get_validation, "NULL get validation");
    RUN_TEST(test_front_back, "Front/Back element retrieval");
    RUN_TEST(test_front_back_validation, "NULL/empty Front/Back validation");

    printf("\n");

    // ======================================================
    // Search
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Search" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_find_existing, "Find existing value");
    RUN_TEST(test_find_missing, "Find missing value");
    RUN_TEST(test_find_validation, "NULL find validation");
    RUN_TEST(test_contains_existing, "Contains existing value");
    RUN_TEST(test_contains_missing, "Contains missing value");
    RUN_TEST(test_contains_validation, "NULL contains validation");

    printf("\n");

    // ======================================================
    // Capacity
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Capacity" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_reserve, "Reserve expands capacity");
    RUN_TEST(test_reserve_idempotent, "Downward reserve ignored");
    RUN_TEST(test_reserve_overflow, "Reserve capacity overflow validation");
    RUN_TEST(test_reserve_validation, "NULL reserve validation");
    RUN_TEST(test_shrink_to_fit, "Shrink to fit");
    RUN_TEST(test_shrink_to_fit_idempotent, "Shrink to fit idempotency");
    RUN_TEST(test_shrink_to_fit_validation, "NULL shrink_to_fit validation");

    printf("\n");

    // ======================================================
    // Utility
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Utility" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_swap, "Element exchange");
    RUN_TEST(test_swap_idempotent, "Swap idempotency");
    RUN_TEST(test_swap_validation, "NULL/bounds swap validation");
    RUN_TEST(test_copy, "Array copy");
    RUN_TEST(test_copy_preserves_source, "Source array preserved after copy");
    RUN_TEST(test_copy_from_empty, "Copy from empty source");
    RUN_TEST(test_copy_validation, "NULL/self copy validation");
    RUN_TEST(test_clone, "Clone array");
    RUN_TEST(test_clone_empty, "Clone empty array");
    RUN_TEST(test_clone_null, "NULL clone validation");
    RUN_TEST(test_set, "Set element at index");
    RUN_TEST(test_set_validation, "NULL/bounds set validation");

    printf("\n");

    // ======================================================
    // Clear & Empty
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Clear & Empty" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_clear, "Clear without truncating capacity");
    RUN_TEST(test_clear_validation, "NULL clear validation");
    RUN_TEST(test_empty_state, "Empty state detection");

    printf("\n");

    printf(COLOR_BOLD_CYAN "════════════════════════════════════════════════════════\n" COLOR_RESET "\n");
    printf(COLOR_BOLD_GREEN " ✔ SUCCESS:" COLOR_RESET " All tests were completed successfully.\n\n");

    return 0;
}

#undef RUN_TEST