#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>

using Int = std::int64_t;
constexpr Int SCALE = 10'000'000'000'000'000LL;
constexpr Int DEN = 100;

// Вход: k от 0 до 100 означает x = k / 100.
// Выход: целое число, которое означает приближение exp(x) в масштабе SCALE.
Int my_exp(Int k)
{
    Int term = SCALE;  // первое слагаемое: 1
    Int sum = term;
    
    for (Int i = 1; term != 0 ; i++)
    {
		term = term * k / (DEN * i);
		
		sum += term;
	}

    return sum;
}

// Ниже — только проверка. Она не участвует в вычислении my_exp.
int main()
{
    long double max_error = -1;
    Int worst_k = 0;
    std::cout << "x\tmy_exp\t\t\tstd::exp\t\t|difference|\n";
    for (Int k = 0; k <= DEN; ++k) {
        const Int raw = my_exp(k);
        const long double x = static_cast<long double>(k) / DEN;
        const long double approx = static_cast<long double>(raw) / SCALE;
        const long double reference = std::exp(x);
        const long double error = std::abs(approx - reference);
        if (error > max_error) {
            max_error = error;
            worst_k = k;
        }
        std::cout << std::fixed << std::setprecision(2) << x << '\t'
                  << std::setprecision(17) << approx << '\t' << reference << '\t'
                  << std::scientific << std::setprecision(6) << error << '\n';
    }
    std::cout << "Points: " << DEN + 1 << "\nMax |difference|: " << max_error
              << " at x = " << std::fixed << std::setprecision(2)
              << static_cast<long double>(worst_k) / DEN << '\n';
}
