#include "stack.hpp"

int main(){
    STACKVM vm;
    std::vector<i32> prog{3,5,0x40000001,2,0x40000001,0x40000000,}; 
    vm.loadProgram(prog);
    vm.run();
    return 0;
}

//01