#ifndef INTERPOLATION_H
#define INTERPOLATION_H
#include <vector>
#include <cstdint>

// #define sinc(x) std::sin(3.1415 * (x)) / 3.1415 * (x)

std::vector<double> interpolate(const std::vector<double>& input_signal);
std::vector<int16_t> interpolate16bit(const std::vector<int16_t>& input_signal);

#endif // INTERPOLATION_H
