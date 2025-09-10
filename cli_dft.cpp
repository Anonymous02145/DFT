#include <complex>
#include <iostream>
#include <vector>
#include <cmath>


class DFT {
public:
    std::vector<std::complex<double>> xf;

    std::vector<std::complex<double>> dft(const std::vector<std::complex<double>> &x) {
        int N = x.size();
        xf.resize(N);

        for (int k = 0; k < N; k++) {
            std::complex<double> sum(0.0, 0.0);
            for (int n = 0; n < N; n++) {
                double angle = -2.0 * M_PI * k * n / N;
                std::complex<double> W(std::cos(angle), std::sin(angle));
                sum += x[n] * W;
            }
            xf[k] = sum;
        }
        return xf;
    }

    double magnitude(double a, double b) {
        return std::sqrt(a*a + b*b);
    }
};

int main() {
    DFT dft_calculator;
    std::vector<std::complex<double>> signal_input = {1.3, 2.3, 3.3, 4.3, 5.3};
    std::vector<std::complex<double>> signal_output = dft_calculator.dft(signal_input);

    for (size_t i = 0; i < signal_output.size(); i++) {
        std::cout << "signal_output[" << i << "] = " << signal_output[i] << "\n";
        double mag = dft_calculator.magnitude(signal_output[i].real(),
                                              signal_output[i].imag());
        std::cout << "Magnitude[" << i << "] = " << mag << "\n";
    }

    return 0;
}
