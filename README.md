<div align="center">
    <h1>AtlasDS</h1>
    <p>A low-level, memory-oriented data structures library in pure C, designed to expose how data structures truly work under the hood.</p>
    <p>
        <img src="https://img.shields.io/badge/status-in%20development-f39c12?style=flat-square"/>
        <img src="https://img.shields.io/badge/language-C-A8B9CC?style=flat-square&logo=c&logoColor=white"/>
        <img src="https://img.shields.io/badge/build-CMake-8a63d2?style=flat-square&logo=cmake&logoColor=white"/>
        <img src="https://img.shields.io/badge/license-MIT-6e7781?style=flat-square"/>
    </p>
</div>

---

## Table of Contents

- [Overview](#overview)
- [Philosophy](#philosophy)
- [Current Features](#current-features)
    - [Dynamic Array](#dynamic-array-int-implementation)
    - [Generic Dynamic Array](#generic-dynamic-array-void-implementation)
    - [Generic Linked List](#generic-linked-list-void-implementation)
    - [Generic Stack](#generic-stack-void-implementation)
    - [Generic Queue](#generic-queue-void-implementation)
    - [Generic Deque](#generic-deque-void-implementation)
- [Documentation](#documentation)
- [Planned Structures](#planned-structures)
- [Repository Structure](#repository-structure)
- [Build](#build)
- [Running Tests](#running-tests)
    - [Example Output](#example-output)
- [Integration](#integration)
- [Author](#author)
- [License](#license)

---

## Overview

AtlasDS explores how **fundamental data structures** behave from a low-level systems perspective — exposing their internal mechanics such as memory layout, pointer relationships, and structural invariants.

Rather than providing high-level abstractions, every implementation is transparent by design, treating each structure not as a container, but as a mechanical system of memory.

The library also serves as a reference implementation for students and developers studying computer science fundamentals.

**Naming convention:** all public symbols use the `atlas_` prefix to ensure clarity and avoid collisions in C translation units.

> [!NOTE]
> New data structures will be implemented progressively as the atlas grows.

---

## Philosophy

- **From scratch** — fully manual implementations, no shortcuts
- **Explicit memory control** — allocation and deallocation are always visible
- **Systems-oriented patterns** — implementations reflect real usage in low-level programming
- **Defensive programming** — APIs validate invalid states and unsafe access patterns
- **Transparent memory behavior** — resizing and allocation behavior remain observable

---

## Current Features

### Dynamic Array (`int` implementation)

Current capabilities:

- Integer-specialized implementation
- Dynamic allocation and destruction
- Automatic runtime resizing
- Contiguous memory storage
- Indexed element access (`get`) and mutation (`set`)
- Stack-like insertion (`push`) and removal (`pop`)
- Indexed insertion (`insert`) and removal (`erase`)
- Element swapping (`swap`)
- Array copying (`copy`) and deep cloning (`clone`)
- Value lookup (`find`) and membership queries (`contains`)
- Size, capacity, and empty-state queries
- First (`front`) and last (`back`) element access
- Manual capacity management (`reserve`, `shrink_to_fit`, `clear`)
- Defensive validation of pointers and invalid states
- Prevention of dangling pointers via double-pointer destruction
- Automated tests covering all implemented public APIs

See the full API reference and usage example in [`docs/dynamic-array.md`](docs/dynamic-array.md).

### Generic Dynamic Array (`void*` implementation)

Current capabilities:

- Generic type-agnostic storage via `void*`
- Element size tracking in bytes (`type_size`)
- Dynamic allocation and destruction
- Automatic runtime resizing
- Contiguous raw memory storage
- Size, capacity, and empty-state queries
- First (`front`) and last (`back`) element access
- Indexed element access (`get`) and mutation (`set`)
- Stack-like insertion (`push`) and removal (`pop`)
- Indexed insertion (`insert`) and removal (`erase`)
- Indexed element swapping (`swap`)
- Array copying (`copy`) and deep cloning (`clone`)
- Value lookup (`find`) and membership queries (`contains`) via user-provided comparison
- Defensive validation of pointers and initialization states
- Prevention of dangling pointers via double-pointer destruction
- Automated tests covering all implemented public APIs

> [!IMPORTANT]
> The generic implementation stores raw bytes and does not perform any type checking. The caller is responsible for providing the correct element size, data type, and comparison logic when using search operations.

See the full API reference and usage example in [`docs/dynamic-array-void.md`](docs/dynamic-array-void.md).

### Generic Linked List (`void*` implementation)

Current capabilities:

- Generic type-agnostic storage using flexible node-based allocation
- Element size tracking in bytes (`type_size`)
- Dynamic node allocation and destruction
- Singly linked node structure with first and last node tracking
- Empty-state initialization and validation
- Size and empty-state queries (`size`, `empty`)
- First (`front`) and last (`back`) element access
- Indexed element access (`get`) and mutation (`set`)
- Value search (`find`)
- Membership queries (`contains`)
- Indexed element swapping (`swap`)
- Insertion at the beginning (`push_front`)
- Insertion at the end (`push_back`)
- Indexed insertion (`insert`)
- Removal from the beginning (`pop_front`)
- Removal from the end (`pop_back`)
- Indexed removal (`erase`)
- List clearing while preserving the list structure (`clear`)
- List copying (`copy`)
- Deep list cloning (`clone`)
- List reversal (`reverse`)
- Safe destruction of all allocated nodes
- Prevention of dangling pointers via double-pointer destruction
- Defensive validation of pointers, indices, and empty-list operations
- Automated tests covering all implemented public APIs

See the full API reference and usage example in [`docs/list.md`](docs/list.md).

### Generic Stack (`void*` implementation)

Current capabilities:

- Generic type-agnostic storage using dynamically allocated nodes
- Element size tracking in bytes (`type_size`)
- Singly linked node structure with top element tracking
- Dynamic element allocation and destruction
- Stack size tracking
- Last-in, first-out (LIFO) element organization
- Stack creation and destruction
- Element insertion via `push`
- Element removal via `pop`
- Top element access via `top`
- Stack size query via `size`
- Empty-state query via `empty`
- Stack clearing while preserving the stack structure (`clear`)
- Safe traversal and release of all allocated elements
- Defensive validation of type size, pointers, and initialization states
- Prevention of dangling pointers via double-pointer destruction
- Automated tests covering all implemented public APIs

See the full API reference and usage example in [`docs/stack.md`](docs/stack.md).

### Generic Queue (`void*` implementation)

Current capabilities:

- Generic type-agnostic storage using dynamically allocated nodes
- Element size tracking in bytes (`type_size`)
- Singly linked node structure with front and back element tracking
- Dynamic element allocation and destruction
- Empty queue initialization
- Queue size tracking
- FIFO (First In, First Out) element organization
- Element insertion via `enqueue`
- Element removal via `dequeue`
- Front element access via `front`
- Back element access via `back`
- Queue size query via `size`
- Empty-state query via `empty`
- Queue clearing while preserving the queue structure (`clear`)
- Safe queue destruction
- Complete cleanup of all allocated nodes
- Prevention of dangling pointers via double-pointer destruction
- Defensive validation of type size, pointers, and empty-queue operations
- Allocation failure handling
- Automated tests covering all implemented public APIs

See the full API reference and usage example in [`docs/queue.md`](docs/queue.md).

### Generic Deque (`void*` implementation)

Current capabilities:

- Generic type-agnostic storage using dynamically allocated nodes
- Element size tracking in bytes (`type_size`)
- Doubly linked node structure with front and back element tracking
- Empty deque initialization
- Deque creation and destruction
- Element insertion at the front (`push_front`)
- Element insertion at the back (`push_back`)
- Element removal from the front (`pop_front`)
- Element removal from the back (`pop_back`)
- Front element access (`front`) without removal
- Back element access (`back`) without removal
- Deque size query (`size`)
- Empty-state query (`empty`)
- Deque clearing while preserving the deque structure (`clear`)
- Deque reuse after clearing
- Complete cleanup of all allocated nodes
- Prevention of dangling pointers via double-pointer destruction
- Defensive validation of type size and NULL pointers
- Allocation failure handling
- Automated tests covering all implemented public APIs

See the full API reference and usage example in [`docs/deque.md`](docs/deque.md).

---

## Documentation

Detailed documentation for each structure — including conceptual design, memory layout, complexity analysis, safety guarantees, and usage examples — is available in [`docs/`](docs/):

- [Dynamic Array](docs/dynamic-array.md)
- [Generic Dynamic Array](docs/dynamic-array-void.md)
- [Generic Linked List](docs/list.md)
- [Generic Stack](docs/stack.md)
- [Generic Queue](docs/queue.md)
- [Generic Deque](docs/deque.md)

---

## Planned Structures

Each module will include an implementation, usage examples, documentation, and automated tests.

| Structure               | Status                      |
|-------------------------|-----------------------------|
| Dynamic Array (int)     | ████████████████████ `100%` |
| Dynamic Array (void*)   | ████████████████████ `100%` |
| Linked Lists            | ████████████████████ `100%` |
| Stacks                  | ████████████████████ `100%` |
| Queues                  | ████████████████████ `100%` |
| Deque                   | ████████████████████ `100%` |
| Binary Search Trees     | ░░░░░░░░░░░░░░░░░░░░ `0%`   |
| Heaps / Priority Queues | ░░░░░░░░░░░░░░░░░░░░ `0%`   |
| Hash Tables             | ░░░░░░░░░░░░░░░░░░░░ `0%`   |
| Graph Representations   | ░░░░░░░░░░░░░░░░░░░░ `0%`   |
| Array of Linked Lists   | ░░░░░░░░░░░░░░░░░░░░ `0%`   |

---

## Repository Structure

```text
atlas-ds/
├── build/
├── docs/
│   ├── deque.md
│   ├── dynamic-array-void.md
│   ├── dynamic-array.md
│   ├── index.md
│   ├── list.md
│   ├── queue.md
│   └── stack.md
├── examples/
├── include/
│   └── atlas/
|       ├── array_void.h
|       ├── array.h
|       ├── deque.h
|       ├── list.h
│       ├── queue.h
|       ├── stack.h
|       ├── status.h
│       └── terminal.h
├── src/
│   ├── array_void.c
│   ├── array.c
│   ├── deque.c
│   ├── list.c
│   ├── queue.c
│   └── stack.c
├── tests/
│   ├── CMakeLists.txt
│   ├── test_array_void.c
│   ├── test_array.c
│   ├── test_deque.c
│   ├── test_list.c
│   ├── test_queue.c
│   └── test_stack.c
├── .gitignore
├── CMakeLists.txt
├── LICENSE
└── README.md
```

---

## Build

```bash
cmake -S . -B build
cmake --build build
```

---

## Running Tests

After building the project, run the test suite using CTest:

```bash
ctest --test-dir build --output-on-failure
```

CTest automatically discovers and executes all registered tests.

To run a specific test:

```bash
ctest --test-dir build -R test_array --output-on-failure
```

### Example Output

```text
Test project /path/to/atlas-ds/build
    Start 1: test_array
1/6 Test #1: test_array .......................   Passed    0.00 sec
    Start 2: test_array_void
2/6 Test #2: test_array_void ..................   Passed    0.00 sec
    Start 3: test_list
3/6 Test #3: test_list ........................   Passed    0.00 sec
    Start 4: test_stack
4/6 Test #4: test_stack .......................   Passed    0.00 sec
    Start 5: test_queue
5/6 Test #5: test_queue .......................   Passed    0.00 sec
    Start 6: test_deque
6/6 Test #6: test_deque .......................   Passed    0.00 sec

100% tests passed, 0 tests failed out of 6

Total Test time (real) =   0.01 sec
```

---

## Integration

Clone AtlasDS into your project directory and add it via CMake:

```bash
git clone https://github.com/avieira-dev/atlas-ds.git
```

```cmake
add_subdirectory(atlas-ds)
target_link_libraries(your_project atlasds)
```

Expected project layout after integration:

```text
your-project/
├── atlas-ds/
├── src/
├── CMakeLists.txt
└── README.md
```

> [!NOTE]
> This is the recommended integration method. Additional integration methods may be supported in future releases.

---

## Author

**Alexandre Vieira**  
GitHub: **[@avieira-dev](https://github.com/avieira-dev)**

---

## License

Distributed under the `MIT License`. See the [LICENSE](LICENSE) file for details.
