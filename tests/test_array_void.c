/*
 * AtlasDS
 * Generic Dynamic Array Tests
 *
 * Copyright (c) 2026 Alexandre Vieira
 * Licensed under the MIT License.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "atlas/array_void.h"
#include "atlas/status.h"
#include "atlas/terminal.h"

static int compare_int(const void *a, const void *b) {
    int value_a = *(const int *)a;
    int value_b = *(const int *)b;

    return value_a == value_b ? 0 : 1;
}

static int test_create_destroy(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 3);
    if (!array) {
        return 1;
    }

    if (atlas_array_void_destroy(&array) != ATLAS_SUCCESS) {
        return 1;
    }

    if (array != NULL) {
        return 1;
    }

    return 0;
}

static int test_create_invalid_type_size(void) {
    AtlasArrayVoid *array = atlas_array_void_create(0, 0);

    return array == NULL ? 0 : 1;
}

static int test_create_capacity_overflow(void) {
    size_t max_capacity = SIZE_MAX / sizeof(int);

    if (max_capacity == SIZE_MAX) {
        return 0;
    }

    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), max_capacity + 1);

    return array == NULL ? 0 : 1;
}

static int test_destroy_null(void) {
    if (atlas_array_void_destroy(NULL) != ATLAS_ERROR_NULL) {
        return 1;
    }

    AtlasArrayVoid *array = NULL;

    if (atlas_array_void_destroy(&array) != ATLAS_ERROR_NULL) {
        return 1;
    }

    return 0;
}

static int test_push_pop_int(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    value = 20;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    int out = 0;

    if (atlas_array_void_pop(array, &out) != ATLAS_SUCCESS || out != 20) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_pop(array, &out) != ATLAS_SUCCESS || out != 10) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_push_pop_double(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(double), 1);
    if (!array) {
        return 1;
    }

    double value = 3.14;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    double out = 0.0;

    if (atlas_array_void_pop(array, &out) != ATLAS_SUCCESS || out != value) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_push_null(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(NULL, &value) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_push(array, NULL) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_insert(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 2);
    if (!array) {
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    value = 30;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    value = 20;

    if (atlas_array_void_insert(array, 1, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    int out = 0;

    if (atlas_array_void_get(array, 0, &out) != ATLAS_SUCCESS || out != 10) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_get(array, 1, &out) != ATLAS_SUCCESS || out != 20) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_get(array, 2, &out) != ATLAS_SUCCESS || out != 30) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    size_t size = 0;

    if (atlas_array_void_size(array, &size) != ATLAS_SUCCESS || size != 3) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_insert_invalid(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 2);
    if (!array) {
        return 1;
    }

    int value = 10;

    if (atlas_array_void_insert(NULL, 0, &value) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_insert(array, 0, NULL) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_insert(array, 1, &value) != ATLAS_ERROR_BOUNDS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_pop_empty(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    int out = 0;

    if (atlas_array_void_pop(array, &out) != ATLAS_ERROR_EMPTY) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_pop_null(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    int out = 0;

    if (atlas_array_void_pop(NULL, &out) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_pop(array, NULL) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_erase(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 3);
    if (!array) {
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    value = 20;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    value = 30;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_erase(array, 1) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    int out = 0;

    if (atlas_array_void_get(array, 0, &out) != ATLAS_SUCCESS || out != 10) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_get(array, 1, &out) != ATLAS_SUCCESS || out != 30) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    size_t size = 0;

    if (atlas_array_void_size(array, &size) != ATLAS_SUCCESS || size != 2) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_erase_invalid(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 2);
    if (!array) {
        return 1;
    }

    if (atlas_array_void_erase(NULL, 0) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_erase(array, 0) != ATLAS_ERROR_BOUNDS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_erase(array, 1) != ATLAS_ERROR_BOUNDS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_get_set_int(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    value = 20;

    if (atlas_array_void_set(array, 0, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    int out = 0;

    if (atlas_array_void_get(array, 0, &out) != ATLAS_SUCCESS || out != 20) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_get_invalid(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    int out = 0;

    if (atlas_array_void_get(NULL, 0, &out) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_get(array, 0, NULL) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_get(array, 0, &out) != ATLAS_ERROR_BOUNDS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_get(array, 1, &out) != ATLAS_ERROR_BOUNDS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_set_invalid(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    int value = 20;

    if (atlas_array_void_set(NULL, 0, &value) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_set(array, 0, NULL) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_set(array, 0, &value) != ATLAS_ERROR_BOUNDS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    int original = 10;

    if (atlas_array_void_push(array, &original) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_set(array, 1, &value) != ATLAS_ERROR_BOUNDS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_front_back(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    value = 20;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    int front = 0;
    int back = 0;

    if (atlas_array_void_front(array, &front) != ATLAS_SUCCESS || front != 10) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_back(array, &back) != ATLAS_SUCCESS || back != 20) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_front_back_empty(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    int value = 0;

    if (atlas_array_void_front(array, &value) != ATLAS_ERROR_EMPTY) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_back(array, &value) != ATLAS_ERROR_EMPTY) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_front_back_null(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    int value = 0;

    if (atlas_array_void_front(NULL, &value) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_front(array, NULL) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_back(NULL, &value) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_back(array, NULL) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_find(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 3);
    if (!array) {
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    value = 20;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    value = 30;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    size_t index = 0;
    int target = 20;

    if (!atlas_array_void_find(array, &index, &target, compare_int) || index != 1) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    target = 99;

    if (atlas_array_void_find(array, &index, &target, compare_int)) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_find_invalid(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    int value = 10;
    size_t index = 0;

    if (atlas_array_void_find(NULL, &index, &value, compare_int)) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_find(array, NULL, &value, compare_int)) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_find(array, &index, NULL, compare_int)) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_find(array, &index, &value, NULL)) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_contains(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 2);
    if (!array) {
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    value = 20;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    int target = 20;

    if (!atlas_array_void_contains(array, &target, compare_int)) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    target = 50;

    if (atlas_array_void_contains(array, &target, compare_int)) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_contains_invalid(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    int value = 10;

    if (atlas_array_void_contains(NULL, &value, compare_int)) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_contains(array, NULL, compare_int)) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_contains(array, &value, NULL)) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_reserve(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    if (atlas_array_void_reserve(array, 10) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    size_t capacity = 0;

    if (atlas_array_void_capacity(array, &capacity) != ATLAS_SUCCESS || capacity != 10) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_reserve_invalid(void) {
    if (atlas_array_void_reserve(NULL, 10) != ATLAS_ERROR_NULL) {
        return 1;
    }

    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 5);
    if (!array) {
        return 1;
    }

    if (atlas_array_void_reserve(array, 3) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    size_t capacity = 0;

    if (atlas_array_void_capacity(array, &capacity) != ATLAS_SUCCESS || capacity != 5) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_reserve_capacity_overflow(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    size_t max_capacity = SIZE_MAX / sizeof(int);

    if (max_capacity == SIZE_MAX) {
        atlas_array_void_destroy(&array);
        return 0;
    }

    size_t original_capacity = 0;

    if (atlas_array_void_capacity(array, &original_capacity) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_reserve(array, max_capacity + 1) != ATLAS_ERROR_OVERFLOW) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    size_t capacity = 0;

    if (atlas_array_void_capacity(array, &capacity) != ATLAS_SUCCESS ||
        capacity != original_capacity) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_shrink_to_fit(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 10);
    if (!array) {
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    value = 20;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_shrink_to_fit(array) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    size_t capacity = 0;

    if (atlas_array_void_capacity(array, &capacity) != ATLAS_SUCCESS || capacity != 2) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_shrink_to_fit_invalid(void) {
    if (atlas_array_void_shrink_to_fit(NULL) != ATLAS_ERROR_NULL) {
        return 1;
    }

    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 10);
    if (!array) {
        return 1;
    }

    if (atlas_array_void_shrink_to_fit(array) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    size_t capacity = 0;

    if (atlas_array_void_capacity(array, &capacity) != ATLAS_SUCCESS || capacity != 1) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_swap(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 3);
    if (!array) {
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    value = 20;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    value = 30;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_swap(array, 0, 2) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    int out = 0;

    if (atlas_array_void_get(array, 0, &out) != ATLAS_SUCCESS || out != 30) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_get(array, 1, &out) != ATLAS_SUCCESS || out != 20) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_get(array, 2, &out) != ATLAS_SUCCESS || out != 10) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_swap_invalid(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 2);
    if (!array) {
        return 1;
    }

    if (atlas_array_void_swap(NULL, 0, 0) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_swap(array, 0, 1) != ATLAS_ERROR_BOUNDS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_swap(array, 1, 0) != ATLAS_ERROR_BOUNDS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_swap(array, 1, 1) != ATLAS_ERROR_BOUNDS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_swap(array, 0, 0) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_copy(void) {
    AtlasArrayVoid *src = atlas_array_void_create(sizeof(int), 2);
    AtlasArrayVoid *dest = atlas_array_void_create(sizeof(int), 1);

    if (!src || !dest) {
        atlas_array_void_destroy(&src);
        atlas_array_void_destroy(&dest);
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(src, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&src);
        atlas_array_void_destroy(&dest);
        return 1;
    }

    value = 20;

    if (atlas_array_void_push(src, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&src);
        atlas_array_void_destroy(&dest);
        return 1;
    }

    if (atlas_array_void_copy(src, dest) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&src);
        atlas_array_void_destroy(&dest);
        return 1;
    }

    size_t size = 0;

    if (atlas_array_void_size(dest, &size) != ATLAS_SUCCESS || size != 2) {
        atlas_array_void_destroy(&src);
        atlas_array_void_destroy(&dest);
        return 1;
    }

    int out = 0;

    if (atlas_array_void_get(dest, 0, &out) != ATLAS_SUCCESS || out != 10) {
        atlas_array_void_destroy(&src);
        atlas_array_void_destroy(&dest);
        return 1;
    }

    if (atlas_array_void_get(dest, 1, &out) != ATLAS_SUCCESS || out != 20) {
        atlas_array_void_destroy(&src);
        atlas_array_void_destroy(&dest);
        return 1;
    }

    atlas_array_void_destroy(&src);
    atlas_array_void_destroy(&dest);
    return 0;
}

static int test_copy_invalid(void) {
    AtlasArrayVoid *a = atlas_array_void_create(sizeof(int), 1);
    AtlasArrayVoid *b = atlas_array_void_create(sizeof(double), 1);

    if (!a || !b) {
        atlas_array_void_destroy(&a);
        atlas_array_void_destroy(&b);
        return 1;
    }

    if (atlas_array_void_copy(NULL, a) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&a);
        atlas_array_void_destroy(&b);
        return 1;
    }

    if (atlas_array_void_copy(a, NULL) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&a);
        atlas_array_void_destroy(&b);
        return 1;
    }

    if (atlas_array_void_copy(a, b) != ATLAS_ERROR_TYPE) {
        atlas_array_void_destroy(&a);
        atlas_array_void_destroy(&b);
        return 1;
    }

    if (atlas_array_void_copy(a, a) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&a);
        atlas_array_void_destroy(&b);
        return 1;
    }

    atlas_array_void_destroy(&a);
    atlas_array_void_destroy(&b);
    return 0;
}

static int test_clone(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 2);
    if (!array) {
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    value = 20;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    AtlasArrayVoid *clone = atlas_array_void_clone(array);

    if (!clone) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    size_t size = 0;

    if (atlas_array_void_size(clone, &size) != ATLAS_SUCCESS || size != 2) {
        atlas_array_void_destroy(&clone);
        atlas_array_void_destroy(&array);
        return 1;
    }

    int out = 0;

    if (atlas_array_void_get(clone, 0, &out) != ATLAS_SUCCESS || out != 10) {
        atlas_array_void_destroy(&clone);
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_get(clone, 1, &out) != ATLAS_SUCCESS || out != 20) {
        atlas_array_void_destroy(&clone);
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&clone);
    atlas_array_void_destroy(&array);
    return 0;
}

static int test_clone_invalid(void) {
    if (atlas_array_void_clone(NULL) != NULL) {
        return 1;
    }

    return 0;
}

static int test_size(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    size_t size = 0;

    if (atlas_array_void_size(array, &size) != ATLAS_SUCCESS || size != 0) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_size(array, &size) != ATLAS_SUCCESS || size != 1) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_capacity(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    size_t capacity = 0;

    if (atlas_array_void_capacity(array, &capacity) != ATLAS_SUCCESS || capacity != 1) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_capacity(array, &capacity) != ATLAS_SUCCESS || capacity != 2) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_empty(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    bool empty = false;

    if (atlas_array_void_empty(array, &empty) != ATLAS_SUCCESS || !empty) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_empty(array, &empty) != ATLAS_SUCCESS || empty) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_pop(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_empty(array, &empty) != ATLAS_SUCCESS || !empty) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_clear(void) {
    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 2);
    if (!array) {
        return 1;
    }

    int value = 10;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    value = 20;

    if (atlas_array_void_push(array, &value) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_clear(array) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    size_t size = 0;

    if (atlas_array_void_size(array, &size) != ATLAS_SUCCESS || size != 0) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    size_t capacity = 0;

    if (atlas_array_void_capacity(array, &capacity) != ATLAS_SUCCESS || capacity != 2) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
    return 0;
}

static int test_clear_invalid(void) {
    return atlas_array_void_clear(NULL) == ATLAS_ERROR_NULL ? 0 : 1;
}

static int test_metadata_invalid(void) {
    size_t size = 0;
    size_t capacity = 0;
    bool empty = false;

    AtlasArrayVoid *array = atlas_array_void_create(sizeof(int), 1);
    if (!array) {
        return 1;
    }

    if (atlas_array_void_size(NULL, &size) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_size(array, NULL) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_capacity(NULL, &capacity) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_capacity(array, NULL) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_empty(NULL, &empty) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    if (atlas_array_void_empty(array, NULL) != ATLAS_ERROR_NULL) {
        atlas_array_void_destroy(&array);
        return 1;
    }

    atlas_array_void_destroy(&array);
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
    printf(COLOR_BOLD_BLUE "│" COLOR_RESET "          AtlasDS - Generic Dynamic Array Tests         " COLOR_BOLD_BLUE "│" COLOR_RESET "\n");
    printf(COLOR_BOLD_BLUE "╰────────────────────────────────────────────────────────╯" COLOR_RESET "\n\n");

    printf(COLOR_YELLOW "ℹ " COLOR_RESET "Starting AtlasDS generic dynamic array tests...\n\n");

    // ======================================================
    // Lifecycle
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Lifecycle" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_create_destroy, "Create/Destroy operation");
    RUN_TEST(test_create_invalid_type_size, "Type size validation");
    RUN_TEST(test_create_capacity_overflow, "Create capacity overflow validation");
    RUN_TEST(test_destroy_null, "NULL destroy validation");

    printf("\n");

    // ======================================================
    // Insertion
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Insertion" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_push_pop_int, "Push/pop with integers");
    RUN_TEST(test_push_pop_double, "Push/pop with doubles");
    RUN_TEST(test_push_null, "NULL push validation");
    RUN_TEST(test_insert, "Insert in middle");
    RUN_TEST(test_insert_invalid, "NULL/bounds insert validation");

    printf("\n");

    // ======================================================
    // Removal
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Removal" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_pop_empty, "Pop from empty array");
    RUN_TEST(test_pop_null, "NULL pop validation");
    RUN_TEST(test_erase, "Erase in middle");
    RUN_TEST(test_erase_invalid, "NULL/bounds erase validation");

    printf("\n");

    // ======================================================
    // Access
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Access" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_get_set_int, "Get/Set element");
    RUN_TEST(test_get_invalid, "NULL/bounds get validation");
    RUN_TEST(test_set_invalid, "NULL/bounds set validation");
    RUN_TEST(test_front_back, "Front/Back element retrieval");
    RUN_TEST(test_front_back_empty, "Front/Back on empty array");
    RUN_TEST(test_front_back_null, "NULL Front/Back validation");

    printf("\n");

    // ======================================================
    // Search
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Search" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_find, "Find value with comparator");
    RUN_TEST(test_find_invalid, "NULL find validation");
    RUN_TEST(test_contains, "Contains value with comparator");
    RUN_TEST(test_contains_invalid, "NULL contains validation");

    printf("\n");

    // ======================================================
    // Capacity
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Capacity" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_reserve, "Reserve expands capacity");
    RUN_TEST(test_reserve_invalid, "NULL/downward reserve validation");
    RUN_TEST(test_reserve_capacity_overflow, "Reserve capacity overflow validation");
    RUN_TEST(test_shrink_to_fit, "Shrink to fit");
    RUN_TEST(test_shrink_to_fit_invalid, "NULL shrink_to_fit validation");

    printf("\n");

    // ======================================================
    // Utility
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Utility" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_swap, "Element exchange");
    RUN_TEST(test_swap_invalid, "NULL/bounds swap validation");
    RUN_TEST(test_copy, "Array copy");
    RUN_TEST(test_copy_invalid, "NULL/type-mismatch copy validation");
    RUN_TEST(test_clone, "Clone array");
    RUN_TEST(test_clone_invalid, "NULL clone validation");

    printf("\n");

    // ======================================================
    // Metadata & Clear
    // ======================================================

    printf(COLOR_BOLD_CYAN "➤ Metadata & Clear" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    RUN_TEST(test_size, "Size tracking");
    RUN_TEST(test_capacity, "Capacity tracking");
    RUN_TEST(test_empty, "Empty state detection");
    RUN_TEST(test_clear, "Clear without truncating capacity");
    RUN_TEST(test_clear_invalid, "NULL clear validation");
    RUN_TEST(test_metadata_invalid, "NULL metadata validation");

    printf("\n");

    printf(COLOR_BOLD_CYAN "════════════════════════════════════════════════════════\n" COLOR_RESET "\n");
    printf(COLOR_BOLD_GREEN " ✔ SUCCESS:" COLOR_RESET " All tests were completed successfully.\n\n");

    return 0;
}

#undef RUN_TEST