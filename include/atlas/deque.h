/*
 * AtlasDS
 * Deque Public API
 *
 * Copyright (c) 2026 Alexandre Vieira
 * Licensed under the MIT License.
 */

#ifndef ATLAS_DEQUE_H
#define ATLAS_DEQUE_H

#include <stddef.h>

/**
 * @brief Opaque structure representing a generic deque.
 *
 * This structure is intentionally opaque to enforce encapsulation.
 * Internally, it stores elements as dynamically allocated nodes
 * using a doubly linked structure and a byte-based storage mechanism.
 *
 * Users should only interact with the deque through the public API.
 */
typedef struct atlas_deque AtlasDeque;

/**
 * @brief Creates and initializes a generic deque.
 *
 * Allocates memory for the deque structure and initializes an empty
 * deque ready to store elements of the specified type.
 *
 * The deque does not allocate elements until values are inserted.
 *
 * @param type_size Size in bytes of each element to be stored.
 * Must be greater than 0.
 *
 * @return Pointer to the newly created AtlasDeque on success,
 * or NULL if type_size is 0 or memory allocation fails.
 */
AtlasDeque *atlas_deque_create(size_t type_size);

/**
 * @brief Destroys a generic deque and releases its memory.
 *
 * Frees all elements contained in the deque, then releases the
 * deque structure itself. After destruction, the pointer is set
 * to NULL to prevent dangling pointer usage.
 *
 * @param ptr_atlas_deque Pointer to the AtlasDeque pointer.
 * If the pointer or the referenced deque is NULL, the function
 * returns an error code.
 *
 * @return ATLAS_SUCCESS on success, or ATLAS_ERROR_NULL if the
 * input pointer or referenced deque is NULL.
 */
int atlas_deque_destroy(AtlasDeque **ptr_atlas_deque);

/**
 * @brief Inserts an element at the front of the deque.
 *
 * Allocates a new node, copies the provided value into its internal
 * byte storage, and links it before the current front element.
 *
 * If the deque is empty, the new element becomes both the front
 * and back element.
 *
 * @param deque Pointer to the deque.
 * @param value Pointer to the value to be copied into the deque.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if the deque
 * or value is NULL, or ATLAS_ERROR_MEMORY if memory allocation fails.
 */
int atlas_deque_push_front(AtlasDeque *deque, const void *value);

/**
 * @brief Inserts an element at the back of the deque.
 *
 * Allocates a new node, copies the provided value into its internal
 * byte storage, and links it after the current back element.
 *
 * If the deque is empty, the new element becomes both the front
 * and back element.
 *
 * @param deque Pointer to the deque.
 * @param value Pointer to the value to be copied into the deque.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if the deque
 * or value is NULL, or ATLAS_ERROR_MEMORY if memory allocation fails.
 */
int atlas_deque_push_back(AtlasDeque *deque, const void *value);

/**
 * @brief Removes the element at the front of the deque.
 *
 * Copies the front element's value into the provided output buffer,
 * releases the memory allocated for its node, and updates the deque
 * structure accordingly.
 *
 * If the deque contains only one element, both front and back
 * pointers are set to NULL.
 *
 * @param deque Pointer to the deque.
 * @param out_value Pointer to a writable buffer where the removed
 * value will be copied. Must provide at least type_size bytes.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if the deque
 * or output buffer is NULL, or ATLAS_ERROR_EMPTY if the deque
 * contains no elements.
 */
int atlas_deque_pop_front(AtlasDeque *deque, void *out_value);

/**
 * @brief Removes the element at the back of the deque.
 *
 * Copies the back element's value into the provided output buffer,
 * releases the memory allocated for its node, and updates the deque
 * structure accordingly.
 *
 * If the deque contains only one element, both front and back
 * pointers are set to NULL.
 *
 * @param deque Pointer to the deque.
 * @param out_value Pointer to a writable buffer where the removed
 * value will be copied. Must provide at least type_size bytes.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if the deque
 * or output buffer is NULL, or ATLAS_ERROR_EMPTY if the deque
 * contains no elements.
 */
int atlas_deque_pop_back(AtlasDeque *deque, void *out_value);

#endif