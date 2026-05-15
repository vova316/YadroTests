#include <iostream>
#include "sin_gen.h"
#include "quantized.h"
#include "interpolation.h"

int main()
{
    auto discr_signal1 = sin_generator(15.0, 100.0, 0.0, 1.0);
    auto discr_signal2 = sin_generator(15.0, 200.0, 0.0, 1.0);
    auto quant_signal1 = quantize(discr_signal1);
    auto quant_signal2 = quantize(discr_signal2);
    auto restored_signal = restore(quant_signal1);
    auto inter_signal = interpolate(discr_signal1);
    auto inter_16bit = interpolate16bit(quant_signal1);

    std::vector<double> errors = check_error(discr_signal1, restored_signal);
    std::vector<double> errors2 = check_error(discr_signal2, inter_signal);
    std::vector<int16_t> errors3 = check_error(quant_signal2, inter_16bit);


    std::cout << "Исходные точки\tКвантовые точки\tВосстановленные\tПогрешность" << std::endl;
    for(int i = 0; i < quant_signal1.size() - 1; ++i){
        std::cout << discr_signal1[i] << "\t" << quant_signal1[i]
                  << "\t" << restored_signal[i] << "\t" << errors[i] << std::endl;
    }

    std::cout << "Ожидаемые значения\tПолученные значения\tПогрешность" << std::endl;
    for(int i = 0; i < discr_signal2.size() - 1; ++i){
        std::cout << discr_signal2[i] << "\t" << inter_signal[i]
                  << "\t" << errors2[i] << std::endl;
    }

    std::cout << "Ожидаемые значения\tПолученные значения\tПогрешность" << std::endl;
    for(int i = 0; i < quant_signal2.size() - 1; ++i){
        std::cout << quant_signal2[i] << "\t" << inter_16bit[i]
                  << "\t" << errors3[i] << std::endl;
    }

    // std::cout << "Interpolated:" << std::endl;
    // for(int i = 0; i < quant_signal2.size(); ++i){
    //     std::cout << quant_signal2[i] << std::endl;
    // }
    //check_error(sin_generator(45.0, 400.0, 0.0, 1.0), inter_signal);
    // check_error16bit(quant_signal2, inter_16bit);

}
