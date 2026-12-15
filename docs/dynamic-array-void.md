# Generic Dynamic Array (`Void*`)

A **Generic Dynamic Array** (`AtlasArrayVoid`) is a type-agnostic data structure that stores elements of any type in a contiguous block of memory.

Unlike the specialized integer implementation, this version stores raw bytes and relies on explicit element size tracking (`type_size`) together with manual address calculation to provide generic behavior in pure C.

---

## Table of Contents

- [Conceptual Structure](#conceptual-structure)
- [Memory Layout](#memory-layout)
- [Current AtlasDS Implementation](#current-atlasds-implementation)
    - [Currently Implemented API](#currently-implemented-api)
- [Safety Guarantees](#safety-guarantees)
- [Responsibilities](#responsibilities)
- [Complexity](#complexity)
- [Applications](#applications)
- [Usage Example](#usage-example)

---

## Conceptual Structure

The generic dynamic array stores all metadata required to manage a contiguous memory buffer independently of the element type.

The structure is composed of four main components:

- **data** (`void*`): pointer to the contiguous storage buffer
- **type_size** (`size_t`): size in bytes of a single element
- **size** (`size_t`): number of elements currently stored
- **capacity** (`size_t`): maximum number of elements that can be stored before reallocation becomes necessary

> [!NOTE]  
> The total number of allocated bytes is calculated as: `capacity * type_size`

---

## Memory Layout

Because `data` is stored as a `void*`, the compiler cannot perform pointer arithmetic directly.

To access an element at a given index, the byte offset must be calculated manually:

> address = data + (index * type_size)

In practice, the base pointer is first converted to a byte pointer (such as unsigned char*) before the offset is applied.

Data movement between elements is performed through standard memory-copy operations such as `memcpy`, allowing the container to work with arbitrary object representations that can safely be copied byte-by-byte.

> [!IMPORTANT]  
> Since pointer arithmetic is not defined for `void*`, AtlasDS internally converts the base pointer to `char*`, allowing address calculations to be performed one byte at a time.

---

## Current AtlasDS Implementation

The current implementation focuses on building a safe and reliable foundation for future generic operations.

Current capabilities include:

- Manual allocation of the control structure and storage buffer
- Explicit element size tracking (`type_size`)
- Contiguous raw memory storage
- Safe lifecycle management (`create` / `destroy`)
- Automatic minimum-capacity fallback
- Defensive NULL validation
- Memory leak prevention during allocation failures
- Automatic capacity growth during insertion
- Manual capacity reservation (`reserve`)
- Logical clearing without deallocation (`clear`)
- Capacity reduction to fit current size (`shrink_to_fit`)
- Size queries (`size`)
- Capacity queries (`capacity`)
- Empty-state queries (`empty`)
- Indexed element access (`get`)
- Indexed element mutation (`set`)
- First element access (`front`)
- Last element access (`back`)
- Stack-like insertion (`push`)
- Stack-like removal (`pop`)
- Indexed insertion (`insert`)
- Indexed removal (`erase`)
- Element swapping (`swap`)
- Array copying (`copy`)
- Deep cloning (`clone`)
- Element lookup using user-provided comparison (`find`)
- Membership checking using user-provided comparison (`contains`)
- Bounds-checked indexed access
- Automated tests

### Currently Implemented API

```c
AtlasArrayVoid *atlas_array_void_create(size_t type_size, size_t initial_capacity);

int atlas_array_void_destroy(AtlasArrayVoid **ptr_atlas_array_void);

int atlas_array_void_push(AtlasArrayVoid *arr, const void *value);

int atlas_array_void_get(const AtlasArrayVoid *arr, size_t index, void *out_value);

int atlas_array_void_set(AtlasArrayVoid *arr, size_t index, const void *new_value);

int atlas_array_void_pop(AtlasArrayVoid *arr, void *out_value);

int atlas_array_void_size(const AtlasArrayVoid *arr, size_t *out_value);

int atlas_array_void_capacity(const AtlasArrayVoid *arr, size_t *out_value);

int atlas_array_void_empty(const AtlasArrayVoid *arr, bool *out_value);

int atlas_array_void_front(const AtlasArrayVoid *arr, void *out_value);

int atlas_array_void_back(const AtlasArrayVoid *arr, void *out_value);

int atlas_array_void_reserve(AtlasArrayVoid *arr, size_t new_capacity);

int atlas_array_void_clear(AtlasArrayVoid *arr);

int atlas_array_void_shrink_to_fit(AtlasArrayVoid *arr);

int atlas_array_void_insert(AtlasArrayVoid *arr, size_t index, const void *value);

int atlas_array_void_erase(AtlasArrayVoid *arr, size_t index);

bool atlas_array_void_find(const AtlasArrayVoid *arr, size_t *index_out, const void *value, int (*compare)(const void *, const void *));

bool atlas_array_void_contains(const AtlasArrayVoid *arr, const void *value, int (*compare)(const void *, const void *));

int atlas_array_void_swap(AtlasArrayVoid *arr, size_t index_a, size_t index_b);

int atlas_array_void_copy(const AtlasArrayVoid *src, AtlasArrayVoid *dest);

AtlasArrayVoid *atlas_array_void_clone(const AtlasArrayVoid *src);
```

> [!IMPORTANT]  
> The `type_size` parameter must be greater than zero. Passing `0` causes creation to fail and the function returns `NULL`.

> [!NOTE]  
> If `initial_capacity` is `0`, the array is created with a capacity of `ATLAS_ARRAY_VOID_STANDARD_CAPACITY` elements.

> [!NOTE]  
> The `destroy()` function uses a double pointer to safely invalidate the caller's pointer after releasing the allocated memory.

> [!NOTE]    
> Both `get()` and `set()` validate the requested index against the current logical size (`size`), not the allocated capacity, preventing access to uninitialized memory. Out-of-range indices return `ATLAS_ERROR_BOUNDS`.

> [!NOTE]  
> The metadata operations (`size`, `capacity`, and `empty`) are constant-time (`O(1)`) queries that never modify the container and simply expose its current logical state.

> [!NOTE]  
> The `front()` and `back()` operations return copies of the first and last stored elements, respectively. Both functions validate that the array is not empty before accessing the internal storage, returning `ATLAS_ERROR_EMPTY` otherwise.

> [!NOTE]  
> `reserve()` increases the storage capacity only when the requested capacity is greater than the current one. Requests for smaller or equal capacities perform no operation and still return `ATLAS_SUCCESS`.

> [!NOTE]  
> `clear()` removes all stored elements by resetting the logical size to zero while preserving the allocated storage capacity for future insertions.

> [!NOTE]  
> `shrink_to_fit()` reduces the allocated storage capacity to match the current logical size. If the array is empty, the capacity becomes `ATLAS_ARRAY_VOID_STANDARD_CAPACITY`.

> [!NOTE]  
> `insert()` inserts an element at the specified index, shifting all subsequent elements one position to the right while preserving contiguous storage. Insertion at `size` is equivalent to appending a new element. An index greater than `size` returns `ATLAS_ERROR_BOUNDS`.

> [!NOTE]  
> `erase()` removes the element at the specified index and shifts all subsequent elements one position to the left, preserving contiguous storage. An index greater than or equal to `size` returns `ATLAS_ERROR_BOUNDS`.

> [!NOTE]  
> `swap()` exchanges the elements stored at two valid indices. If both indices are identical, no operation is performed and the function still returns `ATLAS_SUCCESS`.

> [!NOTE]  
> `copy()` copies all stored elements from one generic dynamic array to another. If necessary, the destination array is automatically resized before the elements are copied. Both arrays must store elements with the same `type_size`, otherwise the operation returns `ATLAS_ERROR_TYPE`. Self-copy operations (`src == dest`) are a no-op and return `ATLAS_SUCCESS`.

> [!NOTE]  
> `clone()` creates a new generic dynamic array with the same element size and capacity as the source array, then copies all stored elements into the newly allocated container.

> [!NOTE]  
> `find()` searches for an element using the user-provided comparison function. The comparison callback must return `0` when the elements are considered equal and a non-zero value otherwise. If a matching element is found, the function stores its index in the provided output variable.

> [!NOTE]  
> `contains()` checks whether an element exists in the array using the user-provided comparison function. Unlike `find()`, it only reports whether a matching element exists and does not return the element position.

---

## Safety Guarantees

Since `void*` removes compile-time type information, the implementation includes defensive runtime validation to improve robustness.

Implemented safety mechanisms include:

- NULL pointer validation
- Ordered NULL pointer validation during destruction
- Safe destruction using double pointers
- Allocation failure handling
- Memory leak prevention during initialization
- Safe automatic resizing
- Idempotent capacity reservation
- Safe logical clearing without deallocation
- Safe capacity shrinking
- Safe array copying with element-size validation
- Safe deep cloning with automatic cleanup on failure
- Safe metadata queries (`size`, `capacity`, `empty`)
- Bounds-checked access for indexed operations (`get` / `set`)
- Bounds-checked insertion (`insert`)
- Bounds-checked removal (`erase`)
- Bounds-checked element swapping (`swap`)
- Empty-array validation for `pop`, `front`, and `back` operations
- Valid comparison callback validation for search operations (`find` / `contains`)
- Safe element lookup through user-defined comparison logic
- Allocation size overflow protection
- Capacity calculation overflow protection

> [!NOTE]  
> These checks are designed to improve stability and predictability while manipulating raw memory.

---

## Responsibilities

Using a generic dynamic array requires explicit memory management and correct type information.

Core responsibilities include:

- Providing the correct element size (`type_size`) during creation
- Allocation (`malloc`)
- Reallocation (`realloc`)
- Deallocation (`free`)
- Providing valid output buffers for metadata queries (`size`, `capacity`, and `empty`)
- Providing a valid index and output buffer when using `get()`
- Providing a valid index and source object address when using `set()`
- Providing a valid destination buffer when using `front()` or `back()`
- Providing valid object addresses when using `push()`
- Providing a valid destination buffer when using `pop()`
- Providing a valid index and source object address when using `insert()`
- Providing a valid index when using `erase()`
- Providing two valid indices when using `swap()`
- Providing compatible source and destination arrays when using `copy()`
- Providing a valid comparison function when using `find()` or `contains()`
- Ensuring the comparison function correctly interprets the stored element type
- Ensuring the comparison function returns `0` for equal elements and a non-zero value for different elements
- Providing a valid array when using `reserve()`
- Providing a valid array when using `clear()`
- Providing a valid array when using `shrink_to_fit()`
- Destroying arrays created by `clone()` when they are no longer needed

Incorrect usage may lead to:

- Memory corruption
- Invalid memory access
- Undefined behavior
- Dangling pointers

AtlasDS intentionally exposes these responsibilities to help developers understand how generic containers operate internally.

---

## Complexity

| **Operation**            | **Complexity**  |
|:-------------------------|:----------------|
| Creation (`create`)      | O(1)            |
| Destruction (`destroy`)  | O(1)            |
| Size (`size`)            | O(1)            |
| Capacity (`capacity`)    | O(1)            |
| Empty (`empty`)          | O(1)            |
| Access (`get`)           | O(1)            |
| Mutation (`set`)         | O(1)            |
| Front (`front`)          | O(1)            |
| Back (`back`)            | O(1)            |
| Insertion (`push`)       | O(1) amortized  |
| Removal (`pop`)          | O(1)            |
| Insertion (`insert`)     | O(n) worst-case |
| Removal (`erase`)        | O(n) worst-case |
| Reserve (`reserve`)      | O(n)            |
| Swap (`swap`)            | O(1)            |
| Copy (`copy`)            | O(n)            |
| Clone (`clone`)          | O(n)            |
| Find (`find`)            | O(n)            |
| Contains (`contains`)    | O(n)            |
| Clear (`clear`)          | O(1)            |
| Shrink (`shrink_to_fit`) | O(n)            |

> [!NOTE]  
> Creation performs memory allocation proportional to the requested capacity because the storage buffer is allocated during initialization.   
> Likewise, `reserve()` and `shrink_to_fit()` may perform memory reallocation and therefore have linear complexity with respect to the number of stored bytes.  
> The `insert()` and `erase()` operations have `O(n)` worst-case complexity because they may need to shift subsequent elements to preserve contiguous storage.  
> The `copy()` and `clone()` operations are also linear because they copy all stored elements.  
> The `find()` and `contains()` operations have linear complexity because they may need to compare the searched value against every stored element until a match is found or the entire array has been traversed.

---

## Applications

Generic dynamic arrays are commonly used as the foundation for many low-level systems, including:

- Generic collections
- Serialization buffers
- Binary data processing
- Runtime object storage
- Custom allocators
- Entity-component systems (ECS)
- Systems programming

Generic dynamic arrays are often the underlying storage mechanism for higher-level containers such as vectors, stacks, queues, and hash tables.

---

## Usage Example

> The API may evolve as the project is under active development.

```c
#include <atlas/array_void.h>

#include <stdbool.h>
#include <stdio.h>

int compare_int(const void *a, const void *b) {
    const int *value_a = a;
    const int *value_b = b;

    if (*value_a != *value_b) {
        return 1;
    }

    return 0;
}

int main(void) {
    AtlasArrayVoid *arr = atlas_array_void_create(sizeof(int), 2);

    if (!arr) {
        return 1;
    }

    atlas_array_void_reserve(arr, 10);

    int a = 10;
    int b = 20;
    int c = 30;

    atlas_array_void_push(arr, &a);
    atlas_array_void_push(arr, &b);
    atlas_array_void_push(arr, &c);

    int inserted = 15;
    atlas_array_void_insert(arr, 1, &inserted);

    atlas_array_void_swap(arr, 0, 2);

    atlas_array_void_erase(arr, 2);

    int retrieved_value = 0;

    if (atlas_array_void_get(arr, 1, &retrieved_value) != 0) {
        atlas_array_void_destroy(&arr);
        return 1;
    }

    printf("Value at index 1: %d\n", retrieved_value);

    int new_value = 50;
    atlas_array_void_set(arr, 1, &new_value);

    AtlasArrayVoid *clone = atlas_array_void_clone(arr);

    if (!clone) {
        atlas_array_void_destroy(&arr);
        return 1;
    }

    AtlasArrayVoid *copy = atlas_array_void_create(sizeof(int), 1);

    if (!copy) {
        atlas_array_void_destroy(&clone);
        atlas_array_void_destroy(&arr);
        return 1;
    }

    if (atlas_array_void_copy(arr, copy) != 0) {
        atlas_array_void_destroy(&copy);
        atlas_array_void_destroy(&clone);
        atlas_array_void_destroy(&arr);
        return 1;
    }

    size_t found_index = 0;
    int search_value = 20;

    if (atlas_array_void_find(arr, &found_index, &search_value, compare_int)) {
        printf("Value found at index: %zu\n", found_index);
    }

    if (atlas_array_void_contains(arr, &search_value, compare_int)) {
        printf("Value exists in array\n");
    }

    int removed_value = 0;

    if (atlas_array_void_pop(arr, &removed_value) != 0) {
        atlas_array_void_destroy(&copy);
        atlas_array_void_destroy(&clone);
        atlas_array_void_destroy(&arr);
        return 1;
    }

    printf("Popped value: %d\n", removed_value);

    size_t size = 0;
    size_t capacity = 0;
    bool empty = false;

    atlas_array_void_size(arr, &size);
    atlas_array_void_capacity(arr, &capacity);
    atlas_array_void_empty(arr, &empty);

    printf("Size: %zu\n", size);
    printf("Capacity: %zu\n", capacity);
    printf("Empty: %s\n", empty ? "true" : "false");

    int first = 0;
    int last = 0;

    if (atlas_array_void_front(arr, &first) == 0) {
        printf("First: %d\n", first);
    }

    if (atlas_array_void_back(arr, &last) == 0) {
        printf("Last: %d\n", last);
    }

    atlas_array_void_clear(arr);

    atlas_array_void_shrink_to_fit(arr);

    atlas_array_void_destroy(&copy);
    atlas_array_void_destroy(&clone);
    atlas_array_void_destroy(&arr);

    return 0;
}
```