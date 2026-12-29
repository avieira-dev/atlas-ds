# =====================================================
# Test Executable
# =====================================================
add_executable(test_array
    test_array.c
)

add_executable(test_array_void
    test_array_void.c
)

add_executable(test_list
    test_list.c
)

add_executable(test_stack
    test_stack.c
)

add_executable(test_queue
    test_queue.c
)

add_executable(test_deque
    test_deque.c
)

# =====================================================
# Link Library
# =====================================================
target_link_libraries(test_array PRIVATE atlasds)
target_link_libraries(test_array_void PRIVATE atlasds)
target_link_libraries(test_list PRIVATE atlasds)
target_link_libraries(test_stack PRIVATE atlasds)
target_link_libraries(test_queue PRIVATE atlasds)
target_link_libraries(test_deque PRIVATE atlasds)

# =====================================================
# Register Tests
# =====================================================
add_test(NAME test_array COMMAND test_array)
add_test(NAME test_array_void COMMAND test_array_void)
add_test(NAME test_list COMMAND test_list)
add_test(NAME test_stack COMMAND test_stack)
add_test(NAME test_queue COMMAND test_queue)
add_test(NAME test_deque COMMAND test_deque)
