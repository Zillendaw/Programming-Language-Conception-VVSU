#include <cmath>  // Математика: exp и abs.
#include <iomanip>  // Настройка вывода чисел.
#include <iostream>  // Вывод в консоль.
#include <limits>  // Свойства числовых типов.

using Int = __int128;  // Int — целое на 128 бит (GCC/Clang).
using Real = double;  // Real — тип для проверки.

// Сетка проверки: x = k / 100. Менять границу можно в пределах [0; 3].
constexpr int DEN = 100;  // Шаг проверки — 1/100.
constexpr int LAST_K = 3 * DEN;  // Последний индекс — 300.

// 1024 = 2^10. BASE = 2^40, SCALE = BASE * BASE = 2^80.
constexpr Int BASE = Int(1024) * 1024 * 1024 * 1024;  // Основание разбиения: 2⁴⁰.
constexpr Int SCALE = BASE * BASE;  // Масштаб: 2⁸⁰.

// Проверки для этой сетки: от 0.01 до 3 все ненулевые аргументы
// с не более чем 74 значащими двоичными разрядами кратны 2^(-80).
static_assert(DEN == 100 && LAST_K >= 0 && LAST_K <= 3 * DEN);  // Проверяем шаг и границы при сборке.
static_assert(std::numeric_limits<Real>::radix == 2 &&  // Требуем двоичный тип Real.
              std::numeric_limits<Real>::digits <= 74,  // Не более 74 значащих битов.
              "Для этого примера требуется двоичный тип данных, содержащий не более 74 значащих битов.");  // Сообщение при нарушении условия.

// Следующее слагаемое ряда. Все величины неотрицательны, i >= 1.
// Нужно term * x_fixed / (SCALE * i), но прямое произведение слишком велико.
Int next_term(Int term, Int x_fixed, int i)  // Считаем следующее слагаемое.
{  // Начало next_term.
    // Разбиваем только term: term = high * BASE + low.
    const Int high = term / BASE;  // Старшая часть — целое частное.
    const Int low = term - high * BASE;  // Младшая часть — остаток.

    // Делим произведение на BASE в два этапа. BASE * BASE = SCALE.
    // Остаток от первого деления уже не может изменить целую часть ответа.
    const Int partial = high * x_fixed + (low * x_fixed) / BASE;  // Умножаем по частям, снимаем один BASE.
    return partial / (BASE * i);  // Делим ещё на BASE и номер члена.
}  // Конец next_term. 

// Только целые числа. На входе x_fixed = x * SCALE, где 0 <= x <= 3.
// На выходе приближение exp(x) * SCALE. iterations включает проверочный ноль.
Int my_exp(Int x_fixed, int& iterations)  // Считаем exp; & передаёт счётчик по ссылке.
{  // Начало my_exp.
    Int term = SCALE;  // Единица в нашем масштабе.
    Int sum = term;  // Сразу учитываем единицу в сумме.
    iterations = 0;  // Сбрасываем счётчик.
    while (term != 0)  // Продолжаем, пока слагаемое не ноль.
    {  // Начало цикла.
        ++iterations;  // Увеличиваем номер слагаемого.
        term = next_term(term, x_fixed, iterations);  // Из предыдущего получаем следующее.
        sum += term;  // Прибавляем его к сумме.
    }  // Конец итерации.
    return sum;  // Возвращаем сумму в масштабе SCALE.
}  // Конец my_exp.

// Вещественные операции — только для подготовки тестовых данных и сравнения.
int main()  // Отсюда запускается программа.
{  // Начало проверки.
    constexpr Real scale = static_cast<Real>(SCALE);  // Переводим масштаб в Real.
    Real max_error = 0;  // Пока максимальная разница равна нулю.
    int worst_k = 0;  // Индекс точки наибольшего расхождения.
    int matches = 0;  // Счётчик полных совпадений.
    int max_iterations = 0;  // Максимум проходов цикла.
    std::cout << "Значащих битов Real: " << std::numeric_limits<Real>::digits << '\n';  // Печатаем число значащих битов.
    std::cout << "x\tmy_exp\tstd::exp\t|разница|\tитераций\n";  // Печатаем названия столбцов.

    for (int k = 0; k <= LAST_K; ++k)  // Перебираем 301 точку: от 0 до 300 по k.
    {  // Начало проверки одной точки.
        // Один и тот же аргумент для обеих функций, включая его округление в Real.
        const Real x = static_cast<Real>(k) / DEN;  // Получаем x без целочисленного деления.
        const Int x_fixed = static_cast<Int>(x * scale);  // Кодируем тот же x целым числом.
        int iterations = 0;  // Счётчик для этой точки.
        const Int raw = my_exp(x_fixed, iterations);  // Считаем сами, получаем и число итераций.
        const Real approx = static_cast<Real>(raw) / scale;  // Снимаем масштаб для сравнения.
        const Real reference = std::exp(x);  // Считаем библиотечной функцией.
        const Real error = std::abs(approx - reference);  // Находим модуль разницы.

        // Сравниваем сами числа, а не напечатанные строки. Без допуска epsilon.
        if (approx == reference) ++matches;  // При точном равенстве засчитываем совпадение.
        if (error > max_error)  // Нашли разницу больше прежней?
        {  // Начало обновления максимума.
            max_error = error;  // Запоминаем разницу.
            worst_k = k;  // Запоминаем индекс точки.
        }  // Конец обновления.
        if (iterations > max_iterations) max_iterations = iterations;  // Обновляем максимум итераций.

        std::cout << std::fixed << std::setprecision(2) << x << '\t'  // Печатаем x с двумя знаками после запятой.
                  << std::setprecision(std::numeric_limits<Real>::max_digits10)  // Задаём число знаков для результатов.
                  << approx << '\t' << reference << '\t'  // Печатаем оба результата.
                  << std::scientific << std::setprecision(6) << error << '\t'  // Печатаем разницу в научной записи.
                  << iterations << '\n';  // Печатаем число итераций, завершаем строку.
    }  // Конец перебора точек.
    std::cout << "Точных совпадений: " << matches << " из " << LAST_K + 1 << '\n'  // Печатаем число совпадений и всех точек.
              << "Максимум итераций: " << max_iterations << '\n'  // Печатаем максимум итераций.
              << "Максимальное расхождение: " << max_error;  // Печатаем наибольшую разницу.
    if (max_error > 0)  // Были расхождения?
        std::cout << " при x = " << std::fixed << std::setprecision(2)  // Если да, готовим вывод x.
                  << static_cast<Real>(worst_k) / DEN;  // Восстанавливаем x по индексу и выводим.
    std::cout << '\n';  // Переводим строку.
}  // Конец программы.
