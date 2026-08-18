# SIC Assembler Implementation
**Name:** Tushay Gupta   
**Roll Number:** 230101119  

## Overview
This project contains two implementations of assemblers for the Simplified Instructional Computer architecture:
1. **Two-Pass Assembler** (`twopass.c`)
2. **One-Pass Assembler** (`onepass.c`)

Both assemblers convert SIC/XE assembly language source code into machine-readable object code.

---

## Task Aims

### Two-Pass Assembler
The two-pass assembler processes the source code in two distinct phases:
- **Pass 1**: Scans the source code to build the symbol table and calculate addresses for all labels and instructions
- **Pass 2**: Generates the actual object code using the symbol table created in Pass 1

**Key Features:**
- Handles forward references naturally (symbols used before definition)
- Creates an intermediate file after Pass 1
- Generates complete object code with proper text records

### One-Pass Assembler
The one-pass assembler processes the source code in a single scan:
- Builds the symbol table and generates object code simultaneously
- Uses forward reference resolution to handle symbols that are used before they are defined
- Patches forward references when symbol definitions are encountered

**Key Features:**
- More memory-intensive (maintains object code in memory)
- Efficient single-pass processing
- Dynamic forward reference resolution through backpatching

---

## How to Compile and Run

### Two-Pass Assembler

#### Compilation
```bash
gcc -o twopass twopass.c 
```

#### Execution
```bash
./twopass
```

### One-Pass Assembler

#### Compilation
```bash
gcc -o onepass onepass.c 
```

#### Execution
```bash
./onepass
```

---

## Output Files

### Two-Pass Assembler Output

#### 1. `intermediate.txt`
Contains the intermediate representation after Pass 1:

#### 2. `output.txt`
Contains the object program in standard format:

### One-Pass Assembler Output

#### 1. `output.txt`
Contains the object program (same format as two-pass):

**Note:** One-pass assembler does NOT generate an intermediate file.

---