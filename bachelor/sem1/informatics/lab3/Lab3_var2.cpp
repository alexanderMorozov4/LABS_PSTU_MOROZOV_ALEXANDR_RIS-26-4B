#include <iostream>
#include <iomanip>
#include <cmath>
#include <clocale>

int main() {
    setlocale(LC_ALL, "russian");
    const double PI = 3.14159265358979323846;
    const double a = PI / 5.0;
    const double b = 9.0 * PI / 5.0;
    const int k = 10;
    const int n = 40;
    const double eps = 0.0001;
    double step = (b - a) / k;

    std::cout << "Вычисление функции" << std::endl;
    std::cout << std::fixed << std::setprecision(6);

    for (int j = 0; j <= k; j++) {
        double x = a + j * step;
        double sn = 0.0;
        for (int i = 1; i <= n; i++) {
            sn += std::cos(i * x) / i;
        }

        double se = 0.0;
        int i = 1;
        double term;
        do {
            term = std::cos(i * x) / i;
            se += term;
            i++;
        } while (std::fabs(term) >= eps);

        double y = -std::log(2.0 * std::fabs(std::sin(x / 2.0)));
        std::cout << "X=" << std::setw(8) << x
                  << "   SN=" << std::setw(9) << sn
                  << "   SE=" << std::setw(9) << se
                  << "   Y=" << std::setw(9) << y << std::endl;
    }
    return 0;
}
