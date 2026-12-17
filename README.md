Simple Stack-Based 32-bit Virtual Machine Build in C++.
**Made with love**

### How it works

The virtual-machine runs in a loop where it executes 3 functions each turn (Fetch , Decode ,Execute).
* Fetch() - Increments the program counter's current position by 1 hence fetching the next instruction.
* Decode() - Decodes the instructions in the program counter to retrieve the data and type of instruction.
* Execute() - uses the decoded information to perform operations on the data.

#### How to use
#### 1. Compile the Stack-vm and Assembler
Run:

```Makefile
make all
```
in the project's root directory to compile the assembler and stack-vm binaries.

#### 2. Create the input file for the assembler
This file contains instructions that should be parsed by the Assembler, it can have any extension(etc .asm , .txt , .svm).

Change to the *build/* directory and create a file named example.svm.

Ensure the contentes of example.svm are as follows.
```asm 
PUSH 2  //push 2 to the stack
PUSH 3	//push 2 to the stack
ADD		//add the two values at the top of the stack
HALT	//stop execution
```
This is a simple programme to add 3 and 2 then stop execution.

#### 3. Parse the input file

While still in the *build/* directory, run:

```bash
./assembler example.asm o.bin
```

This parses the input file and outputs a binary file containing the instructions.

#### 4. Load the Binary file and execute the instruction

While still in the *build/* directory, run:
```
./stack-vm o.bin
```

This loads the instructions in the binary file and executes them.

expected output:
```bash
2
3
add : 2 + 3
5
halt
5
```

### Instructions

In the 32-bit instructions the first 2 bits from the left hold the value for the type while the remaining 30 bits hold the data

```c++
type = 0xc0000000 //mask for the type
data = 0x3fffffff //mask for the data

```

#### Instruction types
* 0 - Positive integer (0x0XXXXXXX)
* 1 - Primitive instruction (0x4XXXXXXX)
* 2- negative integer (0x8XXXXXXX)
* 3 - undefined (0x12XXXXXX)

#### Primitive instructions 

* ADD  (0x40000001) - Add the top-most items in the stack
* HALT  (0x4000000) - Stop the VM from running

### Limitations
Limited set of instruction/operations that can be carried out.
