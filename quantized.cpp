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
// template <typename T>
// std::vector<T> check_error(const std::vector<T>& original, const std::vector<T>& restored){
//     std::vector<T> errors;
//     for(int i = 0; i < original.size(); ++i){
//         if(i == original.size() - 1) break;
//         double s = original.at(i);
//         double r = restored.at(i);
//         double error = r - s;
//         errors.push_back(error);
//         // std::cout << error << std::endl;
//     }
//     return errors;

// }

std::vector<int16_t> check_error16bit(const std::vector<int16_t>& original, const std::vector<int16_t>& restored){
    std::vector<int16_t> errors;
    for(int i = 0; i < original.size(); ++i){
        if(i == original.size() - 1) break;
        double s = original.at(i);
        double r = restored.at(i);
        double error = r - s;
        errors.push_back(error);
        // std::cout << error << std::endl;
    }
    return errors;

}
