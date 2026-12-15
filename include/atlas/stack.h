/*
 * AtlasDS
 * Stack Public API
 *
 * Copyright (c) 2026 Alexandre Vieira
 * Licensed under the MIT License.
 */

#ifndef ATLAS_STACK_H
#define ATLAS_STACK_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Opaque structure representing a generic stack.
 *
 * This structure is intentionally opaque to enforce encapsulation.
 * Internally, it stores elements as dynamically allocated nodes
 * using a byte-based storage mechanism.
 *
 * Users should only interact with the stack through the public API.
 */
typedef struct atlas_stack AtlasStack;

/**
 * @brief Creates and initializes a generic stack.
 *
 * Allocates memory for the stack structure and initializes an empty
 * stack ready to store elements of the specified type.
 *
 * The stack does not allocate elements until values are inserted.
 *
 * @param type_size Size in bytes of each element to be stored.
 * Must be greater than 0.
 *
 * @return Pointer to the newly created AtlasStack on success,
 * or NULL if type_size is 0 or memory allocation fails.
 */
AtlasStack *atlas_stack_create(size_t type_size);

/**
 * @brief Destroys a generic stack and releases its memory.
 *
 * Frees all elements contained in the stack, then releases the
 * stack structure itself. After destruction, the pointer is set
 * to NULL to prevent dangling pointer usage.
 *
 * @param ptr_atlas_stack Pointer to the AtlasStack pointer.
 * If the pointer or the referenced stack is NULL, the function
 * returns an error code.
 *
 * @return ATLAS_SUCCESS on success, or ATLAS_ERROR_NULL if the
 * input pointer or referenced stack is NULL.
 */
int atlas_stack_destroy(AtlasStack **ptr_atlas_stack);

/**
 * @brief Pushes an element onto the top of the stack.
 *
 * Allocates a new stack element, copies the provided value into its
 * internal storage, and places the new element at the top of the stack.
 *
 * The previously top element becomes the previous element of the newly
 * inserted element. The stack size is incremented after successful insertion.
 *
 * @param stack Pointer to the AtlasStack.
 * If the stack or value is NULL, the function returns an error code.
 *
 * @param value Pointer to the value to be copied into the stack.
 * The value must contain at least type_size bytes.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if the stack or value
 * is NULL, ATLAS_ERROR_OVERFLOW if the element allocation size or stack
 * size exceeds the maximum representable value, or ATLAS_ERROR_MEMORY
 * if memory allocation fails.
 */
int atlas_stack_push(AtlasStack *stack, const void *value);

/**
 * @brief Removes the top element from the stack.
 *
 * Copies the value of the top element into the provided output buffer,
 * removes the element from the stack, and decrements the stack size.
 *
 * The next element becomes the new top element after successful removal.
 *
 * @param stack Pointer to the AtlasStack.
 * If the stack or output value is NULL, the function returns an error code.
 *
 * @param out_value Pointer to the buffer where the removed value will be copied.
 * The buffer must contain enough space to store type_size bytes.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if the stack or output
 * value is NULL, or ATLAS_ERROR_EMPTY if the stack contains no elements.
 */
int atlas_stack_pop(AtlasStack *stack, void *out_value);

/**
 * @brief Returns the value of the top element without removing it.
 *
 * Copies the value of the top element into the provided output buffer
 * without modifying the stack or its size.
 *
 * @param stack Pointer to the AtlasStack.
 * If the stack or output value is NULL, the function returns an error code.
 *
 * @param out_value Pointer to the buffer where the top value will be copied.
 * The buffer must contain enough space to store type_size bytes.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if the stack or output
 * value is NULL, or ATLAS_ERROR_EMPTY if the stack contains no elements.
 */
int atlas_stack_top(const AtlasStack *stack, void *out_value);

/**
 * @brief Returns the current number of elements in the stack.
 *
 * Copies the current stack size into the provided output buffer
 * without modifying the stack.
 *
 * @param stack Pointer to the AtlasStack.
 * If the stack or output value is NULL, the function returns an error code.
 *
 * @param out_value Pointer to the variable where the stack size will be stored.
 *
 * @return ATLAS_SUCCESS on success, or ATLAS_ERROR_NULL if the stack or
 * output value is NULL.
 */
int atlas_stack_size(const AtlasStack *stack, size_t *out_value);

/**
 * @brief Checks whether the stack is empty.
 *
 * Determines whether the stack contains zero elements and stores the
 * result in the provided output buffer without modifying the stack.
 *
 * @param stack Pointer to the AtlasStack.
 * If the stack or output value is NULL, the function returns an error code.
 *
 * @param out_value Pointer to the boolean variable where the result will be stored.
 *
 * @return ATLAS_SUCCESS on success, or ATLAS_ERROR_NULL if the stack or
 * output value is NULL.
 */
int atlas_stack_empty(const AtlasStack *stack, bool *out_value);

/**
 * @brief Removes all elements from the stack.
 *
 * Releases the memory allocated for every element currently stored in the
 * stack and resets the stack to an empty state.
 *
 * The stack structure itself remains valid and can be reused after the
 * operation.
 *
 * Calling clear() on an already empty stack is considered successful.
 *
 * @param stack Pointer to the AtlasStack.
 * If the stack is NULL, the function returns an error code.
 *
 * @return ATLAS_SUCCESS on success, or ATLAS_ERROR_NULL if the stack is NULL.
 */
int atlas_stack_clear(AtlasStack *stack);

#endif