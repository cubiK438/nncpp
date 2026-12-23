#include "tensor.hpp"
#include <utility>
#include <limits>
#include <stdexcept>

Tensor::Tensor(std::vector<double> values, std::vector<std::size_t> shape) : data_(std::move(values)), shape_(std::move(shape)) {
    std::size_t product = 1;
    
    bool has_zero_dim = false;

    for(std::size_t n : shape_){
        if(n == 0){
            has_zero_dim = true;
            break;
        }
    }

    if(has_zero_dim) product = 0;

    else{
        for(std::size_t n : shape_){
            if(product > std::numeric_limits<std::size_t>::max() / n){
                throw std::overflow_error("tensor dimensions overflow");
            }

            product *= n;
            }
        }

        if(data_.size()!=product){
            throw std::invalid_argument("tensor shape doesnot match the tensor");
        }
    
}

Tensor Tensor::operator+(const Tensor& other) const{
    if(shape_!=other.shape_){
        throw std::invalid_argument("the tensor shapes must match");
    }

    std::vector<double> result(data_.size());

    for(std::size_t i = 0; i < data_.size(); i++){
        result[i] = data_[i] + other.data_[i];
    }

    return Tensor(std::move(result),shape_); // passing the result to the constructor
    // should not move shape_, cause shape_ is a part of the current tensor too, so we only copy it

}