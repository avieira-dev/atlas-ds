# **Generic Deque (`void*`)**

A **Generic Deque** (`AtlasDeque`) is a type-agnostic double-ended queue that stores elements of any type through dynamically allocated nodes.

A deque (*double-ended queue*) allows insertion and removal at both ends of the structure, combining the behavior of a stack and a queue in a single container.

Unlike dynamic arrays, the AtlasDS deque stores each element in an independently allocated node connected through pointers. This allows the deque to grow dynamically without requiring contiguous memory reallocation.

The implementation uses a **doubly linked structure**, where each node stores a pointer to the previous element, a pointer to the next element, and a flexible memory region containing the element data.

> [!IMPORTANT]  
> The deque module implements its complete planned API, covering lifecycle management, insertion, removal, element access, state queries, and clearing.

---

## **Table of Contents**

- [Conceptual Structure](#conceptual-structure)
- [Memory Layout](#memory-layout)
- [Current AtlasDS Implementation](#current-atlasds-implementation)
- [Implemented API](#implemented-api)
    - [`atlas_deque_create()`](#atlas_deque_create)
    - [`atlas_deque_destroy()`](#atlas_deque_destroy)
    - [`atlas_deque_push_front()`](#atlas_deque_push_front)
    - [`atlas_deque_push_back()`](#atlas_deque_push_back)
    - [`atlas_deque_pop_front()`](#atlas_deque_pop_front)
    - [`atlas_deque_pop_back()`](#atlas_deque_pop_back)
    - [`atlas_deque_front()`](#atlas_deque_front)
    - [`atlas_deque_back()`](#atlas_deque_back)
    - [`atlas_deque_size()`](#atlas_deque_size)
    - [`atlas_deque_empty()`](#atlas_deque_empty)
    - [`atlas_deque_clear()`](#atlas_deque_clear)
- [Safety Guarantees](#safety-guarantees)
- [Responsibilities](#responsibilities)
- [Complexity](#complexity)
- [Applications](#applications)
- [Usage Example](#usage-example)

---

## **Conceptual Structure**

A deque is a linear data structure that allows elements to be inserted and removed at both ends.

Elements may be inserted or removed at the **front** and at the **back**:

```
  FRONT                           BACK
    |                              |
    ▼                              ▼
+---------+    +---------+    +---------+
| Element | ⇄  | Element | ⇄  | Element |
+---------+    +---------+    +---------+
    |                              |
    ▼                              ▼
  NULL                           NULL
```

The AtlasDS implementation stores the metadata required to manage the deque independently of the stored element type.

The `AtlasDeque` structure maintains four pieces of metadata:

- `type_size` (`size_t`): size in bytes of each stored element
- `deque_size` (`size_t`): number of elements currently stored in the deque
- `front_element` (`AtlasDequeElement*`): pointer to the first element in the deque
- `back_element` (`AtlasDequeElement*`): pointer to the last element in the deque

Each `AtlasDequeElement` contains:

- `previous_element` (`AtlasDequeElement*`): pointer to the previous element in the deque
- `next_element` (`AtlasDequeElement*`): pointer to the next element in the deque
- `data` (`unsigned char[]`): flexible storage area containing the element bytes

The two link pointers allow the deque to be traversed in both directions. Keeping both `front_element` and `back_element` pointers allows insertion and removal operations to access either end directly.

The deque maintains the following structural invariants.

When the deque is empty:

```c
deque_size == 0
front_element == NULL
back_element == NULL
```

When the deque contains elements:

```c
deque_size > 0
front_element != NULL
back_element != NULL
front_element->previous_element == NULL
back_element->next_element == NULL
```

These invariants ensure that the deque always has a consistent representation of its empty and non-empty states.

---

## Memory Layout

Unlike a dynamic array, the deque does not require all elements to occupy a contiguous memory region.

Each element is stored inside an independently allocated node:

```
front_element                                         back_element
      |                                                     |
      ▼                                                     ▼
+------------------+    +------------------+    +------------------+
| previous_element |    | previous_element |    | previous_element |
|      (NULL)      | ◀──|                  | ◀──|                  |
+------------------+    +------------------+    +------------------+
|   next_element   | ──▶|   next_element   | ──▶|   next_element   |
|                  |    |                  |    |      (NULL)      |
+------------------+    +------------------+    +------------------+
|   element data   |    |   element data   |    |   element data   |
+------------------+    +------------------+    +------------------+
```

Each node contains both its linkage information and its element data.

The element storage uses a **flexible array member**:

```c
unsigned char data[];
```

This allows the node allocation to contain both the node metadata and the exact number of bytes required for the stored element.

The required allocation size for a node is conceptually:

```c
sizeof(AtlasDequeElement) + type_size
```

The deque itself stores pointers to both the first and last elements.

> [!NOTE]  
> The deque does not allocate element storage during creation. Memory for individual elements is allocated only when nodes are inserted into the deque.

---

## Current AtlasDS Implementation

The AtlasDS deque provides a generic, doubly linked implementation with complete support for its planned public API.

Current capabilities include:

- Generic type-agnostic storage using raw bytes
- Explicit element size tracking (`type_size`)
- Dynamically allocated node-based storage
- Doubly linked node structure
- Front and back element tracking
- Empty deque initialization
- Deque size tracking
- Safe deque destruction
- Complete cleanup of all allocated nodes
- Double-pointer destruction to prevent dangling pointers
- Validation of invalid element sizes
- Validation of NULL pointers
- Allocation failure handling
- Element insertion at the front (`push_front`)
- Element insertion at the back (`push_back`)
- Element removal from the front (`pop_front`)
- Element removal from the back (`pop_back`)
- Front element access without removal (`front`)
- Back element access without removal (`back`)
- Deque size query (`size`)
- Empty-state query (`empty`)
- Deque clearing while preserving the deque structure (`clear`)
- Deque reuse after clearing
- Generic storage and retrieval of user-defined structures
- Automated tests covering all implemented public APIs

The implementation maintains the structural invariants required by a doubly linked deque throughout its supported operations..

---

## Implemented API

The public API provides the following operations:

```c
AtlasDeque *atlas_deque_create(size_t type_size);

int atlas_deque_destroy(AtlasDeque **ptr_atlas_deque);

int atlas_deque_push_front(AtlasDeque *deque, const void *value);

int atlas_deque_push_back(AtlasDeque *deque, const void *value);

int atlas_deque_pop_front(AtlasDeque *deque, void *out_value);

int atlas_deque_pop_back(AtlasDeque *deque, void *out_value);

int atlas_deque_front(const AtlasDeque *deque, void *out_value);

int atlas_deque_back(const AtlasDeque *deque, void *out_value);

int atlas_deque_size(const AtlasDeque *deque, size_t *out_value);

int atlas_deque_empty(const AtlasDeque *deque, bool *out_value);

int atlas_deque_clear(AtlasDeque *deque);
```

### `atlas_deque_create()`

Creates and initializes an empty generic deque.

The `type_size` parameter defines the number of bytes required to store each element.

The function:

- Validates that `type_size` is greater than zero
- Allocates the deque structure
- Stores the element size
- Initializes the deque size to zero
- Initializes the front element pointer to `NULL`
- Initializes the back element pointer to `NULL`

> [!IMPORTANT]  
> The `type_size` parameter must be greater than zero. Passing `0` causes deque creation to fail and the function returns `NULL`.

The deque structure is allocated, but no element nodes are allocated during creation.

### `atlas_deque_destroy()`

Destroys the deque and releases all memory associated with it.

The function receives a pointer to the user's `AtlasDeque` pointer:

```c
AtlasDeque **ptr_atlas_deque
```

This allows the implementation to invalidate the caller's pointer after releasing the allocated memory.

The destruction process is:

1. Validate the pointer to the deque pointer
2. Validate the referenced deque
3. Traverse the deque from the front element
4. Store the next element before releasing the current node
5. Release every allocated node
6. Release the deque structure itself
7. Set the caller's pointer to `NULL`

If either the provided pointer or the referenced deque is `NULL`, the function returns `ATLAS_ERROR_NULL`.

### `atlas_deque_push_front()`

Inserts a copy of an element at the front of the deque.

The function:

- Validates the deque and value pointers
- Allocates a new node for the element
- Copies the element bytes into the node's data storage
- Links the new node before the current front element
- Updates the front pointer
- Updates the back pointer when inserting into an empty deque
- Increments the deque size

If the deque is empty, the new node becomes both the front and back element.

> [!NOTE]  
> The function returns `ATLAS_ERROR_OVERFLOW` if the node allocation size or the deque element counter would overflow. In either case, the deque remains unchanged.

### `atlas_deque_push_back()`

Inserts a copy of an element at the back of the deque.

The function:

- Validates the deque and value pointers
- Allocates a new node for the element
- Copies the element bytes into the node's data storage
- Links the new node after the current back element
- Updates the back pointer
- Updates the front pointer when inserting into an empty deque
- Increments the deque size

If the deque is empty, the new node becomes both the front and back element.

> [!NOTE]  
> The function returns `ATLAS_ERROR_OVERFLOW` if the node allocation size or the deque element counter would overflow. In either case, the deque remains unchanged.

### `atlas_deque_pop_front()`

Removes the element at the front of the deque and copies its value into the provided output buffer.

The function:

- Validates the deque and output buffer pointers
- Checks whether the deque contains elements
- Stores a reference to the current front element
- Updates the front pointer to the next element
- Resets the new front element's previous pointer to `NULL`
- Sets both front and back pointers to `NULL` when removing the only element
- Copies the removed element's data into the output buffer
- Releases the removed node's allocated memory
- Decrements the deque size

If the deque is empty, the function returns `ATLAS_ERROR_EMPTY`.

If either the deque or output buffer is `NULL`, the function returns `ATLAS_ERROR_NULL`.

> [!IMPORTANT]
> The `out_value` parameter must point to a writable buffer with at least `type_size` bytes.

### `atlas_deque_pop_back()`

Removes the element at the back of the deque and copies its value into the provided output buffer.

The function:

- Validates the deque and output buffer pointers
- Checks whether the deque contains elements
- Stores a reference to the current back element
- Updates the back pointer to the previous element
- Resets the new back element's next pointer to `NULL`
- Sets both front and back pointers to `NULL` when removing the only element
- Copies the removed element's data into the output buffer
- Releases the removed node's allocated memory
- Decrements the deque size

If the deque is empty, the function returns `ATLAS_ERROR_EMPTY`.

If either the deque or output buffer is `NULL`, the function returns `ATLAS_ERROR_NULL`.

> [!IMPORTANT]
> The `out_value` parameter must point to a writable buffer with at least `type_size` bytes.

### `atlas_deque_front()`

Copies the value of the front element into the provided output buffer without removing it.

The function:

- Validates the deque and output buffer pointers
- Checks whether the deque contains elements
- Copies the front element's data into the output buffer

If the deque is empty, the function returns `ATLAS_ERROR_EMPTY`.

If either the deque or output buffer is `NULL`, the function returns `ATLAS_ERROR_NULL`.

> [!NOTE]  
> This operation does not modify the deque or its elements.

### `atlas_deque_back()`

Copies the value of the back element into the provided output buffer without removing it.

The function:

- Validates the deque and output buffer pointers
- Checks whether the deque contains elements
- Copies the back element's data into the output buffer

If the deque is empty, the function returns `ATLAS_ERROR_EMPTY`.

If either the deque or output buffer is `NULL`, the function returns `ATLAS_ERROR_NULL`.

> [!NOTE]  
> This operation does not modify the deque or its elements.

### `atlas_deque_size()`

Retrieves the current number of elements stored in the deque.

The function receives a pointer to a `size_t` output variable:

```C
size_t *out_value
```

The function:

- Validates the deque and output pointer
- Copies the current deque size into the output variable

If either the deque or output pointer is `NULL`, the function returns `ATLAS_ERROR_NULL`.

### `atlas_deque_empty()`

Checks whether the deque contains any elements.

The function receives a pointer to a `bool` output variable:

```c
bool *out_value
```

The function:

- Validates the deque and output pointer
- Sets the output variable to true when the deque is empty
- Sets the output variable to false when the deque contains elements

If either the deque or output pointer is `NULL`, the function returns `ATLAS_ERROR_NULL`.

### `atlas_deque_clear()`

Removes all elements from the deque while preserving the deque structure itself.

The function:

- Validates the deque pointer
- Traverses the deque and releases every allocated node
- Resets the front element pointer to NULL
- Resets the back element pointer to NULL
- Resets the deque size to zero

If the deque pointer is `NULL`, the function returns `ATLAS_ERROR_NULL`.

> [!NOTE]  
> Unlike `atlas_deque_destroy()`, this operation does not release the deque structure. The deque remains valid and can be reused for subsequent insertions
---

## Safety Guarantees

Because the deque uses generic raw memory and manual dynamic allocation, the implementation performs explicit runtime validation where appropriate.

Current safety mechanisms include:

- NULL pointer validation
- Invalid element size validation
- Allocation failure handling
- Empty-deque operation validation
- Safe destruction of allocated nodes
- Complete cleanup during destruction
- Complete cleanup during clearing
- Pointer invalidation after destruction
- Preservation of structural invariants during insertion and removal
- Output buffer validation
- Node allocation size overflow protection
- Element counter overflow protection
- Node pointer initialization during element creation

---

## Responsibilities

Using a generic deque requires the caller to provide correct type information and manage the lifetime of the deque correctly.

Core responsibilities currently include:

- Providing a valid element size (`type_size`) during creation
- Ensuring `type_size` represents the actual size of the elements that will be stored
- Checking whether deque creation succeeded
- Destroying deques when they are no longer required
- Passing valid deque pointers to public operations
- Providing writable output buffers with at least `type_size` bytes when using `pop_front`, `pop_back`, `front`, and `back`
- Providing valid output pointers for `size` and `empty`
- Checking operation return codes to handle empty-deque and invalid-argument conditions

> [!IMPORTANT]  
> AtlasDS stores raw bytes and cannot determine whether a caller-provided pointer actually refers to a buffer large enough to hold the requested data.

Incorrect usage of generic raw-memory structures may result in:

- Memory corruption
- Invalid memory access
- Undefined behavior
- Incorrect interpretation of stored bytes
- Dangling pointers

AtlasDS intentionally exposes these responsibilities to demonstrate how manually managed generic data structures operate internally.

---

## Complexity

| Operation                          | Complexity |
|:-----------------------------------|:-----------|
| Creation (`create`)                | O(1)       |
| Destruction (`destroy`)            | O(n)       |
| Insertion at front (`push_front`)  | O(1)       |
| Insertion at back (`push_back`)    | O(1)       |
| Removal from front (`pop_front`)   | O(1)       |
| Removal from back (`pop_back`)     | O(1)       |
| Front access (`front`)             | O(1)       |
| Back access (`back`)               | O(1)       |
| Size query (`size`)                | O(1)       |
| Empty-state query (`empty`)        | O(1)       |
| Clear (`clear`)                    | O(n)       |

> [!NOTE]  
> Deque creation performs a constant amount of work because only the deque metadata is allocated and initialized.

> [!NOTE]  
> Deque destruction traverses every allocated node to release its memory, resulting in O(n) time complexity, where `n` is the number of stored elements.

> [!NOTE]  
> The `front`, `back`, `size`, and `empty` operations perform a constant amount of work because they access stored metadata or a directly referenced node.
>
> The `clear` operation traverses every allocated node to release its memory, resulting in O(n) time complexity, where `n` is the number of stored elements.

---

## Applications

Deques are commonly used as building blocks for:

- Sliding window algorithms
- Work-stealing schedulers
- Undo/redo history with bounded size
- Palindrome checking
- Breadth-first search variants (0-1 BFS)
- Buffer management
- Task scheduling

Deques are particularly useful when elements must be inserted and removed efficiently at both ends of the structure.

---

## Usage Example

The following example demonstrates the deque lifecycle, insertion, element access, state queries, removal, and clearing operations.

```c
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#include "atlas/deque.h"
#include "atlas/status.h"

int main(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first_value = 10;
    int second_value = 20;
    int output_value;

    size_t deque_size;
    bool is_empty;

    if (atlas_deque_push_front(deque, &first_value) != ATLAS_SUCCESS ||
        atlas_deque_push_back(deque, &second_value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_front(deque, &output_value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    printf("Front: %d\n", output_value);

    if (atlas_deque_back(deque, &output_value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    printf("Back: %d\n", output_value);

    if (atlas_deque_size(deque, &deque_size) != ATLAS_SUCCESS ||
        atlas_deque_empty(deque, &is_empty) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    printf("Size: %zu\n", deque_size);
    printf("Empty: %s\n", is_empty ? "true" : "false");

    if (atlas_deque_pop_front(deque, &output_value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    printf("Removed: %d\n", output_value);

    if (atlas_deque_clear(deque) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_empty(deque, &is_empty) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    printf("Empty after clear: %s\n", is_empty ? "true" : "false");

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}
```