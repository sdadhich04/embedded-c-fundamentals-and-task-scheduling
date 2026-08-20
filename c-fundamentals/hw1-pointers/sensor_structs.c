/*

    Claude-578
 * Demonstrates defining and using structs to group sensor data, accessing
 * struct members via pointer (->), and dynamically allocating an array of
 * structs with malloc/free.
 *
 * Q: What is a pointer to a struct, and how is it used?
 * A: It's a variable that holds the memory address of a struct. Members are
 *    accessed with the -> operator (ptr->field), which is shorthand for
 *    (*ptr).field. This lets you pass structs to functions without copying
 *    all their data, and lets functions modify the original struct.
 *
 * Q: How does dynamic memory allocation work in C?
 * A: malloc(n) requests n contiguous bytes from the heap at runtime and
 *    returns a pointer to them. The memory persists until free() is called —
 *    it does not go away when the function returns like stack variables do.
 *    Always check for NULL (allocation failure) and always free() when done
 *    to prevent memory leaks.
 *
 * Q: Why is dynamic allocation useful in embedded systems?
 * A: When you don't know at compile time how many records you'll need —
 *    e.g. a variable number of active sensors, incoming packet buffers, or
 *    a queue whose depth depends on runtime config — malloc lets you request
 *    exactly what you need. The tradeoff is that embedded heaps are tight,
 *    so NULL checks and disciplined free() calls are non-negotiable.
 */



#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hwlib.h"

// Step 1
// =================> TODO: Define a Sensor struct with int id, char label[10], float reading

typedef struct {
    int id;
    char label[10];
    float reading;
} Sensor;


void run_sensor_structs() {
    // Step 1 Continued
    // =================> TODO: Declare a Sensor instance and set its fields

    // =================> TODO: Print its values

    Sensor s1;
    s1.id = 1;
    snprintf(s1.label, sizeof(s1.label), "TEMP");
    s1.reading = 25.6;
    printf("Sensor ID: %d, Label: %s, Reading: %.1f\n", s1.id, s1.label, s1.reading);


    // Step 2
    // =================> TODO: Declare a Sensor pointer pointing to the struct from Step 1

    // =================> TODO: Use the pointer to modify reading and print again

    Sensor* ptr = &s1;
    ptr->reading = 42.9;
    printf("Updated reading via pointer: %.1f\n\n", ptr->reading);



    // Step 3
    // =================> TODO: Allocate memory for 3 Sensor structs

    // =================> TODO: Fill in ids, labels (T0, T1, T2), and readings

    // =================> TODO: Print all sensor info using pointer
    
    // =================> TODO: Free memory

    Sensor* sensors = (Sensor*)malloc(3 * sizeof(Sensor));
    if (sensors == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    float readings[3] = {20.1, 21.5, 23.0};

    printf("Allocated 3 sensors...\n");
    for (int i = 0; i < 3; i++) {
        sensors[i].id = 100 + i;
        snprintf(sensors[i].label, sizeof(sensors[i].label), "T%d", i);
        sensors[i].reading = readings[i];
        printf("Sensor %d — ID: %d, Label: %s, Reading: %.1f\n",
               i, sensors[i].id, sensors[i].label, sensors[i].reading);
    }

    free(sensors);



}
