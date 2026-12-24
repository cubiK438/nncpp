#pragma once

#include <vector>
#include <cstddef>

class Tensor {
private:
    std::vector<double> data_;
    std::vector<std::size_t> shape_;

public:
    Tensor(std::vector<double> values,
           std::vector<std::size_t> shape);

    Tensor operator+(const Tensor& other) const;

    Tensor operator*(const Tensor& other) const;

    Tensor matmul(const Tensor& other) const;
};