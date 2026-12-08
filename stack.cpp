#include "stack.hpp"

/*
* 32 bit instruction set
* first 2 bits are the instruction
* 30 bits for data 
*/


STACKVM::STACKVM(){
    memory.reserve(1000000);
} 

i32 STACKVM::getData(i32 instruction){
    dat = 0x3fffffff;
    dat = instruction & dat;
    return dat;
}

i32 STACKVM::getType(i32 instruction){
    typ = 0xc0000000;
    typ = (typ & instruction) >> 30;
    return typ;
}

void STACKVM::fetch(){
    pc++;
}

void STACKVM::decode(){
    typ = getType(memory[pc]);
    dat = getData(memory[pc]);
}

void STACKVM::execute(){
    //0 == positive interger 2 == negative interger , 1 == primitve
    if (typ == 0 || typ == 2){
        sp++;
        memory[sp]=dat;
    }else if(typ == 1){
        doPrimitive();
    }
}

void STACKVM::doPrimitive(){
    switch (dat)
    {
    case 0:
        std::cout<<"halt"<<std::endl;
        running=0;
        break;
    
    case 1:
        std::cout<<"add : "<<memory[sp-1]<<" + "<< memory[sp]<<std::endl;
        memory[sp-1]=memory[sp]+memory[sp-1];
        sp--; //shrink the sp by uno value
        break;

    default:
        break;
    }
}

void STACKVM::run(){
    pc -=1;
    running=1;
    while(running){
        fetch();
        decode();
        execute();
        std::cout<<memory[sp]<<std::endl;
    }
}

void STACKVM::loadProgram(std::vector<i32> prog){
    for(i32 i=0;i<prog.size();i++){
        memory[pc+i]=prog[i]; 
    }
    
    // std::cout<<"we got here 3"<<std::endl;
}