/*


    Claude-578
 * Explores how arrays are laid out in memory and implements a custom
 * byte-by-byte memory copy function (my_memcpy) without using <string.h>.
 *
 * Q: How are elements in an array laid out in memory? How do they differ
 *    between types (e.g. char vs int)?
 * A: Array elements are stored contiguously with no gaps between them.
 *    The difference is stride — the number of bytes between consecutive
 *    elements equals sizeof(type). char elements are 1 byte apart, int
 *    elements are 4 bytes apart on a 32-bit system. You can see this
 *    directly in the output: char addresses increment by 1, int by 4.
 *
 * Q: How does your my_memcpy() work under the hood?
 * A: It casts both void* pointers to uint8_t* so it can step through memory
 *    exactly one byte at a time. It then copies size bytes one by one from
 *    src to dest in a for loop. Because every data type is ultimately a
 *    sequence of bytes, this works correctly for any type — strings, structs,
 *    raw sensor buffers, etc.
 *
 * Q: What situations in embedded systems might require memory-level copying?
 * A: DMA transfers from peripherals into RAM buffers, copying raw ADC/sensor
 *    packets into typed structs, moving data between SRAM regions or into
 *    flash, and assembling communication frames (UART, SPI, I2C) byte-by-byte
 *    into a transmit buffer.
 */

#include <stdio.h>
#include <string.h>
#include "hwlib.h"


void my_memcpy(void* dest, const void* src, size_t size) {
    // =================> TODO: Implement byte-by-byte memory copy using uint8_t*

    uint8_t* d = (uint8_t*)dest;
    const uint8_t* s = (const uint8_t*)src;
    for (size_t i = 0; i < size; i++) {
        d[i] = s[i];
    }
}

void run_pointer_basics() {

    // Step 1
    // =================> TODO: Declare and initialize an int[5] array

    // =================> TODO: Declare and initialize a char[5] array

    // =================> TODO: Print value and address of each element using a for loop

    printf("Integer array:\n");
    for (int i = 0; i < 5; i++) {
        printf("arr[%d] = %d, address: %p\n", i, arr[i], (void*)&arr[i]);
    }

    printf("\nChar array:\n");
    for (int i = 0; i < 5; i++) {
        printf("text[%d] = %c, address: %p\n", i, text[i], (void*)&text[i]);
    }


    // Step 2
    // =================> TODO: Declare source string and destination buffer

    // =================> TODO: Use my_memcpy() to copy string
    
    // =================> TODO: Print copied string


    const char* src = "hello world";
    char dest[20];

    my_memcpy(dest, src, strlen(src) + 1);  // +1 to include null terminator

    printf("\nCopied string: %s\n", dest);
}
