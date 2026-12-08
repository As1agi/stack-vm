Simple Stack-Based 32-bit Virtual Machine Build in C++.

**Made with love**

### How it works

The virtual-machine runs in a loop where it executes 3 functions each turn (Fetch , Decode ,Execute).
* Fetch() - Increments the program counter's current position by 1 hence fetching the next instruction.
* Decode() - Decodes the instructions in the program counter to retrieve the data and type of instruction.
* Execute() - uses the decoded information to perform operations on the data.

The program lives in main.cpp and is a vector of 32-bit instructions and data.

Before we run the virtual-machine we first have to load the program into memory using the vm.loadProgram() function.

#### example program
Here is an example program to add two numbers then stop the vm.

```C++
int main(){
    STACKVM vm;
    std::vector<i32> prog{3,5,0x40000001,0x40000000,}; 
    vm.loadProgram(prog); //load the programme into memory
    vm.run(); //run the virtual machine
    return 0;
}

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
