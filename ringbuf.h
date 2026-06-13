#ifndef RINGBUF_H
#define RINGBUF_H

#include <stdint.h>

#define BUFFER_SIZE 8U

#define RINGBUF_OK      0
#define RINGBUF_ERROR  -1

typedef struct
{
    uint8_t buffer[BUFFER_SIZE];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} RingBuffer;

void ringbuf_init(RingBuffer *rb);

int ringbuf_write(RingBuffer *rb, uint8_t data);

int ringbuf_read(RingBuffer *rb, uint8_t *data);

uint8_t ringbuf_count(const RingBuffer *rb);

int ringbuf_is_full(const RingBuffer *rb);

int ringbuf_is_empty(const RingBuffer *rb);

#endif