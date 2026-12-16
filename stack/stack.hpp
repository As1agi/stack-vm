#ifndef STACK_H
#define STACK_H

#include<vector>
#include<iostream>
typedef int32_t i32;

class STACKVM {
    i32 pc=100;
    i32 sp=0; //grows upwards
    i32 typ=0;
    i32 dat=0;
    i32 running=0;
   
    i32 getData(i32 instruction);
    i32 getType(i32 instruction);

    std::vector<i32> memory;

    void fetch();
    void decode();
    void execute();
    void doPrimitive();

    public:
        STACKVM();
        void run();
        void loadProgram(std::vector<i32> program);
};

#endif