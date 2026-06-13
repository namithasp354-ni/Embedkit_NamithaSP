#include "ringbuf.h"

void ringbuf_init(RingBuffer *rb)
{
    rb->head = 0U;
    rb->tail = 0U;
    rb->count = 0U;
}

int ringbuf_write(RingBuffer *rb, uint8_t data)
{
    if (ringbuf_is_full(rb))
    {
        return RINGBUF_ERROR;
    }

    rb->buffer[rb->head] = data;

    /*
     * Faster than modulo on many MCUs because it avoids division.
     * Works only when BUFFER_SIZE is a power of 2.
     */
    rb->head = (uint8_t)((rb->head + 1U) & (BUFFER_SIZE - 1U));

    rb->count++;

    return RINGBUF_OK;
}

int ringbuf_read(RingBuffer *rb, uint8_t *data)
{
    if (ringbuf_is_empty(rb))
    {
        return RINGBUF_ERROR;
    }

    *data = rb->buffer[rb->tail];

    rb->tail = (uint8_t)((rb->tail + 1U) & (BUFFER_SIZE - 1U));

    rb->count--;

    return RINGBUF_OK;
}

uint8_t ringbuf_count(const RingBuffer *rb)
{
    return rb->count;
}

int ringbuf_is_full(const RingBuffer *rb)
{
    return (rb->count == BUFFER_SIZE);
}

int ringbuf_is_empty(const RingBuffer *rb)
{
    return (rb->count == 0U);
}