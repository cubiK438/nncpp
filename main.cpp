#include "tensor.hpp"
#include <iostream>
#include <stdexcept>

int main() {

    //Normal matrix
    // try {
    //     Tensor matrix({1, 2, 3, 4, 5, 6}, {2, 3});
    //     std::cout << "Normal matrix: PASSED\n";
    // }
    // catch (const std::exception& e) {
    //     std::cout << "Normal matrix: FAILED - " << e.what() << '\n';
    // }


    // //Scalar
    // try {
    //     Tensor scalar({5.0}, {});
    //     std::cout << "Scalar tensor: PASSED\n";
    // }
    // catch (const std::exception& e) {
    //     std::cout << "Scalar tensor: FAILED - " << e.what() << '\n';
    // }


    // //Zero-sized tensor
    // try {
    //     Tensor empty({}, {2, 0, 3});
    //     std::cout << "Zero-sized tensor: PASSED\n";
    // }
    // catch (const std::exception& e) {
    //     std::cout << "Zero-sized tensor: FAILED - " << e.what() << '\n';
    // }


    // // Invalid shape
    // try {
    //     Tensor invalid({1, 2, 3, 4, 5}, {2, 3});
    //     std::cout << "Invalid shape: FAILED (should have thrown)\n";
    // }
    // catch (const std::invalid_argument& e) {
    //     std::cout << "Invalid shape: PASSED (exception caught)\n";
    // }


    // try {
    // std::cout << "Creating t1...\n";
    // Tensor t1({1, 2, 3, 4, 5, 6}, {2, 3});

    // std::cout << "Creating t2...\n";
    // Tensor t2({1, 2, 3, 4, 5, 6}, {2, 3});

    // std::cout << "Performing addition...\n";
    // Tensor res = t1 + t2;

    // std::cout << "Addition works!\n";
    // }
    // catch (const std::exception& e) {
    //     std::cout << "Error: " << e.what() << '\n';
    // }

    try{
        Tensor t1({1, 2, 3, 4, 5, 6}, {2, 3});
        Tensor t2({1, 2, 3, 4, 5, 6}, {2, 3});
        Tensor res = t1 * t2;

        std::cout <<"element wise product works";

    }
    catch (const std::exception& e) {
         std::cout << "Error: " << e.what() << '\n';
     }

     try{
        Tensor A({1, 2, 3, 4, 5, 6}, {2, 3});
        Tensor B({7, 8, 9, 10, 11, 12}, {3, 2});

        Tensor C = A.matmul(B);

        std::cout <<"matmul works";
     }
     catch(const std::exception& e) {
         std::cout << "Error: " << e.what() << '\n';
     }
}