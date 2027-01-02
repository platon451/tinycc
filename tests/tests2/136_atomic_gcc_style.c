#include <stdatomic.h>
#include <stdbool.h>
#include <stdio.h>

// standard assert would popup a dialog box on windows
#define assert(x) \
    printf("assert \"%s\" : %s\n", #x, (x) ? "yes" : "no");

int main() {
    // Test 1: Basic functionality of __atomic_store_n and __atomic_load_n
    {
        int atomic_var = 0;
        __atomic_store_n(&atomic_var, 42, __ATOMIC_SEQ_CST);
        int loaded = __atomic_load_n(&atomic_var, __ATOMIC_SEQ_CST);
        assert(loaded == 42);
    }

    // Test 2: Successful exchange with __atomic_compare_exchange_n
    {
        int atomic_var = 100;
        int expected = 100;
        bool success = __atomic_compare_exchange_n(
            &atomic_var, &expected, 200, 
            false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST
        );
        assert(success);
        assert(atomic_var == 200);
        assert(expected == 100);  // expected remains unchanged on success
    }

    // Test 3: Failed exchange with __atomic_compare_exchange_n (update expected)
    {
        int atomic_var = 100;
        int expected = 99;
        bool success = __atomic_compare_exchange_n(
            &atomic_var, &expected, 200,
            false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST
        );
        assert(!success);
        assert(atomic_var == 100);
        assert(expected == 100);  // expected updated to current value on failure
    }

    // Test 4: Weak version (spurious failure handling)
    {
        int atomic_var = 50;
        int expected = 50;
        for (int i = 0; i < 10; i++) {
            if (__atomic_compare_exchange_n(
                &atomic_var, &expected, 60,
                true, __ATOMIC_RELAXED, __ATOMIC_RELAXED
            )) {
                break;
            }
        }
        assert(atomic_var == 60);
    }

    // Test 5: Pointer type operations
    {
        int value = 100;
        int* atomic_ptr = &value;
        int* new_ptr = NULL;
        __atomic_store_n(&atomic_ptr, new_ptr, __ATOMIC_RELEASE);
        int* loaded_ptr = __atomic_load_n(&atomic_ptr, __ATOMIC_ACQUIRE);
        assert(loaded_ptr == NULL);
    }

    // Test 6: Relaxed memory ordering
    {
        int atomic_var = 0;
        __atomic_store_n(&atomic_var, 10, __ATOMIC_RELAXED);
        assert(__atomic_load_n(&atomic_var, __ATOMIC_RELAXED) == 10);
    }

    // Test 7: names and types that the macros of stdatomic.h must handle
    {
        int v = 3, *ptr = &v, tmp = 9, val = 4;
        _Atomic float f;
        _Atomic double d;
        atomic_store(ptr, tmp);
        assert(v == 9);
        assert(atomic_exchange(ptr, val) == 9 && v == 4);
        atomic_store(&f, 1.5f);
        atomic_store(&d, 2.5);
        assert(atomic_load(&f) == 1.5f && atomic_exchange(&d, 7.0) == 2.5);
        assert(d == 7.0);
    }

    // Test 8: legacy GCC __sync_* builtins
    {
        int x = 0;
        assert(__sync_lock_test_and_set(&x, 1) == 0 && x == 1);
        __sync_synchronize();
        __sync_lock_release(&x);
        assert(x == 0);
        assert(__sync_bool_compare_and_swap(&x, 0, 10) && x == 10);
        assert(!__sync_bool_compare_and_swap(&x, 0, 20) && x == 10);
        assert(__sync_val_compare_and_swap(&x, 10, 30) == 10 && x == 30);
        assert(__sync_val_compare_and_swap(&x, 10, 40) == 30 && x == 30);
        assert(__sync_fetch_and_add(&x, 5) == 30 && x == 35);
        assert(__sync_fetch_and_sub(&x, 3) == 35 && x == 32);
        assert(__sync_fetch_and_or(&x, 1) == 32 && x == 33);
        assert(__sync_fetch_and_and(&x, 0x20) == 33 && x == 32);
        assert(__sync_fetch_and_xor(&x, 0x21) == 32 && x == 1);
    }

    printf("All atomic tests passed!\n");
    return 0;
}
