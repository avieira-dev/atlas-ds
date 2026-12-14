/*
 * AtlasDS
 * Generic Dynamic Array Implementation
 *
 * Copyright (c) 2026 Alexandre Vieira
 * Licensed under the MIT License.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "atlas/array_void.h"
#include "atlas/status.h"

struct atlas_array_void {
    size_t type_size; // Size in bytes of each element
    size_t size; // Current number of elements in the array
    size_t capacity; // Number of elements that can be stored without reallocation
    void *data; // Contiguous storage buffer
};

// =====================
// Internal Helpers
// =====================

/*
 * Internal resize helper used to change the capacity
 * of the dynamic array. Supports both expansion and
 * shrinking operations while preserving all stored
 * elements.
 *
 * Returns ATLAS_ERROR_NULL if the array pointer is NULL,
 * ATLAS_ERROR_OVERFLOW if the requested capacity exceeds
 * the maximum representable allocation size, or
 * ATLAS_ERROR_INVALID_ARGUMENT if new_capacity is zero
 * or smaller than the current logical size.
 * Returns ATLAS_ERROR_MEMORY if the underlying reallocation fails.
 *
 * If the requested capacity matches the current one, the function
 * performs no operation and returns ATLAS_SUCCESS.
 */
static int atlas_array_void_resize(AtlasArrayVoid *arr, size_t new_capacity) {
    if (!arr) {
        return ATLAS_ERROR_NULL;
    }

    const size_t MAX_CAPACITY = SIZE_MAX / arr->type_size;

    if (new_capacity > MAX_CAPACITY) {
        return ATLAS_ERROR_OVERFLOW;
    }

    if (new_capacity == 0 || new_capacity < arr->size) {
        return ATLAS_ERROR_INVALID_ARGUMENT;
    }

    if (new_capacity != arr->capacity) {
        void *temp = realloc(arr->data, arr->type_size * new_capacity);
        if (!temp) {
            return ATLAS_ERROR_MEMORY;
        }

        arr->data = temp;
        arr->capacity = new_capacity;
    }

    return ATLAS_SUCCESS;
}

/*
 * Internal helper that computes the address of the element
 * stored at the specified index within the contiguous
 * storage buffer.
 *
 * The returned pointer refers directly to the internal
 * storage and must not be freed or retained after any
 * operation that may reallocate the array.
 */
static void *atlas_array_void_get_element_ptr(const AtlasArrayVoid *arr, size_t index) {
    void *out = (char *)arr->data + (index * arr->type_size);

    return out;
}

static bool atlas_array_void_full(const AtlasArrayVoid *arr) {
    return arr->size == arr->capacity;
}

// =====================
// Lifecycle
// =====================

/*
 * Implementation of atlas_array_void_create:
 * Allocates memory for both the control structure and the underlying generic
 * data buffer. Sets the array metadata and initializes the internal
 * storage using the requested capacity or the minimum supported
 * capacity when none is specified. Returns NULL if type_size is 0,
 * the requested capacity exceeds the maximum representable capacity,
 * or either allocation fails.
 */
AtlasArrayVoid *atlas_array_void_create(size_t type_size, size_t initial_capacity) {
    if (type_size == 0) {
        return NULL;
    }

    const size_t MAX_CAPACITY = SIZE_MAX / type_size;

    if (initial_capacity > MAX_CAPACITY) {
        return NULL;
    }
 
    AtlasArrayVoid *array = malloc(sizeof(struct atlas_array_void));
    if (!array) {
        return NULL;
    }

    array->type_size = type_size;
    array->capacity = initial_capacity == 0 ? ATLAS_ARRAY_VOID_STANDARD_CAPACITY : initial_capacity;
    array->size = 0;
    array->data = NULL;

    void *ptr_data = malloc(array->type_size * array->capacity);
    if (!ptr_data) {
        free(array);
        return NULL;
    }

    array->data = ptr_data;

    return array;
}

/*
 * Implementation of atlas_array_void_destroy:
 * Safely frees the internal generic buffer first, then the main structure.
 * Takes a double pointer to validate inputs in defensive order and resets
 * the user's pointer to NULL, preventing accidental dangling pointer access.
 * Returns ATLAS_ERROR_NULL if the double pointer or the referenced array
 * is NULL.
 */
int atlas_array_void_destroy(AtlasArrayVoid **ptr_atlas_array_void) {
    if (!ptr_atlas_array_void || !*ptr_atlas_array_void) {
        return ATLAS_ERROR_NULL;
    }

    AtlasArrayVoid *array = *ptr_atlas_array_void;

    free(array->data);
    free(array);

    *ptr_atlas_array_void = NULL;

    return ATLAS_SUCCESS;
}

// =====================
// Operations
// =====================

/*
 * Implementation of atlas_array_void_push:
 * Validates the input pointers and appends a copy of the specified element
 * to the end of the array. Automatically expands the internal storage when
 * the current capacity is exhausted, then copies the element bytes into the
 * correct position and updates the array size. Returns ATLAS_ERROR_NULL if
 * either pointer is NULL, ATLAS_ERROR_OVERFLOW if doubling the capacity
 * exceeds the maximum representable capacity, or ATLAS_ERROR_MEMORY if
 * the internal resize fails to reallocate storage.
 */
int atlas_array_void_push(AtlasArrayVoid *arr, const void *value) {
    if (!arr || !value) {
        return ATLAS_ERROR_NULL;
    }

    if (atlas_array_void_full(arr)) {
        const size_t MAX_CAPACITY = SIZE_MAX / arr->type_size;

        if (arr->capacity > (MAX_CAPACITY / 2)) {
            return ATLAS_ERROR_OVERFLOW;
        }

        size_t new_capacity = arr->capacity * 2;

        int status = atlas_array_void_resize(arr, new_capacity);
        if (status != ATLAS_SUCCESS) {
            return status;
        }
    }

    void *element_ptr = atlas_array_void_get_element_ptr(arr, arr->size);
    memcpy(element_ptr, value, arr->type_size);
    arr->size++;

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_array_void_get:
 * Validates the input pointers and requested index, obtains
 * the address of the requested element within the internal
 * storage buffer, then copies its bytes into the user-provided
 * output buffer. Returns ATLAS_ERROR_NULL if either pointer is
 * NULL, or ATLAS_ERROR_BOUNDS if the index is out of range.
 */
int atlas_array_void_get(const AtlasArrayVoid *arr, size_t index, void *out_value) {
    if (!arr || !out_value) {
        return ATLAS_ERROR_NULL;
    }

    if (index >= arr->size) {
        return ATLAS_ERROR_BOUNDS;
    }

    void *element_ptr = atlas_array_void_get_element_ptr(arr, index);
    memcpy(out_value, element_ptr, arr->type_size);

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_array_void_set:
 * Validates the input pointers and requested index, obtains
 * the address of the destination element within the internal
 * storage buffer, then overwrites the stored value by copying
 * the bytes from the user-provided element. Returns ATLAS_ERROR_NULL
 * if either pointer is NULL, or ATLAS_ERROR_BOUNDS if the index is
 * out of range.
 */
int atlas_array_void_set(AtlasArrayVoid *arr, size_t index, const void *new_value) {
    if (!arr || !new_value) {
        return ATLAS_ERROR_NULL;
    }

    if (index >= arr->size) {
        return ATLAS_ERROR_BOUNDS;
    }

    void *element_ptr = atlas_array_void_get_element_ptr(arr, index);
    memcpy(element_ptr, new_value, arr->type_size);

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_array_void_pop:
 * Removes the last element from the generic dynamic array and copies
 * its bytes into the provided output buffer.
 *
 * The internal storage capacity remains unchanged. After the element
 * has been copied to the output buffer, the logical size of the array
 * is decremented. Returns ATLAS_ERROR_NULL if either pointer is NULL,
 * or ATLAS_ERROR_EMPTY if the array has no elements to remove.
 */
int atlas_array_void_pop(AtlasArrayVoid *arr, void *out_value) {
    if (!arr || !out_value) {
        return ATLAS_ERROR_NULL;
    }

    if (arr->size == 0) {
        return ATLAS_ERROR_EMPTY;
    }

    void *element_ptr = atlas_array_void_get_element_ptr(arr, (arr->size - 1));
    memcpy(out_value, element_ptr, arr->type_size);
    arr->size--;

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_array_void_size:
 * Validates the input pointers and stores the current
 * logical size of the array in the user-provided output
 * variable. Returns ATLAS_ERROR_NULL if either pointer is NULL.
 */
int atlas_array_void_size(const AtlasArrayVoid *arr, size_t *out_value) {
    if (!arr || !out_value) {
        return ATLAS_ERROR_NULL;
    }

    *out_value = arr->size;

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_array_void_capacity:
 * Validates the input pointers and stores the current
 * storage capacity of the array in the user-provided
 * output variable. Returns ATLAS_ERROR_NULL if either
 * pointer is NULL.
 */
int atlas_array_void_capacity(const AtlasArrayVoid *arr, size_t *out_value) {
    if (!arr || !out_value) {
        return ATLAS_ERROR_NULL;
    }

    *out_value = arr->capacity;

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_array_void_empty:
 * Validates the input pointers and stores whether the
 * array currently contains no elements in the
 * user-provided output variable. Returns ATLAS_ERROR_NULL
 * if either pointer is NULL.
 */
int atlas_array_void_empty(const AtlasArrayVoid *arr, bool *out_value) {
    if (!arr || !out_value) {
        return ATLAS_ERROR_NULL;
    }

    *out_value = (arr->size == 0);

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_array_void_front:
 * Validates the input pointers and copies the first
 * stored element into the user-provided output buffer.
 * Returns ATLAS_ERROR_NULL if either pointer is NULL, or
 * ATLAS_ERROR_EMPTY if the array has no elements.
 */
int atlas_array_void_front(const AtlasArrayVoid *arr, void *out_value) {
    if (!arr || !out_value) {
        return ATLAS_ERROR_NULL;
    }

    if (arr->size == 0) {
        return ATLAS_ERROR_EMPTY;
    }

    void *element_ptr = atlas_array_void_get_element_ptr(arr, 0);
    memcpy(out_value, element_ptr, arr->type_size);

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_array_void_back:
 * Validates the input pointers and copies the last
 * stored element into the user-provided output buffer.
 * Returns ATLAS_ERROR_NULL if either pointer is NULL, or
 * ATLAS_ERROR_EMPTY if the array has no elements.
 */
int atlas_array_void_back(const AtlasArrayVoid *arr, void *out_value) {
    if (!arr || !out_value) {
        return ATLAS_ERROR_NULL;
    }

    if (arr->size == 0) {
        return ATLAS_ERROR_EMPTY;
    }

    void *element_ptr = atlas_array_void_get_element_ptr(arr, (arr->size - 1));
    memcpy(out_value, element_ptr, arr->type_size);

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_array_void_reserve:
 * Ensures that the array has at least the requested
 * storage capacity. If the requested capacity is
 * less than or equal to the current capacity,
 * no reallocation is performed. Returns ATLAS_ERROR_NULL
 * if the array pointer is NULL, ATLAS_ERROR_OVERFLOW if
 * the requested capacity exceeds the maximum representable
 * capacity, or ATLAS_ERROR_MEMORY if the internal resize
 * fails to reallocate storage.
 */
int atlas_array_void_reserve(AtlasArrayVoid *arr, size_t new_capacity) {
    if (!arr) {
        return ATLAS_ERROR_NULL;
    }

    if (new_capacity > arr->capacity) {
        int status = atlas_array_void_resize(arr, new_capacity);
        if (status != ATLAS_SUCCESS) {
            return status;
        }
    }

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_array_void_clear:
 * Removes all elements from the array by resetting
 * its logical size. The allocated storage buffer
 * remains unchanged and can be reused by subsequent
 * insertions. Returns ATLAS_ERROR_NULL if the array
 * pointer is NULL.
 */
int atlas_array_void_clear(AtlasArrayVoid *arr) {
    if (!arr) {
        return ATLAS_ERROR_NULL;
    }

    arr->size = 0;

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_array_void_shrink_to_fit:
 * Reduces the storage capacity to match the current
 * logical size. When the array is empty, the capacity
 * is reduced to the minimum supported capacity. Returns
 * ATLAS_ERROR_NULL if the array pointer is NULL, or
 * ATLAS_ERROR_MEMORY if the internal resize fails to
 * reallocate storage.
 */
int atlas_array_void_shrink_to_fit(AtlasArrayVoid *arr) {
    if (!arr) {
        return ATLAS_ERROR_NULL;
    }

    size_t new_capacity = arr->size == 0 ? ATLAS_ARRAY_VOID_STANDARD_CAPACITY : arr->size;

    int status = atlas_array_void_resize(arr, new_capacity);
    if (status != ATLAS_SUCCESS) {
        return status;
    }

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_array_void_insert:
 * Validates the input pointers and insertion index.
 * Expands the internal storage if necessary, shifts
 * the existing elements one position to the right
 * when inserting before the end of the array, copies
 * the new element into the requested position, and
 * updates the logical size. Returns ATLAS_ERROR_NULL if
 * either pointer is NULL, ATLAS_ERROR_BOUNDS if the index
 * is out of range, ATLAS_ERROR_OVERFLOW if doubling the
 * capacity exceeds the maximum representable capacity,
 * or ATLAS_ERROR_MEMORY if the internal resize fails to
 * reallocate storage.
 */
int atlas_array_void_insert(AtlasArrayVoid *arr, size_t index, const void *value) {
    if (!arr || !value) {
        return ATLAS_ERROR_NULL;
    }

    if (index > arr->size) {
        return ATLAS_ERROR_BOUNDS;
    }

    if (atlas_array_void_full(arr)) {
        const size_t MAX_CAPACITY = SIZE_MAX / arr->type_size;

        if (arr->capacity > (MAX_CAPACITY / 2)) {
            return ATLAS_ERROR_OVERFLOW;
        }

        size_t new_capacity = arr->capacity * 2;

        int status = atlas_array_void_resize(arr, new_capacity);
        if (status != ATLAS_SUCCESS) {
            return status;
        }
    }

    if (index < arr->size) {
        for (size_t i = arr->size; i > index; i--) {
            void *destination_ptr = atlas_array_void_get_element_ptr(arr, i);
            void *origin_ptr = atlas_array_void_get_element_ptr(arr, i - 1);
            memcpy(destination_ptr, origin_ptr, arr->type_size);
        }
    }

    void *element_ptr = atlas_array_void_get_element_ptr(arr, index);
    memcpy(element_ptr, value, arr->type_size);

    arr->size++;

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_array_void_erase:
 * Validates the input pointer and removal index,
 * shifts all elements after the removed position
 * one slot to the left to preserve contiguous
 * storage, then decrements the logical size.
 * The allocated storage capacity remains unchanged.
 * Returns ATLAS_ERROR_NULL if the array pointer is NULL,
 * or ATLAS_ERROR_BOUNDS if the index is out of range.
 */
int atlas_array_void_erase(AtlasArrayVoid *arr, size_t index) {
    if (!arr) {
        return ATLAS_ERROR_NULL;
    }

    if (index >= arr->size) {
        return ATLAS_ERROR_BOUNDS;
    }

    for (size_t i = index; i < arr->size - 1; i++) {
        void *destination_ptr = atlas_array_void_get_element_ptr(arr, i);
        void *origin_ptr = atlas_array_void_get_element_ptr(arr, i + 1);
        memcpy(destination_ptr, origin_ptr, arr->type_size);
    }

    arr->size--;

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_array_void_find:
 * Validates the input pointers, then traverses the array comparing
 * each stored element with the specified value through the
 * user-provided comparison function.
 *
 * The comparison function determines whether two elements are
 * considered equal. When it returns zero, the matching element
 * is found and its index is stored in the output parameter.
 *
 * If no matching element exists, the output index remains unchanged
 * and the function returns false. Note this function does not use
 * the ATLAS status codes, as its outcome is expressed as a boolean.
 */
bool atlas_array_void_find(const AtlasArrayVoid *arr, size_t *index_out, const void *value, int (*compare)(const void *, const void *)) {
    if (!arr || !index_out || !value || !compare) {
        return false;
    }

    for (size_t i = 0; i < arr->size; i++) {
        void *element_ptr = atlas_array_void_get_element_ptr(arr, i);

        if (compare(element_ptr, value) == 0) {
            *index_out = i;
            return true;
        }
    }

    return false;
}

/*
 * Implementation of atlas_array_void_contains:
 * Validates the input pointers, then traverses the array comparing
 * each stored element with the specified value through the
 * user-provided comparison function.
 *
 * If the comparison function returns zero, the element is considered
 * equal to the searched value and the function returns true.
 *
 * If no matching element is found after traversing the array,
 * the function returns false. Note this function does not use the
 * ATLAS status codes, as its outcome is expressed as a boolean.
 */
bool atlas_array_void_contains(const AtlasArrayVoid *arr, const void *value, int (*compare)(const void *, const void *)) {
    if (!arr || !value || !compare) {
        return false;
    }

    for (size_t i = 0; i < arr->size; i++) {
        void *element_ptr = atlas_array_void_get_element_ptr(arr, i);

        if (compare(element_ptr, value) == 0) {
            return true;
        }
    }

    return false;
}

/*
 * Implementation of atlas_array_void_swap:
 * Validates the input pointer and both indices.
 * If the indices are different, exchanges the
 * contents of the two elements using a temporary
 * buffer allocated with the element size. The
 * logical size and storage capacity remain
 * unchanged. Returns ATLAS_ERROR_NULL if the array
 * pointer is NULL, ATLAS_ERROR_BOUNDS if either index
 * is out of range, or ATLAS_ERROR_MEMORY if the
 * temporary buffer allocation fails.
 */
int atlas_array_void_swap(AtlasArrayVoid *arr, size_t index_a, size_t index_b) {
    if (!arr) {
        return ATLAS_ERROR_NULL;
    }

    if (index_a >= arr->size || index_b >= arr->size) {
        return ATLAS_ERROR_BOUNDS;
    }

    if (index_a == index_b) {
        return ATLAS_SUCCESS;
    }

    void *element_a_ptr = atlas_array_void_get_element_ptr(arr, index_a);
    void *element_b_ptr = atlas_array_void_get_element_ptr(arr, index_b);
    void *temp = malloc(arr->type_size);

    if (!temp) {
        return ATLAS_ERROR_MEMORY;
    }
    
    memcpy(temp, element_a_ptr, arr->type_size);
    memcpy(element_a_ptr, element_b_ptr, arr->type_size);
    memcpy(element_b_ptr, temp, arr->type_size);

    free(temp);

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_array_void_copy:
 * Validates the source and destination arrays,
 * verifies that both arrays store elements of
 * the same size, expands the destination storage
 * if necessary, copies all stored elements using
 * a single contiguous memory copy, and updates
 * the destination logical size. Returns ATLAS_ERROR_NULL
 * if either pointer is NULL, ATLAS_ERROR_TYPE if the
 * element sizes differ, or ATLAS_ERROR_MEMORY if the
 * internal resize fails to reallocate storage.
 */
int atlas_array_void_copy(const AtlasArrayVoid *src, AtlasArrayVoid *dest) {
    if (!src || !dest) {
        return ATLAS_ERROR_NULL;
    }

    if (src == dest) {
        return ATLAS_SUCCESS;
    }

    if (src->type_size != dest->type_size) {
        return ATLAS_ERROR_TYPE;
    }

    if (dest->capacity < src->capacity) {
        int status = atlas_array_void_resize(dest, src->capacity);
        if (status != ATLAS_SUCCESS) {
            return status;
        }
    }

    memcpy(dest->data, src->data, src->size * src->type_size);
    dest->size = src->size;

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_array_void_clone:
 * Validates the source array, creates a new
 * generic dynamic array with matching element
 * size and capacity, copies all stored elements
 * into the new array, and releases allocated
 * resources if the copy operation fails. Returns
 * NULL if the source pointer is NULL, the source
 * capacity exceeds the maximum representable capacity,
 * or an allocation or copy operation fails.
 */
AtlasArrayVoid *atlas_array_void_clone(const AtlasArrayVoid *src) {
    if (!src) {
        return NULL;
    }

    AtlasArrayVoid *clone = atlas_array_void_create(src->type_size, src->capacity);

    if (!clone) {
        return NULL;
    }

    if (atlas_array_void_copy(src, clone) != ATLAS_SUCCESS) {
        atlas_array_void_destroy(&clone);
        return NULL;
    }

    return clone;
}