#include <iostream>
#include <core/types.h>


int main(){
    std::string_view test{"dsa"};
    engine::core::Symbol lal(test);
    std::cout << lal.value << "\n";
    std::cout << lal.toString() << "\n";
}