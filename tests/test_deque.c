/*
 * AtlasDS
 * Deque Tests
 *
 * Copyright (c) 2026 Alexandre Vieira
 * Licensed under the MIT License.
 */

#include <stdio.h>

#include "atlas/deque.h"
#include "atlas/status.h"
#include "atlas/terminal.h"

// ======================================================
// Lifecycle
// ======================================================

static int test_create_destroy(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    if (deque != NULL) {
        return 1;
    }

    return 0;
}

static int test_create_invalid_type_size(void) {
    AtlasDeque *deque = atlas_deque_create(0);
    if (deque) {
        return 1;
    }

    return 0;
}

static int test_destroy_null(void) {
    AtlasDeque *deque = NULL;

    if (atlas_deque_destroy(&deque) != ATLAS_ERROR_NULL) {
        return 1;
    }

    if (atlas_deque_destroy(NULL) != ATLAS_ERROR_NULL) {
        return 1;
    }

    return 0;
}

// ======================================================
// Insertion
// ======================================================

static int test_push_front_empty(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int value = 1969;

    if (atlas_deque_push_front(deque, &value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_push_front_multiple(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first = 19;
    int second = 47;
    int third = 54;

    if (atlas_deque_push_front(deque, &first) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_front(deque, &second) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_front(deque, &third) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_push_front_null(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int value = 1941;

    if (atlas_deque_push_front(NULL, &value) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_front(deque, NULL) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_push_back_empty(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int value = 1969;

    if (atlas_deque_push_back(deque, &value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_push_back_multiple(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first = 19;
    int second = 47;
    int third = 54;

    if (atlas_deque_push_back(deque, &first) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_back(deque, &second) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_back(deque, &third) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_push_back_null(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int value = 1941;

    if (atlas_deque_push_back(NULL, &value) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_back(deque, NULL) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_push_alternating(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first = 10;
    int second = 20;
    int third = 30;
    int fourth = 40;

    if (atlas_deque_push_back(deque, &first) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_front(deque, &second) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_back(deque, &third) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_front(deque, &fourth) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}


// ======================================================
// Removal
// ======================================================

static int test_pop_front_empty(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int out_value;

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_ERROR_EMPTY) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_pop_back_empty(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int out_value;

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_ERROR_EMPTY) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}


static int test_pop_front_single(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int value = 42;
    int out_value = 0;

    if (atlas_deque_push_front(deque, &value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (out_value != value) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_ERROR_EMPTY) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_pop_back_single(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int value = 84;
    int out_value = 0;

    if (atlas_deque_push_back(deque, &value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (out_value != value) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_ERROR_EMPTY) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}


static int test_pop_front_multiple(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first = 19;
    int second = 47;
    int third = 54;
    int out_value;

    if (atlas_deque_push_front(deque, &first) != ATLAS_SUCCESS ||
        atlas_deque_push_front(deque, &second) != ATLAS_SUCCESS ||
        atlas_deque_push_front(deque, &third) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS || out_value != third) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS || out_value != second) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS || out_value != first) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_pop_back_multiple(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first = 19;
    int second = 47;
    int third = 54;
    int out_value;

    if (atlas_deque_push_back(deque, &first) != ATLAS_SUCCESS ||
        atlas_deque_push_back(deque, &second) != ATLAS_SUCCESS ||
        atlas_deque_push_back(deque, &third) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS || out_value != third) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS || out_value != second) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS || out_value != first) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}


static int test_pop_front_null(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int out_value;

    if (atlas_deque_pop_front(NULL, &out_value) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, NULL) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}

static int test_pop_back_null(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int out_value;

    if (atlas_deque_pop_back(NULL, &out_value) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, NULL) != ATLAS_ERROR_NULL) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}


static int test_operations_alternating(void) {
    AtlasDeque *deque = atlas_deque_create(sizeof(int));
    if (!deque) {
        return 1;
    }

    int first = 10;
    int second = 20;
    int third = 30;
    int fourth = 40;
    int out_value = 0;

    if (atlas_deque_push_back(deque, &first) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_front(deque, &second) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_back(deque, &third) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS || out_value != second) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_push_front(deque, &fourth) != ATLAS_SUCCESS) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS || out_value != third) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_SUCCESS || out_value != fourth) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_back(deque, &out_value) != ATLAS_SUCCESS || out_value != first) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_pop_front(deque, &out_value) != ATLAS_ERROR_EMPTY) {
        atlas_deque_destroy(&deque);
        return 1;
    }

    if (atlas_deque_destroy(&deque) != ATLAS_SUCCESS) {
        return 1;
    }

    return 0;
}


// ======================================================
// Main
// ======================================================

int main(void) {
    printf("\n" COLOR_BOLD_BLUE "╭────────────────────────────────────────────────────────╮" COLOR_RESET "\n");
    printf(COLOR_BOLD_BLUE "│" COLOR_RESET "                 AtlasDS - Deque Tests                  " COLOR_BOLD_BLUE "│" COLOR_RESET "\n");
    printf(COLOR_BOLD_BLUE "╰────────────────────────────────────────────────────────╯" COLOR_RESET "\n\n");

    printf(COLOR_YELLOW "ℹ " COLOR_RESET "Starting AtlasDS deque tests...\n\n");

    // =========================================================
    // Lifecycle
    // =========================================================
    printf(COLOR_BOLD_CYAN "➤ Lifecycle" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    if (test_create_destroy()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " Create/Destroy operation\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " Create/Destroy operation\n");

    if (test_create_invalid_type_size()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " Type size validation\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " Type size validation\n");

    if (test_destroy_null()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " NULL destroy validation\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " NULL destroy validation\n\n");

    // =========================================================
    // Insertion
    // =========================================================
    printf(COLOR_BOLD_CYAN "➤ Insertion" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    if (test_push_front_empty()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " Push front into empty deque\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " Push front into empty deque\n");

    if (test_push_front_multiple()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " Push front multiple elements\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " Push front multiple elements\n");

    if (test_push_front_null()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " NULL push front validation\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " NULL push front validation\n");

    if (test_push_back_empty()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " Push back into empty deque\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " Push back into empty deque\n");

    if (test_push_back_multiple()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " Push back multiple elements\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " Push back multiple elements\n");

    if (test_push_back_null()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " NULL push back validation\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " NULL push back validation\n");

    if (test_push_alternating()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " Alternating insertion operations\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " Alternating insertion operations\n\n");

    // =========================================================
    // Removal
    // =========================================================
    printf(COLOR_BOLD_CYAN "➤ Removal" COLOR_RESET "\n");
    printf(COLOR_CYAN "────────────────────────────────────────────────────────" COLOR_RESET "\n");

    if (test_pop_front_empty()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " Pop front from empty deque\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " Pop front from empty deque\n");

    if (test_pop_back_empty()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " Pop back from empty deque\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " Pop back from empty deque\n");

    if (test_pop_front_single()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " Pop front single element\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " Pop front single element\n");

    if (test_pop_back_single()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " Pop back single element\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " Pop back single element\n");

    if (test_pop_front_multiple()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " Pop front multiple elements\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " Pop front multiple elements\n");

    if (test_pop_back_multiple()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " Pop back multiple elements\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " Pop back multiple elements\n");

    if (test_pop_front_null()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " NULL pop front validation\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " NULL pop front validation\n");

    if (test_pop_back_null()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " NULL pop back validation\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " NULL pop back validation\n");

    if (test_operations_alternating()) {
        printf("  " COLOR_BOLD_RED "✖" COLOR_RESET " Alternating insertion and removal operations\n");
        return 1;
    }
    printf("  " COLOR_BOLD_GREEN "✔" COLOR_RESET " Alternating insertion and removal operations\n\n");


    printf(COLOR_BOLD_CYAN "════════════════════════════════════════════════════════\n" COLOR_RESET "\n");
    printf(COLOR_BOLD_GREEN " ✔ SUCCESS:" COLOR_RESET " All tests were completed successfully.\n\n");

    return 0;
}