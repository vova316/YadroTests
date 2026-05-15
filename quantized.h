#ifndef QUANTIZED_H
#define QUANTIZED_H
#include <vector>
#include <cstdint>

#define MAX_INT16 32767

std::vector<int16_t> quantize(const std::vector<double>& signal);

std::vector<double> restore(const std::vector<int16_t>& signal);

template <typename T>
std::vector<T> check_error(const std::vector<T>& original, const std::vector<T>& restored){
    std::vector<T> errors;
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

std::vector<int16_t> check_error16bit(const std::vector<int16_t>& original, const std::vector<int16_t>& restored);

#endif // QUANTIZED_H
