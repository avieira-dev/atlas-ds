/*
 * AtlasDS
 * Linked Lists Public API
 *
 * Copyright (c) 2026 Alexandre Vieira
 * Licensed under the MIT License.
 */

#ifndef ATLAS_LIST_H
#define ATLAS_LIST_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Opaque structure representing a generic linked list.
 *
 * This structure is intentionally opaque to enforce encapsulation.
 * Internally, it stores elements of arbitrary types using a
 * byte-based storage mechanism.
 *
 * Users should only interact with the list through the public API.
 */
typedef struct atlas_list AtlasList;

/**
 * @brief Creates and initializes a generic linked list.
 *
 * Allocates memory for the linked list structure and initializes
 * an empty list ready to store elements of the specified type.
 *
 * The list does not allocate nodes until elements are inserted.
 *
 * @param type_size Size in bytes of each element to be stored.
 * Must be greater than 0.
 *
 * @return Pointer to the newly created AtlasList on success,
 * or NULL if type_size is 0 or memory allocation fails.
 */
AtlasList *atlas_list_create(size_t type_size);

/**
 * @brief Destroys a generic linked list and releases its memory.
 *
 * Frees all nodes contained in the list, then releases the list
 * structure itself. After destruction, the pointer is set to NULL
 * to prevent dangling pointer usage.
 *
 * @param ptr_atlas_list Pointer to the AtlasList pointer.
 * If the pointer or the referenced list is NULL,
 * the function returns an error code.
 *
 * @return ATLAS_SUCCESS on success, or ATLAS_ERROR_NULL if the
 * input pointer or referenced list is NULL.
 */
int atlas_list_destroy(AtlasList **ptr_atlas_list);

/**
 * @brief Inserts an element at the beginning of the linked list.
 *
 * Allocates a new node, copies the provided element into the node's
 * internal storage, and makes it the new first element of the list.
 *
 * If the list is empty, the new node becomes both the first and last
 * node.
 *
 * @param list Pointer to the linked list.
 * @param value Pointer to the element to be copied into the new node.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if either
 * pointer is NULL, ATLAS_ERROR_OVERFLOW if the node size or list
 * size exceeds the maximum representable value, or
 * ATLAS_ERROR_MEMORY if node allocation fails.
 */
int atlas_list_push_front(AtlasList *list, const void *value);

/**
 * @brief Appends an element to the end of the linked list.
 *
 * Allocates a new node, copies the provided element into the node's
 * internal storage, and links it after the current last node.
 *
 * If the list is empty, the new node becomes both the first and last
 * node.
 *
 * @param list Pointer to the linked list.
 * @param value Pointer to the element to be copied into the new node.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if either
 * pointer is NULL, ATLAS_ERROR_OVERFLOW if the node size or list
 * size exceeds the maximum representable value, or
 * ATLAS_ERROR_MEMORY if node allocation fails.
 */
int atlas_list_push_back(AtlasList *list, const void *value);

/**
 * @brief Removes and returns the first element of the linked list.
 *
 * Copies the value stored in the first node to the user-provided
 * output buffer, removes the node from the list, and releases its
 * allocated memory.
 *
 * If the removed node is the only element in the list, both the
 * first and last node pointers become NULL.
 *
 * @param list Pointer to the linked list.
 * @param out_value Pointer to the destination buffer that receives
 * a copy of the removed element.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if either
 * pointer is NULL, or ATLAS_ERROR_EMPTY if the list contains no
 * elements.
 */
int atlas_list_pop_front(AtlasList *list, void *out_value);

/**
 * @brief Removes and returns the last element of the linked list.
 *
 * Copies the value stored in the last node to the user-provided
 * output buffer, removes the node from the list, and releases its
 * allocated memory.
 *
 * Since the current implementation uses a singly linked list, the
 * operation traverses the list to locate the node preceding the
 * last element before updating the internal links.
 *
 * If the removed node is the only element in the list, both the
 * first and last node pointers become NULL.
 *
 * @param list Pointer to the linked list.
 * @param out_value Pointer to the destination buffer that receives
 * a copy of the removed element.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if either
 * pointer is NULL, or ATLAS_ERROR_EMPTY if the list contains no
 * elements.
 */
int atlas_list_pop_back(AtlasList *list, void *out_value);

/**
 * @brief Retrieves the element stored at the specified index.
 *
 * Traverses the linked list until reaching the requested node,
 * then copies the stored element into the user-provided output
 * buffer.
 *
 * The index is zero-based, where index 0 refers to the first
 * element of the list.
 *
 * @param list Pointer to the linked list.
 * @param out_value Pointer to the destination buffer that receives
 * a copy of the stored element.
 * @param index Zero-based index of the element to retrieve.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if either
 * pointer is NULL, or ATLAS_ERROR_BOUNDS if the index is outside
 * the valid range.
 */
int atlas_list_get(const AtlasList *list, void *out_value, size_t index);

/**
 * @brief Replaces the element stored at the specified index.
 *
 * Traverses the linked list until reaching the requested node,
 * then copies the provided element into the node's internal
 * storage.
 *
 * The index is zero-based, where index 0 refers to the first
 * element of the list.
 *
 * @param list Pointer to the linked list.
 * @param new_value Pointer to the element that will replace the
 * current value stored in the node.
 * @param index Zero-based index of the element to replace.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if either
 * pointer is NULL, or ATLAS_ERROR_BOUNDS if the index is outside
 * the valid range.
 */
int atlas_list_set(AtlasList *list, const void *new_value, size_t index);

/**
 * @brief Returns the number of elements currently stored in the list.
 *
 * Retrieves the current number of elements in the list and stores
 * the result in the location pointed to by `out_value`.
 *
 * @param list Pointer to the linked list.
 * @param out_value Pointer that receives the current list size.
 *
 * @return ATLAS_SUCCESS on success, or ATLAS_ERROR_NULL if either
 * pointer is NULL.
 */
int atlas_list_size(const AtlasList *list, size_t *out_value);

/**
 * @brief Checks whether the linked list is empty.
 *
 * Stores `true` in `out_value` if the list contains no elements,
 * or `false` otherwise.
 *
 * @param list Pointer to the linked list.
 * @param out_value Pointer that receives the result.
 *
 * @return ATLAS_SUCCESS on success, or ATLAS_ERROR_NULL if either
 * pointer is NULL.
 */
int atlas_list_empty(const AtlasList *list, bool *out_value);

/**
 * @brief Retrieves the first element stored in the linked list.
 *
 * Copies the value stored in the first node into the user-provided
 * output buffer without removing the element from the list.
 *
 * @param list Pointer to the linked list.
 * @param out_value Pointer to the destination buffer that receives
 * a copy of the first element.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if either
 * pointer is NULL, or ATLAS_ERROR_EMPTY if the list contains no
 * elements.
 */
int atlas_list_front(const AtlasList *list, void *out_value);

/**
 * @brief Retrieves the last element stored in the linked list.
 *
 * Copies the value stored in the last node into the user-provided
 * output buffer without removing the element from the list.
 *
 * @param list Pointer to the linked list.
 * @param out_value Pointer to the destination buffer that receives
 * a copy of the last element.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if either
 * pointer is NULL, or ATLAS_ERROR_EMPTY if the list contains no
 * elements.
 */
int atlas_list_back(const AtlasList *list, void *out_value);

/**
 * @brief Inserts an element at the specified index.
 *
 * Inserts a new node before the element currently stored at the
 * specified zero-based index, shifting subsequent elements toward
 * the end of the list.
 *
 * If the index is 0, the element is inserted at the beginning of
 * the list. If the index is equal to the current list size, the
 * element is appended to the end of the list.
 *
 * @param list Pointer to the linked list.
 * @param index Zero-based index at which the element will be
 * inserted.
 * @param value Pointer to the element to be copied into the new
 * node.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if either
 * pointer is NULL, ATLAS_ERROR_BOUNDS if the index is outside the
 * valid range, ATLAS_ERROR_OVERFLOW if the node size or list size
 * exceeds the maximum representable value, or ATLAS_ERROR_MEMORY
 * if node allocation fails.
 */
int atlas_list_insert(AtlasList *list, size_t index, const void *value);

/**
 * @brief Removes the element stored at the specified index.
 *
 * Traverses the linked list until reaching the requested
 * zero-based index, copies the stored element into the
 * user-provided output buffer, removes the corresponding node,
 * and releases its allocated memory.
 *
 * @param list Pointer to the linked list.
 * @param index Zero-based index of the element to remove.
 * @param out_value Pointer to the destination buffer that receives
 * a copy of the removed element.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if either
 * pointer is NULL, or ATLAS_ERROR_BOUNDS if the index is outside
 * the valid range.
 */
int atlas_list_erase(AtlasList *list, size_t index, void *out_value);

/**
 * @brief Removes all elements from the linked list.
 *
 * Releases every node currently stored in the list while keeping
 * the list structure itself allocated and ready for future
 * insertions.
 *
 * After this operation, the list becomes empty.
 *
 * @param list Pointer to the linked list.
 *
 * @return ATLAS_SUCCESS on success, or ATLAS_ERROR_NULL if the
 * list pointer is NULL.
 */
int atlas_list_clear(AtlasList *list);

/**
 * @brief Swaps the elements stored at two specified indices.
 *
 * Traverses the linked list until reaching both requested
 * zero-based indices, then exchanges the stored element data
 * between the corresponding nodes.
 *
 * The linked list structure itself is not modified. Only the
 * contents of the selected nodes are exchanged.
 *
 * @param list Pointer to the linked list.
 * @param index_a Zero-based index of the first element.
 * @param index_b Zero-based index of the second element.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if the
 * list pointer is NULL, ATLAS_ERROR_BOUNDS if either index is
 * outside the valid range, or ATLAS_ERROR_MEMORY if temporary
 * memory allocation fails.
 */
int atlas_list_swap(const AtlasList *list, size_t index_a, size_t index_b);

/**
 * @brief Copies elements from a source list to a destination list.
 *
 * Clears any existing elements in the destination list and inserts copies
 * of all nodes from the source list in the same order.
 *
 * Both lists must store elements of the same data type size.
 *
 * @param source Pointer to the source linked list.
 * @param destination Pointer to the destination linked list.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if either
 * pointer is NULL, ATLAS_ERROR_TYPE if element type sizes differ,
 * or the underlying insertion error, including
 * ATLAS_ERROR_OVERFLOW and ATLAS_ERROR_MEMORY.
 */
int atlas_list_copy(const AtlasList *source, AtlasList *destination);

/**
 * @brief Creates a deep copy of a linked list.
 *
 * Allocates a new linked list with the same element type as the
 * source list and copies all stored elements while preserving
 * their original order.
 *
 * The returned list is completely independent from the source.
 * Modifying one list does not affect the other.
 *
 * @param source Pointer to the source linked list.
 *
 * @return Pointer to the newly created cloned list on success,
 * or NULL if the source pointer is NULL, list allocation fails,
 * or any node allocation or insertion operation fails, including
 * arithmetic overflow during node creation.
 */
AtlasList *atlas_list_clone(const AtlasList *source);

/**
 * @brief Searches for an element in the linked list.
 *
 * Traverses the linked list and compares each stored element with
 * the provided value using the user-supplied comparison function.
 *
 * The comparison function must return 0 when the two elements are
 * considered equal.
 *
 * If a matching element is found, its zero-based index is stored
 * in `index_out`.
 *
 * @param list Pointer to the linked list.
 * @param index_out Pointer that receives the index of the first
 * matching element.
 * @param value Pointer to the value to search for.
 * @param comparison Function used to compare a stored element with
 * the provided value.
 *
 * @return ATLAS_SUCCESS if the value is found,
 * ATLAS_ERROR_NULL if any required pointer is NULL,
 * ATLAS_ERROR_EMPTY if the list contains no elements, or
 * ATLAS_ERROR_NOT_FOUND if no matching element is found.
 */
int atlas_list_find(const AtlasList *list, size_t *index_out, const void *value, int (*comparison)(const void *, const void *));

/**
 * @brief Checks whether an element exists in the linked list.
 *
 * Traverses the linked list and compares each stored element with
 * the provided value using the user-supplied comparison function.
 *
 * If a matching element is found, `true` is stored in `out_value`.
 * If the entire list is traversed without finding a match, `false`
 * is stored in `out_value`.
 *
 * @param list Pointer to the linked list.
 * @param out_value Pointer that receives the result.
 * @param value Pointer to the value to search for.
 * @param comparison Function used to compare a stored element with
 * the provided value.
 *
 * @return ATLAS_SUCCESS if the search is completed,
 * ATLAS_ERROR_NULL if any required pointer is NULL, or
 * ATLAS_ERROR_EMPTY if the list contains no elements.
 */
int atlas_list_contains(const AtlasList *list, bool *value_out, const void *value, int (*comparison)(const void *, const void *));

/**
 * @brief Reverses the order of all elements in the linked list.
 *
 * Reverses the linked structure by updating the next-node pointers
 * of every node without modifying the stored element data.
 *
 * The first node becomes the last node, and the last node becomes
 * the first node while preserving the integrity of the linked list.
 *
 * @param list Pointer to the linked list.
 *
 * @return ATLAS_SUCCESS on success, ATLAS_ERROR_NULL if the list
 * pointer is NULL, or ATLAS_ERROR_EMPTY if the list contains no
 * elements.
 */
int atlas_list_reverse(AtlasList *list);

#endif