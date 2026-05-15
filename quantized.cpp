#include "quantized.h"
#include <cmath>
#include <iostream>

std::vector<int16_t> quantize(const std::vector<double>& signal){
    std::vector<int16_t> quantized_signal;
    for(double n : signal){
        int16_t q = static_cast<int16_t>(std::round(n * MAX_INT16));
        // std::cout << q << std::endl;
        quantized_signal.push_back(q);
    }
    return quantized_signal;
}

std::vector<double> restore(const std::vector<int16_t>& signal){
    std::vector<double> restored_signal;

    for(int16_t s : signal){
        double n = static_cast<double>(s);
        double r = n / MAX_INT16;
        restored_signal.push_back(r);
    }
    return restored_signal;
}


