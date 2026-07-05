/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * A generic kernel FIFO implementation
 *
 * Copyright (C) 2013 Stefani Seibold <stefani@seibold.net>
 */

#ifndef __KFIFO_H__
#define __KFIFO_H__

/*
 * How to porting drivers to the new generic FIFO API:
 *
 * - Modify the declaration of the "struct kfifo *" object into a
 *   in-place "struct kfifo" object
 * - Init the in-place object with kfifo_alloc() or kfifo_init()
 *   Note: The address of the in-place "struct kfifo" object must be
 *   passed as the first argument to this functions
 * - Replace the use of __kfifo_put into kfifo_in and __kfifo_get
 *   into kfifo_out
 * - Replace the use of kfifo_put into kfifo_in_spinlocked and kfifo_get
 *   into kfifo_out_spinlocked
 *   Note: the spinlock pointer formerly passed to kfifo_init/kfifo_alloc
 *   must be passed now to the kfifo_in_spinlocked and kfifo_out_spinlocked
 *   as the last parameter
 * - The formerly __kfifo_* functions are renamed into kfifo_*
 */

/*
 * Note about locking: There is no locking required until only one reader
 * and one writer is using the fifo and no kfifo_reset() will be called.
 * kfifo_reset_out() can be safely used, until it will be only called
 * in the reader thread.
 * For multiple writer and one reader there is only a need to lock the writer.
 * And vice versa for only one writer and multiple reader there is only a need
 * to lock the reader.
 */

#include "types.h"

#define fls_long(x)   (x)

struct kfifo {
    uint32_t in;    /* data is added at offset (in % size) */
    uint32_t out;   /* data is extracted from off. (out % size) */
    uint32_t size;  /* the size of the allocated buffer */
    uint8_t* data;  /* the buffer holding the data */
};

/**
 * @brief check if a value is a power of two (zero is not considered a power of two)
 *
 * @param n      the value to check
 * @return true  if n is a power of 2
 * @return false if n is not a power of 2
 */
static inline bool __is_power_of_2(unsigned long n) {
    return (n != 0 && ((n & (n - 1)) == 0));
}

/**
 * __roundup_pow_of_two() - round up to nearest power of two
 * @n: value to round up
 */
static inline unsigned long __roundup_pow_of_two(unsigned long n) {
    return 1UL << fls_long(n - 1);
}

/**
 * __rounddown_pow_of_two() - round down to nearest power of two
 * @n: value to round down
 */
static inline unsigned long __rounddown_pow_of_two(unsigned long n) {
    return 1UL << (fls_long(n) - 1);
}

/**
 * @brief
 *
 * @param fifo
 * @return true
 * @return false
 */
bool kfifo_is_empty(struct kfifo* fifo);

/**
 * @brief calculate the unused elements in a fifo
 *
 * @param fifo
 * @return uint32_t
 */
uint32_t kfifo_unused(struct kfifo* fifo);

/**
 * @brief calculate the buffered elements in a fifo
 *
 * @param fifo
 * @return uint32_t
 */
uint32_t kfifo_buffered(struct kfifo* fifo);

/**
 * kfifo_init - initialize a fifo using a preallocated buffer
 * @fifo: the fifo to assign the buffer
 * @buffer: the preallocated buffer to be used
 * @size: the size of the internal buffer, this have to be a power of 2
 *
 * This macro initializes a fifo using a preallocated buffer.
 *
 * The number of elements will be rounded-up to a power of 2.
 * Return 0 if no error, otherwise an error code.
 */
void kfifo_init(struct kfifo* fifo, uint8_t* buffer, uint32_t size);

/**
 * kfifo_put - put data into the fifo
 * @fifo: address of the fifo to be used
 * @val: the data to be added
 *
 * This macro copies the given value into the fifo.
 * It returns 0 if the fifo was full. Otherwise it returns the number
 * processed elements.
 *
 * Note that with only one concurrent reader and one concurrent
 * writer, you don't need extra locking to use these macro.
 */
bool kfifo_put(struct kfifo* fifo, uint8_t val);

/**
 * kfifo_get - get data from the fifo
 * @fifo: address of the fifo to be used
 * @val: address where to store the data
 *
 * This macro reads the data from the fifo.
 * It returns 0 if the fifo was empty. Otherwise it returns the number
 * processed elements.
 *
 * Note that with only one concurrent reader and one concurrent
 * writer, you don't need extra locking to use these macro.
 */
bool kfifo_get(struct kfifo* fifo, uint8_t* val);

/**
 * kfifo_peek - get data from the fifo without removing
 * @fifo: address of the fifo to be used
 * @val: address where to store the data
 *
 * This reads the data from the fifo without removing it from the fifo.
 * It returns 0 if the fifo was empty. Otherwise it returns the number
 * processed elements.
 *
 * Note that with only one concurrent reader and one concurrent
 * writer, you don't need extra locking to use these macro.
 */
bool kfifo_peek(struct kfifo* fifo, uint8_t* val);

/**
 * kfifo_in - put data into the fifo
 * @fifo: address of the fifo to be used
 * @buf: the data to be added
 * @n: number of elements to be added
 *
 * This macro copies the given buffer into the fifo and returns the
 * number of copied elements.
 *
 * Note that with only one concurrent reader and one concurrent
 * writer, you don't need extra locking to use these macro.
 */
uint32_t kfifo_in(struct kfifo* fifo, uint8_t* in, uint32_t len);

/**
 * kfifo_out - get data from the fifo
 * @fifo: address of the fifo to be used
 * @buf: pointer to the storage buffer
 * @n: max. number of elements to get
 *
 * This macro get some data from the fifo and return the numbers of elements
 * copied.
 *
 * Note that with only one concurrent reader and one concurrent
 * writer, you don't need extra locking to use these macro.
 */
uint32_t kfifo_out(struct kfifo* fifo, uint8_t*out, uint32_t len);

/**
 * kfifo_out_peek - gets some data from the fifo
 * @fifo: address of the fifo to be used
 * @buf: pointer to the storage buffer
 * @n: max. number of elements to get
 *
 * This macro get the data from the fifo and return the numbers of elements
 * copied. The data is not removed from the fifo.
 *
 * Note that with only one concurrent reader and one concurrent
 * writer, you don't need extra locking to use these macro.
 */
uint32_t kfifo_out_peek(struct kfifo* fifo, uint8_t*out, uint32_t len);

/**
 * kfifo_print_info - print fifo in pos, out pos, unused size, total size, and dump fifo data
 * @fifo: address of the fifo to be used
 *
 * Note that with only one concurrent reader and one concurrent
 * writer, you don't need extra locking to use these macro.
 */
void kfifo_print_info(struct kfifo* fifo);

#endif
