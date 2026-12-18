#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

using Int = __int128;  // Целочисленный тип GCC/Clang на x86-64.
using Real = double;   // Тип аргумента и результата при сравнении.

constexpr int DEN = 100;          // Шаг проверки: 1/100.
constexpr int LAST_K = 3 * DEN;   // От 0 до 3 включительно.
constexpr Int SCALE = 2'305'843'009'213'693'952LL;  // 2^61. Так храним единицу.

// Границы, для которых проверены точность входа и отсутствие переполнения.
static_assert(DEN == 100 && LAST_K >= 0 && LAST_K <= 3 * DEN);
static_assert(std::numeric_limits<Real>::radix == 2 &&
              std::numeric_limits<Real>::digits == 53);

// Условие использования: 0 <= x <= 3. Масштабирование скрыто от main.
double my_exp(double x)
{
    constexpr double scale = static_cast<double>(SCALE);
    const Int x_fixed = static_cast<Int>(x * scale);  // Вход: double -> целое.

    Int term = SCALE;  // Нулевое слагаемое — единица в масштабе SCALE.
    Int sum = term;
    for (int i = 1; term != 0; ++i)
    {
        // Следующее слагаемое: предыдущее умножаем на x и делим на i.
        // Убираем один лишний масштаб. На [0; 3] произведение < 2^127.
        term = term * x_fixed / (SCALE * i);
        sum += term;
    }

    return static_cast<double>(sum) / scale;  // Выход: целое -> double.
}

// Проверка: одну и ту же точку передаём своей функции и std::exp.
int main()
{
    Real max_error = 0;
    int worst_k = 0;
    int matches = 0;

    std::cout << "Значащих битов Real: " << std::numeric_limits<Real>::digits << '\n';
    std::cout << "x\tmy_exp\tstd::exp\t|разница|\n";

    for (int k = 0; k <= LAST_K; ++k)
    {
        const Real x = static_cast<Real>(k) / DEN;
        const Real approx = my_exp(x);
        const Real reference = std::exp(x);
        const Real error = std::abs(approx - reference);

        // Сравниваем сами числа, а не строки на экране. Без допуска epsilon.
        if (approx == reference) ++matches;
        if (error > max_error)
        {
            max_error = error;
            worst_k = k;
        }

        std::cout << std::fixed << std::setprecision(2) << x << '\t'
                  << std::setprecision(std::numeric_limits<Real>::max_digits10)
                  << approx << '\t' << reference << '\t'
                  << std::scientific << std::setprecision(6) << error << '\n';
    }
    std::cout << "Точных совпадений: " << matches << " из " << LAST_K + 1 << '\n'
              << "Максимальное расхождение: " << max_error;
    if (max_error > 0)
        std::cout << " при x = " << std::fixed << std::setprecision(2)
                  << static_cast<Real>(worst_k) / DEN;
    std::cout << '\n';
}
