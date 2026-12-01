1. aliasing_example
3 errors, no leaks 
Invalid read at line 42
Invalid read at line 44
Invalid read at line 45

All 3 errors use after free

Misuse:
1. Unclear ownershop. Two pointers referred to one object, and nothing said which one was responsible for freeing it or who could still use it afterwards. 
2. Use after the end of lifetime. free(a) was treated as the last use of the object, but b was used afterwards
3. Stale pointers left behind. Neither a nor b was set to NULL, so nothing would have failed loudly if one were used.  

2. crash_example
1. Invalid write of size 4
Valgrind classification: Illegal/invalid memory write 

Misuse: dereference of an unchecked NULL return value. 
attempted to write a 4-byte value at line 32 through a NULL pointer - failing to check that a valid object actually existed/was allocated before writing to it. 

2. Process terminating wtih default action of signal 11

Valgrind classification: Fatal Signal/Unmapped Memory access Violation 
Specific memory misuse: Write to an unmapped virtual memory page (0x0)
3. 1024 bytes in 1 block still reachable in loss record 1 of 1

Valgrind classification: Still-Reachable Heap allocation (
Specific Memory Misuse: Non-bug/Abnormal-termination retention of a library-owned buffer


3. heap_example 

1. 6 bytes in 1 block definitely lost 

Valgridn classification: Definite memory leak

Memory Object involved: 
- A 6 byte heap-allocated buffer allocated via malloc in person _new (c:21) called from main (c:51)

Specific memory misuse/Lifetime violation
Memory leak due to lost ownership (missing free)

All other leak categories clean 

4. stack_example
No memcheck errors and no memory leaks 

