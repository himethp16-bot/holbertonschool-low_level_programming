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

3. heap_example 

1. 6 bytes in 1 block definitely lost 

Valgridn classification: Definite memory leak

Memory Object involved: 
- A 6 byte heap-allocated buffer allocated via malloc in person _new (c:21) called from main (c:51)

Specific memory misuse/Lifetime violation
Memory leak due to lost ownership (missing free)

All other leak categories clean 
