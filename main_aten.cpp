//#include <ATen/Tensor.h>
//#include <ATen/ops/zeros.h>
//#include <ATen/ops/rand.h>
#include <ATen/ATen.h>


#include <iostream>

int main() {
    std::cout << "Hello from ATen!" << std::endl;

    at::Tensor tensor = at::rand({2, 3});

    at::Tensor zero_tensor = at::zeros({2, 3});
    //at::Tensor zero_tensor = at::Tensor{};

    std::cout << "Random tensor:" << std::endl << tensor << std::endl;
    std::cout << "Zero tensor:" << std::endl << zero_tensor << std::endl;
    
    return 0;
}
