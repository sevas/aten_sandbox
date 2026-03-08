#include <torch/torch.h>
#include <iostream>

int main() {
    std::cout << "Hello from ATen!" << std::endl;
    
    // Check if CUDA is available
    if (torch::cuda::is_available()) {
        std::cout << "CUDA is available! Training on GPU." << std::endl;
        std::cout << "CUDA devices: " << torch::cuda::device_count() << std::endl;
    } else {
        std::cout << "CUDA is not available. Training on CPU." << std::endl;
    }
    
    // Create a simple tensor
    torch::Tensor tensor = torch::rand({2, 3});
    std::cout << "Random tensor:" << std::endl << tensor << std::endl;
    
    // If CUDA is available, try creating a CUDA tensor
    if (torch::cuda::is_available()) {
        torch::Tensor cuda_tensor = torch::rand({2, 3}).cuda();
        std::cout << "CUDA tensor:" << std::endl << cuda_tensor << std::endl;
    }
    
    return 0;
}
