/*
 * AtlasDS
 * Deque Implementation
 *
 * Copyright (c) 2026 Alexandre Vieira
 * Licensed under the MIT License.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "atlas/deque.h"
#include "atlas/status.h"

typedef struct atlas_deque_element AtlasDequeElement;

struct atlas_deque {
    size_t type_size; // Size in bytes of each stored element
    size_t deque_size; // Current number of elements in the deque
    AtlasDequeElement *front_element; // Pointer to the front element
    AtlasDequeElement *back_element; // Pointer to the back element
};

struct atlas_deque_element {
    AtlasDequeElement *previous_element; // Pointer to the previous element in the deque
    AtlasDequeElement *next_element; // Pointer to the next element in the deque
    unsigned char data[]; // Flexible array member storing the element bytes
};

// =====================
// Internal Helpers
// =====================

/*
 * Internal helper that releases every element currently stored
 * in the deque.
 *
 * Traverses the deque from the front element toward the back
 * by following each element's next pointer before releasing
 * its allocated memory.
 *
 * The deque structure itself is not modified or released.
 * Callers are responsible for updating the deque metadata after
 * this function returns.
 */
static void atlas_deque_free_elements(const AtlasDeque *deque) {
    AtlasDequeElement *current_element = deque->front_element;
    while(current_element) {
        AtlasDequeElement *next_element = current_element->next_element;
        free(current_element);
        current_element = next_element;
    }
}

/*
 * Internal helper that allocates and initializes a new deque element.
 *
 * Allocates enough memory to store the element metadata and its
 * associated value using a flexible array member.
 *
 * Initializes the element's previous and next pointers to NULL and
 * copies the provided value into its internal byte storage according
 * to the element size configured in the deque.
 *
 * Returns ATLAS_SUCCESS on success,
 * ATLAS_ERROR_OVERFLOW if the allocation size calculation overflows,
 * or ATLAS_ERROR_MEMORY if memory allocation fails.
 */
static int atlas_deque_create_element(const AtlasDeque *deque, const void *value, AtlasDequeElement **out_element) {
    const size_t max_size = SIZE_MAX - sizeof(AtlasDequeElement);

    if (deque->type_size > max_size) {
        return ATLAS_ERROR_OVERFLOW;
    }

    AtlasDequeElement *element = malloc(sizeof(*element) + deque->type_size);
    if (!element) {
        return ATLAS_ERROR_MEMORY;
    }

    memcpy(element->data, value, deque->type_size);
    element->previous_element = element->next_element = NULL;
    *out_element = element;

    return ATLAS_SUCCESS;
}

// =====================
// Lifecycle
// =====================

/*
 * Implementation of atlas_deque_create:
 * Allocates memory for the deque structure and initializes an
 * empty deque with no elements.
 *
 * Stores the size of each element and initializes the front
 * and back element pointers to NULL.
 *
 * Returns NULL if type_size is 0 or if the memory allocation
 * for the deque structure fails.
 */
AtlasDeque *atlas_deque_create(size_t type_size) {
    if (type_size == 0) {
        return NULL;
    }

    AtlasDeque *deque = malloc(sizeof(*deque));
    if (!deque) {
        return NULL;
    }

    deque->type_size = type_size;
    deque->deque_size = 0;
    deque->front_element = deque->back_element = NULL;

    return deque;
}

/*
 * Implementation of atlas_deque_destroy:
 * Safely releases all elements contained in the deque before
 * freeing the main deque structure.
 *
 * Traverses the deque by following each element's next
 * pointer, preserving the next element address before
 * releasing the current element to avoid losing access to the
 * remaining elements.
 *
 * Takes a double pointer to reset the user's pointer to NULL,
 * preventing accidental dangling pointer access.
 *
 * Returns ATLAS_ERROR_NULL if the double pointer or referenced
 * deque is NULL.
 */
int atlas_deque_destroy(AtlasDeque **ptr_atlas_deque) {
    if (!ptr_atlas_deque || !*ptr_atlas_deque) {
        return ATLAS_ERROR_NULL;
    }

    AtlasDeque *ptr_deque = *ptr_atlas_deque;

    atlas_deque_free_elements(ptr_deque);

    free(ptr_deque);

    *ptr_atlas_deque = NULL;

    return ATLAS_SUCCESS;
}


/**
 * Implementation of atlas_deque_push_front:
 *
 * Creates a new element and inserts it at the front of the deque.
 *
 * Establishes the required links between the new element and
 * the current front element.
 *
 * If the deque is empty, both front and back pointers are updated
 * to reference the new element.
 *
 * Updates the deque size after successfully inserting the element.
 *
 * Returns ATLAS_ERROR_NULL if the deque or value is NULL,
 * ATLAS_ERROR_OVERFLOW if the deque size or allocation size
 * calculation exceeds the maximum representable value, or
 * ATLAS_ERROR_MEMORY if memory allocation fails.
 */
int atlas_deque_push_front(AtlasDeque *deque, const void *value) {
    if (!deque || !value) {
        return ATLAS_ERROR_NULL;
    }

    if (deque->deque_size == SIZE_MAX) {
        return ATLAS_ERROR_OVERFLOW;
    }

    AtlasDequeElement *element = NULL;
    int result = atlas_deque_create_element(deque, value, &element);
    if (result != ATLAS_SUCCESS) {
        return result;
    }

    element->previous_element = NULL;

    if (deque->deque_size == 0) {
        deque->front_element = deque->back_element = element;
        element->next_element = NULL;
    } else {
        element->next_element = deque->front_element;
        deque->front_element->previous_element = element;
        deque->front_element = element;
    }

    deque->deque_size++;

    return ATLAS_SUCCESS;
}

/**
 * Implementation of atlas_deque_push_back:
 *
 * Creates a new element and inserts it at the back of the deque.
 *
 * Establishes the required links between the current back
 * element and the new element.
 *
 * If the deque is empty, both front and back pointers are updated
 * to reference the new element.
 *
 * Updates the deque size after successfully inserting the element.
 *
 * Returns ATLAS_ERROR_NULL if the deque or value is NULL,
 * ATLAS_ERROR_OVERFLOW if the deque size or allocation size
 * calculation exceeds the maximum representable value, or
 * ATLAS_ERROR_MEMORY if memory allocation fails.
 */
int atlas_deque_push_back(AtlasDeque *deque, const void *value) {
    if (!deque || !value) {
        return ATLAS_ERROR_NULL;
    }

    if (deque->deque_size == SIZE_MAX) {
        return ATLAS_ERROR_OVERFLOW;
    }

    AtlasDequeElement *element = NULL;
    int result = atlas_deque_create_element(deque, value, &element);
    if (result != ATLAS_SUCCESS) {
        return result;
    }

    element->next_element = NULL;

    if (deque->deque_size == 0) {
        element->previous_element = NULL;
        deque->front_element = deque->back_element = element;
    } else {
        deque->back_element->next_element = element;
        element->previous_element = deque->back_element;
        deque->back_element = element;
    }
    
    deque->deque_size++;

    return ATLAS_SUCCESS;
}

/**
 * Implementation of atlas_deque_pop_front:
 *
 * Removes the current front element and copies its stored value
 * into the provided output buffer.
 *
 * If the deque contains only one element, both front and back
 * pointers are set to NULL.
 *
 * Otherwise, updates the front pointer to reference the next
 * element and resets its previous pointer to NULL.
 *
 * Releases the removed element's memory and decrements the
 * deque size.
 *
 * Returns ATLAS_ERROR_NULL if the deque or output buffer is NULL,
 * or ATLAS_ERROR_EMPTY if the deque contains no elements.
 */
int atlas_deque_pop_front(AtlasDeque *deque, void *out_value) {
    if (!deque || !out_value) {
        return ATLAS_ERROR_NULL;
    }

    if (deque->deque_size == 0) {
        return ATLAS_ERROR_EMPTY;
    }

    AtlasDequeElement *current_element = deque->front_element;

    if (deque->deque_size == 1) {
        deque->front_element = deque->back_element = NULL;
    } else {
        deque->front_element = current_element->next_element;
        deque->front_element->previous_element = NULL;
    }

    memcpy(out_value, current_element->data, deque->type_size);
    free(current_element);
    deque->deque_size--;

    return ATLAS_SUCCESS;
}

/**
 * Implementation of atlas_deque_pop_back:
 *
 * Removes the current back element and copies its stored value
 * into the provided output buffer.
 *
 * If the deque contains only one element, both front and back
 * pointers are set to NULL.
 *
 * Otherwise, updates the back pointer to reference the previous
 * element and resets its next pointer to NULL.
 *
 * Releases the removed element's memory and decrements the
 * deque size.
 *
 * Returns ATLAS_ERROR_NULL if the deque or output buffer is NULL,
 * or ATLAS_ERROR_EMPTY if the deque contains no elements.
 */
int atlas_deque_pop_back(AtlasDeque *deque, void *out_value) {
    if (!deque || !out_value) {
        return ATLAS_ERROR_NULL;
    }

    if (deque->deque_size == 0) {
        return ATLAS_ERROR_EMPTY;
    }

    AtlasDequeElement *current_element = deque->back_element;

    if (deque->deque_size == 1) {
        deque->front_element = deque->back_element = NULL;
    } else {
        deque->back_element = current_element->previous_element;
        deque->back_element->next_element = NULL;
    }

    memcpy(out_value, current_element->data, deque->type_size);
    free(current_element);
    deque->deque_size--;

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_deque_front:
 *
 * Retrieves the value stored in the current front element and copies
 * it into the provided output buffer without modifying the deque.
 *
 * Does not remove the element or modify the deque size.
 *
 * Returns ATLAS_ERROR_NULL if the deque or output buffer is NULL,
 * or ATLAS_ERROR_EMPTY if the deque contains no elements.
 */
int atlas_deque_front(const AtlasDeque *deque, void *out_value) {
    if (!deque || !out_value) {
        return ATLAS_ERROR_NULL;
    }

    if (deque->deque_size == 0) {
        return ATLAS_ERROR_EMPTY;
    }

    memcpy(out_value, deque->front_element->data, deque->type_size);

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_deque_back:
 *
 * Retrieves the value stored in the current back element and copies
 * it into the provided output buffer without modifying the deque.
 *
 * Does not remove the element or modify the deque size.
 *
 * Returns ATLAS_ERROR_NULL if the deque or output buffer is NULL,
 * or ATLAS_ERROR_EMPTY if the deque contains no elements.
 */
int atlas_deque_back(const AtlasDeque *deque, void *out_value) {
    if (!deque || !out_value) {
        return ATLAS_ERROR_NULL;
    }

    if (deque->deque_size == 0) {
        return ATLAS_ERROR_EMPTY;
    }

    memcpy(out_value, deque->back_element->data, deque->type_size);

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_deque_size:
 *
 * Retrieves the current number of elements stored in the deque.
 *
 * Copies the deque size into the provided output variable without
 * traversing the elements or modifying the deque.
 *
 * Returns ATLAS_ERROR_NULL if the deque or output pointer is NULL.
 */
int atlas_deque_size(const AtlasDeque *deque, size_t *out_value) {
    if (!deque || !out_value) {
        return ATLAS_ERROR_NULL;
    }

    *out_value = deque->deque_size;

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_deque_empty:
 *
 * Checks whether the deque currently contains any elements.
 *
 * Stores true in the provided output variable if the deque size
 * is zero, or false otherwise.
 *
 * Does not modify the deque.
 *
 * Returns ATLAS_ERROR_NULL if the deque or output pointer is NULL.
 */
int atlas_deque_empty(const AtlasDeque *deque, bool *out_value) {
    if (!deque || !out_value) {
        return ATLAS_ERROR_NULL;
    }

    *out_value = deque->deque_size == 0;

    return ATLAS_SUCCESS;
}

/*
 * Implementation of atlas_deque_clear:
 *
 * Releases the memory allocated for all elements currently stored
 * in the deque.
 *
 * Resets the front and back pointers to NULL and sets the deque
 * size to zero, restoring the deque to an empty state.
 *
 * The deque structure itself is preserved and remains available
 * for subsequent insertions.
 *
 * Returns ATLAS_ERROR_NULL if the deque is NULL.
 */
int atlas_deque_clear(AtlasDeque *deque) {
    if (!deque) {
        return ATLAS_ERROR_NULL;
    }

    atlas_deque_free_elements(deque);
    deque->front_element = deque->back_element = NULL;
    deque->deque_size = 0;

    return ATLAS_SUCCESS;
}