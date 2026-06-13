#include <stdio.h>
#include <stdint.h>

#include "ringbuf.h"

static void write_byte(RingBuffer *rb, uint8_t data)
{
    if (ringbuf_write(rb, data) == RINGBUF_OK)
    {
        printf("[WRITE] 0x%02X -> OK (count=%u)",
               data,
               (unsigned int)ringbuf_count(rb));

        if (ringbuf_is_full(rb))
        {
            printf(" FULL");
        }

        printf("\n");
    }
    else
    {
        printf("[WRITE] 0x%02X -> FAIL (buffer full)\n", data);
    }
}

static void read_byte(RingBuffer *rb)
{
    uint8_t data = 0U;

    if (ringbuf_read(rb, &data) == RINGBUF_OK)
    {
        printf("[READ] -> 0x%02X (count=%u)\n",
               data,
               (unsigned int)ringbuf_count(rb));
    }
    else
    {
        printf("[READ] (empty) -> FAIL (buffer empty)\n");
    }
}

int main(void)
{
    RingBuffer rb;

    ringbuf_init(&rb);

    /* Step 1 */
    write_byte(&rb, 0x41U);
    write_byte(&rb, 0x42U);
    write_byte(&rb, 0x43U);
    write_byte(&rb, 0x44U);
    write_byte(&rb, 0x45U);
    write_byte(&rb, 0x46U);
    write_byte(&rb, 0x47U);
    write_byte(&rb, 0x48U);

    /* Step 2 */
    write_byte(&rb, 0x99U);

    /* Step 3 */
    read_byte(&rb);
    read_byte(&rb);
    read_byte(&rb);

    /* Step 4 */
    write_byte(&rb, 0x49U);
    write_byte(&rb, 0x4AU);
    write_byte(&rb, 0x4BU);

    /* Step 5 */
    read_byte(&rb);
    read_byte(&rb);
    read_byte(&rb);
    read_byte(&rb);
    read_byte(&rb);
    read_byte(&rb);
    read_byte(&rb);
    read_byte(&rb);

    /* Step 6 */
    read_byte(&rb);

    return 0;
}