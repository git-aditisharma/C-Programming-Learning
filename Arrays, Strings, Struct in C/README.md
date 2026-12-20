**Array & String**
An array is a collection of data items of the same type.
Items are stored at contiguous memory locations.
It can store collections of derived data types, such as pointers, structures, etc.
The size of an array must be defined at creation.
The first element is at index 0.
An array can be one-dimensional (like a list) or two-dimensional (like a table).

Q1. Where is an array saved while the program is running?
Ans: 
A local array is usually stored in RAM, inside the stack memory of the function where it is declared. Its elements are stored next to each other in continuous memory locations. This makes accessing array elements faster and easier.
Q2. How does the computer know the byte space it needs to skip?
Ans: 
The computer checks the data type of the array to know the size of each element. For example, an int usually takes 4 bytes. So, moving to the next element means skipping 4 bytes. The memory offsets become +0, +4, +8 and +12.
Q3. What is the simple math equation the computer uses to calculate the exact address of an array slot?
Ans: 
The formula is:
Address = Base Address + (Index × Size of Each Element)
It calculates the address by multiplying the index by the size of one element and adding it to the starting address of the array.

Q4. What is the technical name of the concept where an array acts like a memory pointer?
Ans:
It is called Array-to-Pointer Decay. In most expressions, an array name automatically converts into a pointer to its first element. This allows us to use pointer arithmetic with arrays.
Q5. How many steps forward does the computer take in memory when you write arr + 1?
Ans:
It moves forward by one element, not one byte. If arr is an integer array and each integer takes 4 bytes, arr + 1 moves 4 bytes ahead. For a character array, it moves only 1 byte.
Q6. Where does the bare array name arr point to when used without any brackets?
Ans: 
The array name arr points to the address of its first element, which is at index 0. Therefore, arr and &arr[0] represent the same starting address in most expressions.
Q4. Which operation is happening under the hood when the compiler turns arr[0] into *arr?
Ans: It is called Dereferencing. It means accessing the value stored at a memory address. In C, arr[0] is equivalent to *(arr + 0) or *arr.

Q5. What specific character automatically fills the leftover fifth byte (index 4) when you declare char name[5] = {'C', 'a', 't', '\0'};?
Ans: 
The leftover fifth byte is automatically filled with the null character ('\0'), which has a value of 0. In C, when an array is initialized with fewer values than its size, the remaining elements are automatically set to zero.
Q6. How does the compiler determine the exact size of the array when you leave the brackets empty in char name[] = "Cat";?
Ans:
The compiler counts the characters in the string and adds one extra byte for the null character ('\0'). Since "Cat" has 3 letters, the total array size becomes 4 bytes.
Q7. Where does the compiler store the pre-made, read-only block "Cat\0" before copying it onto the stack?
Ans:
Typically, the compiler stores the string literal in a read-only memory section called .rodata. When the program runs, its contents are copied into the local array, usually stored on the stack. This allows the local array to be modified without changing the original string literal.
Q8. Why does the compiler place characters one by one for char name[5] = {'C', 'a', 't', '\0'}; instead of loading a single ready-made block?
Ans:
Because the values are written inside curly braces as individual character elements, not as a string literal. The compiler initializes each array position separately. Any remaining positions are automatically filled with zero.

Q9. What single index do you pass to printf("%s"); to print "Dog"?
Ans:
We pass index 2, using list[2]. In a two-dimensional character array, each row stores one complete string. Since "Dog" is in the third row, its index is 2. The %s format specifier prints the string until it reaches '\0'.
Q10. How many total bytes does char list[3][10] reserve on the stack?
Ans: 
It reserves 30 bytes in total. There are 3 rows with 10 characters each, and each char takes 1 byte. Therefore, 3 × 10 × 1 = 30 bytes.
Q11. Where do the extra hidden \0 characters come from inside row 0 after 'C', 'a', 't'?
Ans: 
The extra null characters come from automatic zero-initialization. Since "Cat" uses only 4 bytes, including its ending '\0', the remaining 6 positions are automatically filled with '\0' when the array is initialized with that string.
Q12. Why does putting "Supercomputer" (13 letters) into list[2] cause a bug or crash?
Ans: 
"Supercomputer" requires 14 bytes, including the ending null character ('\0'). However, each row has only 10 bytes. This causes a buffer overflow because the string exceeds the available memory space. It can overwrite other data or cause unexpected program behaviour or a crash.

**Structure**
What specific punctuation mark or operator do you use to access a single item inside a struct variable?
Ans:
You select an individual member of a struct using the period/dot operator (.) for instance, record.id or record.score. When working through a struct pointer instead of a direct value, you dereference and select in one step with the arrow operator (->), as in ptr->id.
How does the computer arrange the variables of a struct inside its physical hardware RAM chip?
Ans: 
The compiler packs a struct's members into a single contiguous span following their declared sequence, and the operating system maps that logical layout into addressable RAM cells. Keeping fields adjacent and aligned lets the processor fetch them in fewer memory bus cycles rather than splitting reads across boundaries.
Where does the extra space come from when the system reports a struct is 8 bytes large, even though its variables only add up to 5 bytes?
Ans:
Those overhead bytes come from alignment padding inserted by the compiler. If a struct contains a 4-byte integer and a 1-byte character (5 bytes of payload), hardware alignment requirements often force unused gap bytes such as 3 padding bytes so the overall footprint rounds up to 8 bytes for efficient CPU access.
Which keyword must you type at the very beginning when creating your own custom compound data type blueprint in C?
Ans: 
Start the definition with struct. It declares a composite record template that bundles heterogeneous fields under one type, for example, struct Course { ... }; before you instantiate variables of that type in main().


