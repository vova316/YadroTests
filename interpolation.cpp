#include "interpolation.h"
#include "quantized.h"

std::vector<double> interpolate(const std::vector<double>& input_signal){
    std::vector<double> output_signal;
    for(size_t i = 0; i < input_signal.size(); ++i){
        output_signal.push_back(input_signal[i]);
        if(i == input_signal.size() - 1) break;
        double x_prev  = (i >= 1) ? input_signal[i - 1] : input_signal[i];
        double x_curr  = input_signal[i];
        double x_next  = input_signal[i + 1];
        double x_next2 = (i + 2 < input_signal.size()) ? input_signal[i + 2] : input_signal[i + 1];
        double x_new = (9.0 * (x_curr + x_next) - (x_prev + x_next2)) / 16.0;
        output_signal.push_back(x_new);
    }
    return output_signal;
}

std::vector<int16_t> interpolate16bit(const std::vector<int16_t>& input_signal){
    std::vector<int16_t> output_signal;
    for(size_t i = 0; i < input_signal.size(); ++i){
        output_signal.push_back(input_signal[i]);
        if(i == input_signal.size() - 1) break;

        int32_t x_prev  = (i >= 1) ? static_cast<int32_t>(input_signal[i - 1]) : static_cast<int32_t>(input_signal[i]);
        int32_t x_curr  = static_cast<int32_t>(input_signal[i]);
        int32_t x_next  = static_cast<int32_t>(input_signal[i + 1]);
        int32_t x_next2 = (i + 2 < input_signal.size()) ? static_cast<int32_t>(input_signal[i + 2]) : static_cast<int32_t>(input_signal[i + 1]);
        int32_t x_new = (9 * (x_curr + x_next) - (x_prev + x_next2)) / 16;

        if(x_new > MAX_INT16) x_new = MAX_INT16;
        if(x_new < -MAX_INT16 - 1) x_new = -MAX_INT16 - 1;

        output_signal.push_back(static_cast<int16_t>(x_new));
    }
    return output_signal;
}
