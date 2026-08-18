# IPLL Assignment 1 Submission

**Name:** Tushay Gupta
**Roll No.:** 230101119 

---

## 1. SET A: Question No. 8
Write a program to print all the non-leap years in the given range (inclusive). Take
the range as user inputs.
Ex:
Input: 2001 2009
Output: 2001 2002 2003 2005 2006 2007 2009

### Assumptions made:
starting year is less than or equal to ending year.

### Commands to Execute:
To assemble, link, and run the program, use the following commands in your terminal:

```bash
nasm -f elf32 230101119_seta.asm -o 230101119_seta.o
ld -m elf_i386 230101119_seta.o -o 230101119_seta
./230101119_seta
```

## 2. SET B: Question No. 12
Given an array of size n, take inputs from the user and add them to the array only if
they satisfy the following conditions: it is a prime and it is a non-duplicate number.
The program stops taking inputs when the array is full. Print the resultant array.

### Assumptions made:
Choose n keeping in mind the memory available on your PC. 

### Commands to Execute:
To assemble, link, and run the program, use the following commands in your terminal:

```bash
nasm -f elf32 -o 230101119_setb12.o 230101119_setb12.asm
ld -m elf_i386 -o 230101119_setb12 230101119_setb12.o
./230101119_setb12
```

## 3. SET B: Question No. 8
Write a program to find the largest and smallest words in terms of the character
count from a given document. Print the words and their lengths on the console.

### Assumptions made:
The program assumes the input string is null-terminated.
The program assumes a "word" is separated only by either the space, or newline, or tab characters.
The program assumes the input string will not exceed 2KB size.

### Commands to Execute:
To assemble, link, and run the program, use the following commands in your terminal:

```bash
nasm -f elf32 -o 230101119_setb8.o 230101119_setb8.asm
ld -m elf_i386 -o 230101119_setb8 230101119_setb8.o
./230101119_setb8
```