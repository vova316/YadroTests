#include "sin_gen.h"


std::vector<double> sin_generator(double f, double fs, double phi, double duration){
    std::vector<double> samples;
    size_t n_samples = std::round(fs * duration);
    for(size_t n = 0; n < n_samples; ++n){
        double s = std::sin(2 * PI * (f / fs) * n + phi);
        samples.push_back(s);
    }
    return samples;
}
