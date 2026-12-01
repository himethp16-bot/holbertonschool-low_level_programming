1. Stack vs Heap 
Creation: Stack memory is created by the compiler on function entry while heap memory is created by the programmer through malloc. 
Destruction: Stack is also destroyed by the compiler on function return and heap is detroyed by the programmer using free or at the exit of the process.
Size: Stack is fixed when compiling while Heap is chosen at run time (len + 1, b * sizeof(int))
Access: Stack is accessed by variable name while Heap is only through a pointer
Growth in output: Stack is Downward e504 -> e4d4 -> e4a4, while heap is upward 06b0 -> 06d0 -> 06f0
Order of death: Stack is last-in, first out while Heap is any order
Bugs seen in this example: in the stack none while in heap there is leak, use after free

2. Variable lifetimes 
A stack obbject lives from entry to exit of function call. A heap object lives from malloc to free. 

stack_example: nested lifetimes
marker lives for a whole walk_stack call, including the recursion beneath it. Every dump_fram call is a separate, short lifetime.                 e0   e1   e2   e3   x3   x2   x1   x0
marker0 = 0      ████ ████ ████ ████ ████ ████ ████ ████
marker1 = 10          ████ ████ ████ ████ ████ ████
marker2 = 20               ████ ████ ████ ████
marker3 = 30                    ████ ████
dump_frame       ·    ·    ·    ·    ·    ·    ·    ·

Columns are the eight printing events (e = enter, x = exit). The marker intervals next and the innermost dies first. This is why marker prints the same value at enter and exit. Each . is a distinc dump_fram call holding its own local_int, local_buf, p_local and label, which exist only for that call. That makes 8 separate lifetimes of each. 

heap_example

Object 		Region		Born 		Dies
----------------------------------------------------------------
alice,		stack(main)	main entry	main return
bob
----------------------------------------------------------------
Person
Alice		heap		1st malloc,in	free(p) in
@06b0				person_new	person_free_
						partial
----------------------------------------------------------------
"Alice"		heap		2nd malloc	never (the OS
copy						reclaims it at 
@06d0 						exit
----------------------------------------------------------------
Person		heap		3rd malloc	free(bob)
Bob @06f0
----------------------------------------------------------------
"Bob"		heap		4th malloc	free(bob->name),
copy						free(bob)
@0710		
----------------------------------------------------------------
p,len,i		stack		each call	each return
		(person_new)	
----------------------------------------------------------------
person_new's fram dies on return, but both heap blocks it created survive. Heap lifetimes are not scop=bound and they don't nest. allocation order was A, A.name, B, B.name and death order was B.name, B, A. 

aliasing_example

Object		Region		Born		Dies
---------------------------------------------------------------
int[5]		heap		malloc(20) in	free(a)
block @56b0			make_numbers
---------------------------------------------------------------
arr		stack		call		return (the
		(make_numbers)			block outlives
						it)
----------------------------------------------------------------a,b 		stack (main)	main entry 	main return
----------------------------------------------------------------

a and b outlive the block they point to, which is the root of the bug. 

crash_example

nums lives for all of main, but no heap object is ever born. the process ends abnormally at nums[0] = 42. Nothing is unwound, so the later printf and free never run. 

3. Pointer aliasing
Two pointers alias when they refer to the same live object. Equal addresses are not enough.

Pointer 	Refers to 		Alias relationship
---------------------------------------------------------------
p_local		local_int in the same	Alias: *p_local = local
		dump_frame call		_int, for that call only					(8 independent pairs)
---------------------------------------------------------------
local_buf	&local_buf[0]		Array-to-pointer decay, 
(printed with				so no separate pointer 
%p)					stored
---------------------------------------------------------------
&marker		marker			Handed to printf only;
					nothing stores it 
---------------------------------------------------------------
label 		a string literal	Not an alias of any
		in static data		stack object

No pointer refers into another frame, so there are no cross-frame aliases. Values move between frames, not pointers. 

Same address does not mean same object. Both marker and local_int print indentical addresses at enter and exit but they differ in kind: 
- marker's two prints are the same object, one fram alive the whole time. 
- local_int's two prints are different objects: two separate calls rusing teh same slot at different times. They never coexist, so they can't alias. 

*heap_example

Pointer		Value		Refers to 	Aliased by
--------------------------------------------------------------
alice 		06b0		Person A	p in person_new,						until it returns						p in person_free						_partial, during						that call
---------------------------------------------------------------
alice->name	06d0 		"Alice"		nothing, so it
(a field inside			copy		is the only poi	the heap block)					nter
----------------------------------------------------------------
bob		06f0		Person B	p in the person_						new, during the							call
---------------------------------------------------------------
bob->name	0710		"Bob"		nothing	
				copy				
----------------------------------------------------------------
name		static		the literal	nothing		paramter	address		"Alice"
----------------------------------------------------------------

- Ownership transfer: person_new's p is copied out to alice, then p dies. After that, alice tis the sole owner of block A. 
- Equal content isn't aliasing: the literal "alice" and the heapcopy hold the same characters but sit at different addresses, so modifying one never affects the other. 
- How the leak forms: person_free_partial(alice) amkes p a temporary alias of alice, and free(p) kills the struct both refer to, The struct held the only pointer to 06d0, so that block is now alive but unreachable. 
- Why the order matters for Bob: bob->name is read before free(bob). Reversing the two lines would read a field o freed memory. 

aliasing_example

Step 	Event		Block ...56b0	a		b
---------------------------------------------------------------	1	malloc(20)	born		(held by arr)	NULL
----------------------------------------------------------------
2	make_numbers	alive; arr dies	...56b0		NULL	
	returns
----------------------------------------------------------------3	b = a		alive		...56b0		...56b0
----------------------------------------------------------------4	print a[2],b[2]	alive		22		22
----------------------------------------------------------------5	free(a)		dead		dangling	dangling----------------------------------------------------------------6	read b[2]	dead				use-afte							r-free
----------------------------------------------------------------7	write b[3]	dead				use-afte	= 1234						r free w							rite
----------------------------------------------------------------8 	read b[3]	dead				use-afte							r-free 								read	----------------------------------------------------------------9 	main returns			dies		dies

- Steps 3 to 4 are aliasing: one object, two names with a[i] = b[i]
- free(a) invalidates b too, because the alloator only sees an address, not names. 

crash_example
arr in allocate_numbers and nums in main both hold 0x0, but they are not aliases. NULL refers to no object, so there is nothing to alias. nums[0] = 42 dereferences a pointer with no referent. 

4. AI validation 
In my first run through of putting the output of make file through AI and asking it to create the memory maps. One mistake it created was that it inferred in the heap_example that "bob" was never freed and was possibly the leak. 

Looking through the fource code myself I could see that "bob" was freed and that it was in fact "alice->name" that was not. The AI did ask for the source code so that it could check its inferences so once I provided the source code it was able to correct its own inference and fix its mistake.
