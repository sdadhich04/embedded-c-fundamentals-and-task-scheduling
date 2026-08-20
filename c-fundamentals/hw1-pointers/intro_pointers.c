/*
 * Claude: 578
 * Demonstrates basic pointer concepts in C: declaring pointers, dereferencing,
 * pointer aliasing, and reassigning pointers to different variables.
 *
 * Q: What is the difference between a pointer and a variable?
 * A: A variable directly stores a value (e.g. int a = 42 holds 42 in memory).
 *    A pointer stores a memory address — it tells you *where* a value lives
 *    rather than holding the value itself (e.g. int* p = &a holds the address
 *    of a, not 42).
 *
 * Q: What happens when two pointers point to the same variable?
 * A: Both pointers resolve to the same memory address, so any write through
 *    either pointer is immediately visible through the other. This is called
 *    aliasing — p and q both pointing to a means *p, *q, and a are all the
 *    same memory cell.
 *
 * Q: What is the benefit of accessing values through pointers?
 * A: Pointers let you pass large data structures to functions without copying
 *    them, allow functions to modify a caller's variables (output parameters),
 *    and enable dynamic memory allocation where sizes aren't known at compile
 *    time. In embedded systems they also allow direct access to hardware
 *    registers at fixed memory addresses.
 */



#include <stdio.h>
#include <string.h>
#include "hwlib.h"

void run_intro_pointers() {
    // Step 1
    // =================> TODO: Declare an int a and set it to 42

    // =================> TODO: Create a pointer p to a

    // =================> TODO: Use p to reassign a to the value of 100
    
    // =================> TODO: Print a and *p, and the address of a

    int a = 42;
    int *p = &a;
    *p = 100;
    printf("a = %d, *p = %d\n", a, *p);
    printf("Address of a: %p\n", (void*)p);

    // Step 2
    // =================> TODO: Create another pointer q and set it equal to p

    // =================> TODO: Use q to change value of a

    // =================> TODO: Print a, *p, and *q

    int *q = p;
    *q = 77;
    printf("a = %d, *p = %d, *q = %d\n", a, *p, *q);

    // Step 3
    // =================> TODO: Declare b = 200
    // printf("Original b = %d\n", b);

    // =================> TODO: Reassign p to point at b

    // =================> TODO: Use p to reassign b to be the value 200

    // =================> TODO: Print a and b

    int b = 200;
    printf("Original b = %d\n", b);
    p = &b;
    *p = 999;
    printf("New b = %d, and a = %d\n", b, a);
}
