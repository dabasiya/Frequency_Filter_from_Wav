#pragma once

#include <vector>
#include <complex>

#define PI 3.14159265358979323846

class FFT {
    public:
        static void Transform(std::vector<std::complex<double>>& a);
        static void InverseTransform(std::vector<std::complex<double>>& a);
        static void SetValues(std::complex<double>& a, double real, double imag);
        static void SetValues(std::vector<std::complex<double>>& a, size_t index, double real, double imag);
};