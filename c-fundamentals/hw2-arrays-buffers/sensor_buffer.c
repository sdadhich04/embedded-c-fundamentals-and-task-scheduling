//claude : 567

#include <stdio.h>
#include <stdbool.h>
#include "hwlib.h"
#define BUFFER_CAPACITY 5


typedef struct {
    float buffer[5];
    int head;
    int tail;
} SensorBuffer;

// TODO: Implement void init_buffer(SensorBuffer* buf)
void init_buffer(SensorBuffer* buf) {
    buf->head = 0;
    buf->tail = 0;
    for (int i = 0; i < BUFFER_CAPACITY; i++) {
        buf->buffer[i] = 0.0f;
    }
}

// TODO: Implement bool is_empty(SensorBuffer* buf)
bool is_empty(SensorBuffer* buf) {
    return buf->head == buf->tail;
}
// TODO: Implement bool is_full(SensorBuffer* buf)
bool is_full(SensorBuffer* buf) {
    return (buf->head + 1) % BUFFER_CAPACITY == buf->tail;
}

// TODO: Implement bool push(SensorBuffer* buf, float value)
bool push(SensorBuffer* buf, float value) {
    if (is_full(buf)) {
        return false;
    }
    buf->buffer[buf->head] = value;
    buf->head = (buf->head + 1) % BUFFER_CAPACITY;
    return true;
}
// TODO: Implement bool pop(SensorBuffer* buf, float* out)
bool pop(SensorBuffer* buf, float* out) {
    if (is_empty(buf)) {
        return false;
    }
    *out = buf->buffer[buf->tail];
    buf->tail = (buf->tail + 1) % BUFFER_CAPACITY;
    return true;
}


// TODO: Implement void print_buffer(SensorBuffer* buf)
void print_buffer(SensorBuffer* buf) {
    printf("Buffer contents: ");
    int i = buf->tail;
    while (i != buf->head) {
        printf("%.1f ", buf->buffer[i]);
        i = (i + 1) % BUFFER_CAPACITY;
    }
    printf("\n");
}

void run_sensor_buffer() {
    // TODO: Demonstrate the circular buffer behavior described in the assignment
    SensorBuffer buf;
    init_buffer(&buf);

    // Push 5 values — 5th should be rejected (capacity is 4 usable slots)
    float values[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f};
    for (int i = 0; i < 5; i++) {
        if (push(&buf, values[i])) {
            printf("Pushed %.1f\n", values[i]);
        } else {
            printf("Buffer full, could not push %.1f\n", values[i]);
        }
    }

    print_buffer(&buf);

    // Pop 2 values
    float out;
    for (int i = 0; i < 2; i++) {
        if (pop(&buf, &out)) {
            printf("Popped %.1f\n", out);
        }
    }

    // Push 2 new values — should succeed now
    float new_values[] = {5.0f, 6.0f};
    for (int i = 0; i < 2; i++) {
        if (push(&buf, new_values[i])) {
            printf("Pushed %.1f\n", new_values[i]);
        } else {
            printf("Buffer full, could not push %.1f\n", new_values[i]);
        }
    }

    print_buffer(&buf);


}
