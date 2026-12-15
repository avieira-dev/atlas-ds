# Dynamic Array

A **Dynamic Array** is a data structure that stores elements in contiguous memory and supports **runtime resizing**.

Unlike fixed-size arrays in C, Dynamic Arrays can grow dynamically through heap reallocation as more elements are inserted.

The AtlasDS implementation focuses on exposing the low-level mechanics behind dynamic storage systems, emphasizing explicit memory management and predictable runtime behavior.

---

## Table of Contents

- [Conceptual Structure](#conceptual-structure)
- [Resizing Strategy](#resizing-strategy)
- [Current AtlasDS Implementation](#current-atlasds-implementation)
    - [Currently Implemented API](#currently-implemented-api)
- [Safety Guarantees](#safety-guarantees)
- [Responsibilities](#responsibilities)
- [Complexity](#complexity)
- [Applications](#applications)
- [Usage Example](#usage-example)

---

## Conceptual Structure

The current AtlasDS Dynamic Array implementation is specialized for the `int` type.

The structure is composed of three main components:

- **data (`int*`)**: pointer to the contiguous memory block where elements are stored
- **size (`size_t`)**: number of elements currently stored in the array
- **capacity (`size_t`)**: total number of elements that can be stored before reallocation becomes necessary

> [!NOTE]
> When `size == capacity`, the internal buffer must be resized.

---

## Resizing Strategy

Resizing is performed through **memory reallocation** using `realloc`.

The current implementation uses an **exponential growth strategy**:

- When the array becomes full, its capacity is doubled

Example:

```text
capacity: 2 -> 4 -> 8 -> 16
```

This strategy reduces the frequency of reallocations and helps maintain efficient insertion performance.

AtlasDS also provides explicit capacity management via `reserve()`, enabling manual preallocation of memory in addition to the automatic growth strategy used by `push()`.

> [!NOTE]  
> Dynamic Arrays provide amortized constant-time insertion.    
> Amortized O(1) means that although some insertions trigger expensive reallocations, the average insertion cost remains constant over multiple operations.

---

## Current AtlasDS Implementation

The current implementation focuses on fundamental low-level concepts, including:

- Manual memory allocation and deallocation
- Dynamic resizing using exponential growth
- Contiguous memory storage
- Safe lifecycle management (`create` / `destroy`)
- Element insertion using append semantics (`push`)
- Indexed element insertion using `insert`
- Indexed element removal using `erase`
- Indexed element swapping using `swap`
- Array-to-array copying using `copy`
- Independent array duplication using `clone`
- Linear search using `find`
- Membership queries using `contains`
- Indexed element mutation using `set`
- Element removal using stack-like semantics (`pop`)
- Bounds-checked indexed access
- Runtime size and capacity tracking
- Manual capacity control via `reserve`
- Manual capacity reduction via `shrink_to_fit`
- Logical reset operations using `clear`
- Empty-state queries using `empty`
- First-element access using `front`
- Last-element access using `back`
- Buffer reuse without reallocation
- Defensive NULL validation
- Automated runtime testing using CMake

### Currently Implemented API

```c
AtlasArray *atlas_array_create(size_t initial_capacity);

void atlas_array_destroy(AtlasArray **ptr_atlas_array);

int atlas_array_push(AtlasArray *arr, int value);

int atlas_array_get(const AtlasArray *arr, size_t index, int *out_value);

int atlas_array_set(AtlasArray *arr, size_t index, int new_value);

size_t atlas_array_size(const AtlasArray *arr);

size_t atlas_array_capacity(const AtlasArray *arr);

int atlas_array_pop(AtlasArray *arr, int *out_value);

int atlas_array_reserve(AtlasArray *arr, size_t new_capacity);

int atlas_array_clear(AtlasArray *arr);

int atlas_array_shrink_to_fit(AtlasArray *arr);

int atlas_array_empty(const AtlasArray *arr, bool *empty);

int atlas_array_front(const AtlasArray *arr, int *out_value);

int atlas_array_back(const AtlasArray *arr, int *out_value);

int atlas_array_insert(AtlasArray *arr, size_t index, int value);

int atlas_array_erase(AtlasArray *arr, size_t index);

int atlas_array_find(const AtlasArray *arr, size_t *index_out, int value);

int atlas_array_contains(const AtlasArray *arr, bool *contains, int value);

int atlas_array_swap(AtlasArray *arr, size_t index_a, size_t index_b);

int atlas_array_copy(const AtlasArray *src, AtlasArray *dest);

AtlasArray *atlas_array_clone(const AtlasArray *src);
```

> [!IMPORTANT]  
> The current Dynamic Array module is feature-complete for the `int` type.

> [!NOTE]  
> The `front()` and `back()` functions distinguish between invalid input and an empty array.  
> Passing a NULL pointer results in an error (`ATLAS_ERROR_NULL`), while querying an empty array is considered a valid operation and returns success (`ATLAS_SUCCESS`). In the latter case, the output parameter is left unchanged.

> [!NOTE]  
> The `insert()` operation preserves element ordering by shifting all elements at and after the insertion index one position to the right.    
> Valid insertion indices range from `0` to `size` (inclusive).    
> An index equal to `size` behaves similarly to `push()`, inserting the new element at the end of the array.

> [!NOTE]  
> The `erase()` operation preserves element ordering by shifting all elements located after the removed position one slot to the left.  
> Valid removal indices range from `0` to `size - 1`.  
> The allocated capacity remains unchanged after the operation.

> [!NOTE]  
> The `swap()` operation exchanges the values stored at two valid indices while preserving the current size and capacity.  
> If both indices are equal, the operation succeeds without modifying the array.

> [!NOTE]  
> The `copy()` operation replaces the contents of the destination array with a copy of the elements stored in the source array.  
> If the destination capacity is smaller than the source size, the destination buffer is expanded before copying begins.  
> The source array is never modified.  
> Self-copy operations (`src == dest`) are considered invalid and result in an error.  
> When the source array is empty, the destination size becomes `0` while its existing capacity is preserved.

> [!NOTE]  
> The `clone()` operation creates a new array that is an independent duplicate of the source array.  
> All elements, size information, and capacity information are preserved.  
> The cloned array owns its memory independently, allowing either array to be modified or destroyed without affecting the other.  
> If allocation or copying fails, the operation returns `NULL`.

> [!NOTE]  
> The `find()` operation performs a linear search from the beginning of the array towards the end, returning the index of the first occurrence of the requested value.    
> If the value is not found, the function returns an error and leaves the output parameter unchanged.

> [!NOTE]  
> The `contains()` operation determines whether a value exists
> in the array.  
> Internally, it reuses `find()` and reports the result through
> a boolean output parameter.  
> A missing value is considered a valid outcome and results in `false` rather than an error.

> [!NOTE]  
> The `shrink_to_fit()` operation reduces the allocated capacity to match the current number of stored elements.  
> If the array is empty, the capacity is reduced to the minimum supported value of `1`.  
> If the current capacity already matches the target capacity, no reallocation is performed.

---

## Safety Guarantees

The current implementation includes defensive runtime validation to reduce invalid memory access and improve API predictability.

Implemented safety mechanisms include:

- Bounds checking during indexed access
- NULL pointer validation
- Safe destruction using double pointers
- Reallocation failure handling
- Underflow protection during removal operations
- Explicit ownership management
- Allocation size overflow protection
- Capacity calculation overflow protection

> [!NOTE]
> These checks are designed to improve stability and predictability during low-level memory manipulation.

---

## Responsibilities

Using Dynamic Arrays in C requires explicit memory management.

Core responsibilities include:

- Allocation (`malloc`)
- Reallocation (`realloc`)
- Deallocation (`free`)

Improper handling may lead to:

- Memory leaks
- Invalid memory access
- Undefined behavior
- Dangling pointers

AtlasDS intentionally exposes these responsibilities to help developers better understand low-level systems behavior.

---

## Complexity

| **Operation**            | **Complexity**  |
|:-------------------------|:----------------|
| Access (`get`)           | O(1)            |
| Mutation (`set`)         | O(1)            |
| Front (`front`)          | O(1)            |
| Back (`back`)            | O(1)            |
| Empty (`empty`)          | O(1)            |
| Insertion (`push`)       | O(1) amortized  |
| Insertion (`insert`)     | O(n)            |
| Removal (`erase`)        | O(n) worst-case |
| Swap (`swap`)            | O(1)            |
| Copy (`copy`)            | O(n)            |
| Clone (`clone`)          | O(n)            |
| Search (`find`)          | O(n) worst-case |
| Membership (`contains`)  | O(n) worst-case |
| Removal (`pop`)          | O(1)            |
| Clear (`clear`)          | O(1)            |
| Reserve (`reserve`)      | O(n) worst-case |
| Shrink (`shrink_to_fit`) | O(n) worst-case |
| Resizing                 | O(n)            |
| Size query               | O(1)            |
| Capacity query           | O(1)            |

---

## Applications

Dynamic Arrays are commonly used in:

- Game engines
- Entity systems
- Rendering pipelines
- Runtime buffers
- ECS storage systems
- Systems programming
- Custom allocators
- General-purpose collections

Dynamic Arrays are often one of the foundational structures behind higher-level containers and runtime systems.

---

## Usage Example

> The API may evolve as the project is under active development.

```c
#include <atlas/array.h>

#include <stdio.h>
#include <stdbool.h>

int main(void) {
    AtlasArray *arr = atlas_array_create(2);

    if (!arr) {
        return 1;
    }

    atlas_array_reserve(arr, 10);

    atlas_array_push(arr, 10);
    atlas_array_push(arr, 20);
    atlas_array_push(arr, 30);

    atlas_array_insert(arr, 1, 15);

    atlas_array_erase(arr, 2);

    atlas_array_swap(arr, 0, 1);

    AtlasArray *backup = atlas_array_create(1);

    if (!backup) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_copy(arr, backup);

    AtlasArray *snapshot = atlas_array_clone(arr);

    if (!snapshot) {
        atlas_array_destroy(&backup);
        atlas_array_destroy(&arr);
        return 1;
    }

    size_t found_index = 0;

    if (atlas_array_find(arr, &found_index, 20) == 0) {
        printf("Found at index %zu\n", found_index);
    }

    bool contains = false;

    atlas_array_contains(arr, &contains, 15);

    if (contains) {
        printf("Value exists in array\n");
    }

    int first = 0;
    int last = 0;

    atlas_array_front(arr, &first);
    atlas_array_back(arr, &last);

    int retrieved_value = 0;

    atlas_array_set(arr, 1, 50);

    if (atlas_array_get(arr, 1, &retrieved_value) != 0) {
        atlas_array_destroy(&arr);
        return 1;
    }

    int removed_value = 0;

    if (atlas_array_pop(arr, &removed_value) != 0) {
        atlas_array_destroy(&arr);
        return 1;
    }

    atlas_array_clear(arr);

    // Release unused memory and keep minimum capacity
    atlas_array_shrink_to_fit(arr);

    bool empty_array = false;

    if (atlas_array_empty(arr, &empty_array) != 0) {
        atlas_array_destroy(&arr);
        return 1;
    }

    if (empty_array) {
        atlas_array_push(arr, 99);
    }

    atlas_array_destroy(&snapshot);
    atlas_array_destroy(&backup);
    atlas_array_destroy(&arr);

    return 0;
}
```