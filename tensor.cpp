#include "tensor.hpp"
#include <utility>
#include <limits>
#include <stdexcept>
#include <iostream>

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
        throw std::invalid_argument("the tensors shapes must match");
    }

    std::vector<double> result(data_.size());

    for(std::size_t i = 0; i < data_.size(); i++){
        result[i] = data_[i] + other.data_[i];
    }

    return Tensor(std::move(result),shape_); // passing the result to the constructor
    // should not move shape_, cause shape_ is a part of the current tensor too, so we only copy it

}

Tensor Tensor::operator*(const Tensor& other) const{
    if(shape_!=other.shape_){
        throw std::invalid_argument("the tensors shapes must match");
    }

    std::vector<double> result(data_.size());

    for(std::size_t i = 0; i < data_.size(); i++){
        result[i] = data_[i] * other.data_[i];
    }

    return Tensor(std::move(result),shape_);
}

Tensor Tensor::matmul(const Tensor& other) const {
    if(shape_.size()!=2 || other.shape_.size()!=2){
        throw std::invalid_argument("the matrix must be a 2d matrix");
    }

    if(shape_[1]!=other.shape_[0]){
        throw std::invalid_argument("matrix dimensions are incompatible");
    }

    if (other.shape_[1] != 0 &&
    shape_[0] > std::numeric_limits<std::size_t>::max()
                 / other.shape_[1]) {
    throw std::overflow_error("Matrix result dimensions overflow");
}

    std::vector<double> result(shape_[0] * other.shape_[1]);

    for (std::size_t i = 0; i < shape_[0]; i++) {
        for (std::size_t j = 0; j < other.shape_[1]; j++) {
            double sum = 0; // Accumulator for C[i][j]

            for (std::size_t k = 0; k < shape_[1]; k++) {
                sum += data_[i * shape_[1] + k] * other.data_[k * other.shape_[1] + j];
            }

            result[i * other.shape_[1] + j] = sum;
        }
    }

    return Tensor(std::move(result),{shape_[0], other.shape_[1]});
}

const std::vector<std::size_t>& Tensor::shape() const {
    return shape_;
}

std::size_t Tensor::numel() const{
    return data_.size();
}

double& Tensor::at(const std::vector<std::size_t>& indices){

    if(shape_.size()!=indices.size()){
        throw std::out_of_range("invalid dimensions");
    }

    for(std::size_t i  = 0;i<shape_.size();i++){
        if(shape_[i]<=indices[i]){
            throw std::out_of_range("indices exceeds dimension of the vector");
        }
    }

    std::size_t flat_index = 0;

    for (std::size_t i = 0; i < indices.size(); i++) {
        flat_index = flat_index * shape_[i] + indices[i];
    }

    return data_[flat_index];
}


const double& Tensor::at(const std::vector<std::size_t>& indices) const{
    if(shape_.size()!=indices.size()){
        throw std::out_of_range("invalid dimensions");
    }

    for(std::size_t i  = 0;i<shape_.size();i++){
        if(shape_[i]<=indices[i]){
            throw std::out_of_range("indices exceeds dimension of the vector");
        }
    }

    std::size_t flat_index = 0;

    for (std::size_t i = 0; i < indices.size(); i++) {
        flat_index = flat_index * shape_[i] + indices[i];
    }

    return data_[flat_index];
}

void Tensor::print() const{
    if(shape_.empty()){
        std::cout << "Tensor(shape = [] )\n";
        std::cout << data_[0] << "\n";
        return;
    }

    if(shape_.size() == 1 && shape_[0] == 0){
        std::cout << "Empty vector \n";
        return;
    }

    if(shape_.size() == 1){
        std::cout << "Tensor(shape = [" << shape_[0] << "])\n";

        std::cout << "[ ";
        
        for(std::size_t i = 0;i<data_.size();i++){
            std::cout << data_[i] << (i + 1 < data_.size() ? ", " : "");
        }

        std::cout << "] \n";

        return;
    }

    if (shape_.size() == 2) {
    std::cout << "Tensor(shape = [" << shape_[0]
              << ", " << shape_[1] << "])\n";

    std::cout << "[\n";

    for (std::size_t i = 0; i < shape_[0]; i++) {
        std::cout << "    [";

        for (std::size_t j = 0; j < shape_[1]; j++) {
            std::cout << at({i, j});

            if (j + 1 < shape_[1])
                std::cout << ", ";
        }

        std::cout << "]";

        if (i + 1 < shape_[0])
            std::cout << ",";

        std::cout << "\n";
    }

    std::cout << "]\n";
    }
}