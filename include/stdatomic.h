#ifndef _DUNDER_LIBC_STDATOMIC_H
#define _DUNDER_LIBC_STDATOMIC_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum memory_order {
    memory_order_relaxed = __ATOMIC_RELAXED,
    memory_order_consume = __ATOMIC_CONSUME,
    memory_order_acquire = __ATOMIC_ACQUIRE,
    memory_order_release = __ATOMIC_RELEASE,
    memory_order_acq_rel = __ATOMIC_ACQ_REL,
    memory_order_seq_cst = __ATOMIC_SEQ_CST
} memory_order;

#define ATOMIC_BOOL_LOCK_FREE     __ATOMIC_BOOL_LOCK_FREE
#define ATOMIC_CHAR_LOCK_FREE     __ATOMIC_CHAR_LOCK_FREE
#define ATOMIC_CHAR16_T_LOCK_FREE __ATOMIC_CHAR16_T_LOCK_FREE
#define ATOMIC_CHAR32_T_LOCK_FREE __ATOMIC_CHAR32_T_LOCK_FREE
#define ATOMIC_WCHAR_T_LOCK_FREE  __ATOMIC_WCHAR_T_LOCK_FREE
#define ATOMIC_SHORT_LOCK_FREE    __ATOMIC_SHORT_LOCK_FREE
#define ATOMIC_INT_LOCK_FREE      __ATOMIC_INT_LOCK_FREE
#define ATOMIC_LONG_LOCK_FREE     __ATOMIC_LONG_LOCK_FREE
#define ATOMIC_LLONG_LOCK_FREE    __ATOMIC_LLONG_LOCK_FREE
#define ATOMIC_POINTER_LOCK_FREE  __ATOMIC_POINTER_LOCK_FREE

#define ATOMIC_VAR_INIT(value) (value)
#define atomic_init(obj, value) __c11_atomic_init((obj), (value))

#define kill_dependency(y) (y)

#define atomic_thread_fence(order) __c11_atomic_thread_fence(order)
#define atomic_signal_fence(order) __c11_atomic_signal_fence(order)
#define atomic_is_lock_free(obj)   __c11_atomic_is_lock_free(sizeof(*(obj)))

typedef _Atomic(_Bool)              atomic_bool;
typedef _Atomic(char)               atomic_char;
typedef _Atomic(signed char)        atomic_schar;
typedef _Atomic(unsigned char)      atomic_uchar;
typedef _Atomic(short)              atomic_short;
typedef _Atomic(unsigned short)     atomic_ushort;
typedef _Atomic(int)                atomic_int;
typedef _Atomic(unsigned int)       atomic_uint;
typedef _Atomic(long)               atomic_long;
typedef _Atomic(unsigned long)      atomic_ulong;
typedef _Atomic(long long)          atomic_llong;
typedef _Atomic(unsigned long long) atomic_ullong;
typedef _Atomic(uint_least16_t)     atomic_char16_t;
typedef _Atomic(uint_least32_t)     atomic_char32_t;
typedef _Atomic(wchar_t)            atomic_wchar_t;
typedef _Atomic(int_least8_t)       atomic_int_least8_t;
typedef _Atomic(uint_least8_t)      atomic_uint_least8_t;
typedef _Atomic(int_least16_t)      atomic_int_least16_t;
typedef _Atomic(uint_least16_t)     atomic_uint_least16_t;
typedef _Atomic(int_least32_t)      atomic_int_least32_t;
typedef _Atomic(uint_least32_t)     atomic_uint_least32_t;
typedef _Atomic(int_least64_t)      atomic_int_least64_t;
typedef _Atomic(uint_least64_t)     atomic_uint_least64_t;
typedef _Atomic(int_fast8_t)        atomic_int_fast8_t;
typedef _Atomic(uint_fast8_t)       atomic_uint_fast8_t;
typedef _Atomic(int_fast16_t)       atomic_int_fast16_t;
typedef _Atomic(uint_fast16_t)      atomic_uint_fast16_t;
typedef _Atomic(int_fast32_t)       atomic_int_fast32_t;
typedef _Atomic(uint_fast32_t)      atomic_uint_fast32_t;
typedef _Atomic(int_fast64_t)       atomic_int_fast64_t;
typedef _Atomic(uint_fast64_t)      atomic_uint_fast64_t;
typedef _Atomic(intptr_t)           atomic_intptr_t;
typedef _Atomic(uintptr_t)          atomic_uintptr_t;
typedef _Atomic(size_t)             atomic_size_t;
typedef _Atomic(ptrdiff_t)          atomic_ptrdiff_t;
typedef _Atomic(intmax_t)           atomic_intmax_t;
typedef _Atomic(uintmax_t)          atomic_uintmax_t;

#define atomic_store(obj, desired) \
    __c11_atomic_store((obj), (desired), __ATOMIC_SEQ_CST)
#define atomic_store_explicit(obj, desired, order) \
    __c11_atomic_store((obj), (desired), (order))

#define atomic_load(obj) \
    __c11_atomic_load((obj), __ATOMIC_SEQ_CST)
#define atomic_load_explicit(obj, order) \
    __c11_atomic_load((obj), (order))

#define atomic_exchange(obj, desired) \
    __c11_atomic_exchange((obj), (desired), __ATOMIC_SEQ_CST)
#define atomic_exchange_explicit(obj, desired, order) \
    __c11_atomic_exchange((obj), (desired), (order))

#define atomic_compare_exchange_strong(obj, expected, desired) \
    __c11_atomic_compare_exchange_strong((obj), (expected), (desired), \
                                         __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)
#define atomic_compare_exchange_strong_explicit(obj, expected, desired, succ, fail) \
    __c11_atomic_compare_exchange_strong((obj), (expected), (desired), (succ), (fail))

#define atomic_compare_exchange_weak(obj, expected, desired) \
    __c11_atomic_compare_exchange_weak((obj), (expected), (desired), \
                                       __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)
#define atomic_compare_exchange_weak_explicit(obj, expected, desired, succ, fail) \
    __c11_atomic_compare_exchange_weak((obj), (expected), (desired), (succ), (fail))

#define atomic_fetch_add(obj, op) \
    __c11_atomic_fetch_add((obj), (op), __ATOMIC_SEQ_CST)
#define atomic_fetch_add_explicit(obj, op, order) \
    __c11_atomic_fetch_add((obj), (op), (order))

#define atomic_fetch_sub(obj, op) \
    __c11_atomic_fetch_sub((obj), (op), __ATOMIC_SEQ_CST)
#define atomic_fetch_sub_explicit(obj, op, order) \
    __c11_atomic_fetch_sub((obj), (op), (order))

#define atomic_fetch_or(obj, op) \
    __c11_atomic_fetch_or((obj), (op), __ATOMIC_SEQ_CST)
#define atomic_fetch_or_explicit(obj, op, order) \
    __c11_atomic_fetch_or((obj), (op), (order))

#define atomic_fetch_xor(obj, op) \
    __c11_atomic_fetch_xor((obj), (op), __ATOMIC_SEQ_CST)
#define atomic_fetch_xor_explicit(obj, op, order) \
    __c11_atomic_fetch_xor((obj), (op), (order))

#define atomic_fetch_and(obj, op) \
    __c11_atomic_fetch_and((obj), (op), __ATOMIC_SEQ_CST)
#define atomic_fetch_and_explicit(obj, op, order) \
    __c11_atomic_fetch_and((obj), (op), (order))

typedef struct atomic_flag {
    atomic_bool _value;
} atomic_flag;

#define ATOMIC_FLAG_INIT { 0 }

static __inline _Bool atomic_flag_test_and_set_explicit(volatile atomic_flag *__obj,
                                                        memory_order __order) {
    return __c11_atomic_exchange(&__obj->_value, 1, __order);
}

static __inline _Bool atomic_flag_test_and_set(volatile atomic_flag *__obj) {
    return atomic_flag_test_and_set_explicit(__obj, memory_order_seq_cst);
}

static __inline void atomic_flag_clear_explicit(volatile atomic_flag *__obj,
                                                memory_order __order) {
    __c11_atomic_store(&__obj->_value, 0, __order);
}

static __inline void atomic_flag_clear(volatile atomic_flag *__obj) {
    atomic_flag_clear_explicit(__obj, memory_order_seq_cst);
}

#ifdef __cplusplus
}
#endif

#endif /* _DUNDER_LIBC_STDATOMIC_H */
