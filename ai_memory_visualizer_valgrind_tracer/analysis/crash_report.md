1. Description of Crash 
Executing ./crash_example results in a segmentation fault 

2. Root cause analysis 
The root cause is an ungrauded NULL pointer dereference in main at line 32. the progrma attempts a 4-byte write through pointer whose value is NULL without verify that a valid memory object was allocated or that the pointer is non-null. 

Full Causal Chain 
1. Initialisation int *nums = null* 
2. n = 0 leaves pointer NULL with n = 0, 
3. Missing precondition or null check, execution done without checking ptr != NULL or guarding the write with n > 0
4. The cpu attempts to write 4 bytes to virtual address 0x0
5. Memcheck Trap
	Valgrind memcheck sees address 0x0 has no valid addressa	bility
6. Aborted teardown because the segmentation fault terminates the process immediatlye cleanup never runs leaving the 1,024 byte buffer unfreed (still reachable) in valgrin leak summary 

Why memory access is unvalid & undefined behaviour category
Null pointer dereference is the undefined behaviour category
Writing throuh 0x0 is therefore not a temporal lifetime-error or a spatial out of bounds error but an invalid object access to a non-existent unmapped target 

Ai possible explanations included that arrays were allocated memory based on or the incorrect handling of empty arrays. It did identify the most direct explanation was the dereferencing of a NULL pointer.  
