#include <FFT.h>


void FFT::Transform(std::vector<std::complex<double>> &a)
{
    unsigned int n = a.size();

    if (n == 1)
        return;
    std::vector<std::complex<double>> even(n / 2), odd(n / 2);
    for (unsigned int i = 0; i < n / 2; i++)
    {
        even[i] = a[i * 2];
        odd[i] = a[i * 2 + 1];
    }

    Transform(even);
    Transform(odd);

    for (unsigned int k = 0; k < n / 2; k++)
    {
        std::complex<double> v = std::exp(std::complex<double>(0, -2.0 * PI * k / n)) * odd[k];
        a[k] = even[k] + v;
        a[k + n / 2] = even[k] - v;
    }
}

void FFT::InverseTransform(std::vector<std::complex<double>> &a)
{
    unsigned int n = a.size();

    if (n == 1)
        return;
    std::vector<std::complex<double>> even(n / 2), odd(n / 2);
    for (unsigned int i = 0; i < n / 2; i++)
    {
        even[i] = a[i * 2];
        odd[i] = a[i * 2 + 1];
    }

    InverseTransform(even);
    InverseTransform(odd);

    for (unsigned int k = 0; k < n / 2; k++)
    {
        std::complex<double> v = std::exp(std::complex<double>(0, 2.0 * PI * k / n)) * odd[k];
        a[k] = even[k] + v;
        a[k + n / 2] = even[k] - v;
    }

    for (auto &v : a)
        v /= 2.0;
}

void FFT::SetValues(std::complex<double>& a, double real, double imag) {
    a.real(real);
    a.imag(imag);
}

void FFT::SetValues(std::vector<std::complex<double>>& a, size_t index, double real, double imag) {
    a[index].real(real);
    a[index].imag(imag);
}   