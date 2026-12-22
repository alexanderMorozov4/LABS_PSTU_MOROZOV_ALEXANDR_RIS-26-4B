#include <iostream>
#include <clocale>
#include <complex>
using namespace std;

// сложение вещественных чисел
double Summa(double a, double b)
{
    double s = a + b;
    return s;
}

// сложение комплексных чисел
complex<double> Summa(complex<double> ca, complex<double> cb)
{
    complex<double> s = ca + cb;
    return s;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    double a = 12.5;
    double b = -3.75;
    complex<double> ca(4.5, -2.0);
    complex<double> cb(1.5, 7.25);
    cout << "Сумма вещественных чисел: " << Summa(a, b) << endl;
    cout << "Сумма комплексных чисел: " << Summa(ca, cb) << endl;
    return 0;
}
