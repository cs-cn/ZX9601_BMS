/**
 * A generic kernel FIFO implementation
 *
 * Copyright (C) 2009/2010 Stefani Seibold <stefani@seibold.net>
 */

#include "kfifo.h"
#include <string.h>
#include "log.h"

bool kfifo_is_empty(struct kfifo* fifo) {
    return (fifo->in == fifo->out);
}

uint32_t kfifo_unused(struct kfifo* fifo) {
    return (fifo->size - (fifo->in - fifo->out));
}

uint32_t kfifo_buffered(struct kfifo* fifo) {
    return (fifo->size - (fifo->out - fifo->in));
}

void kfifo_free(struct kfifo* fifo) {
    fifo->in = 0;
    fifo->out = 0;
    fifo->size = 0;
    fifo->data = NULL;
}

void kfifo_init(struct kfifo* fifo, uint8_t* buffer, uint32_t size) {
    fifo->in = 0;
    fifo->out = 0;
    fifo->size = size;
    fifo->data = buffer;
}

static void kfifo_copy_in(struct kfifo* fifo, uint8_t* src, uint32_t len, uint32_t off) {
    uint32_t size = fifo->size;
    uint32_t l;

    l = MIN(len, size - off);

    memcpy(fifo->data + off, src, l);
    memcpy(fifo->data, src + l, len - l);
}

uint32_t kfifo_in(struct kfifo* fifo, uint8_t* buf, uint32_t len) {
    uint32_t l;

    l = kfifo_unused(fifo);
    if (len > l) {
        // len = l;
        return 0;
    }

    __disable_irq();
    kfifo_copy_in(fifo, buf, len, fifo->in);
    fifo->in = (fifo->in + len) & (fifo->size - 1);
    __enable_irq();

    return len;
}

static void kfifo_copy_out(struct kfifo* fifo, uint8_t* dst, uint32_t len, uint32_t off) {
    uint32_t size = fifo->size;
    uint32_t l;

    l = MIN(len, size - off);

    memcpy(dst, fifo->data + off, l);
    memcpy(dst + l, fifo->data, len - l);
}

uint32_t kfifo_out_peek(struct kfifo* fifo, uint8_t* buf, uint32_t len) {
    uint32_t l;

    l = fifo->in - fifo->out;
    if (len > l)
        len = l;

    kfifo_copy_out(fifo, buf, len, fifo->out);
    return len;
}

uint32_t kfifo_out(struct kfifo* fifo, uint8_t* buf, uint32_t len) {
    __disable_irq();
    len = kfifo_out_peek(fifo, buf, len);
    fifo->out = (fifo->out + len) & (fifo->size - 1);
    __enable_irq();

    return len;
}

bool kfifo_put(struct kfifo* fifo, uint8_t val) {
    return (1 == kfifo_in(fifo, &val, 1));
}

bool kfifo_get(struct kfifo* fifo, uint8_t* val) {
    return (1 == kfifo_out(fifo, val, 1));
}

bool kfifo_peek(struct kfifo* fifo, uint8_t* val) {
    return (1 == kfifo_out_peek(fifo, val, 1));
}

void kfifo_print_info(struct kfifo* fifo) {
    PRINT((LOG_APP | INFO), "R[%02X]W[%02X]-[%d/%d]"NEWLINE, fifo->out, fifo->in, kfifo_unused(fifo), fifo->size);
    print_memory(0, fifo->data, fifo->size);
}
