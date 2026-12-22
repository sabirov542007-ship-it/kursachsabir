#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <cmath>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

// Читаем одно число и проверяем всю строку.
long double readNumber(string prompt, long double low,
                       long double high, bool whole)
{
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            cout << "\nВвод прерван.\n";
            exit(0);
        }

        for (char &c : line) {
            if (c == ',')
                c = '.';
        }

        istringstream input(line);
        long double x;
        char extra;
        if (line.find_first_not_of("0123456789.+- \t")
            != string::npos || !(input >> x) || input >> extra) {
            cout << "Ошибка ввода. Введите одно число.\n";
        } else if (x < low || x > high) {
            cout << "Ошибка ввода. Число вне диапазона.\n";
        } else if (whole && x != floor(x)) {
            cout << "Ошибка ввода. Нужны целые месяцы.\n";
        } else {
            return x;
        }
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    const long double limit = 1000000000000.0L;
    cout << "Расчет резерва. Вариант 109\n";
    cout << "Предел стоимости по модулю: 10^12 руб.\n";
    long double book = readNumber(
        "Балансовая стоимость (от 0,01): ", 0.01L, limit, false);
    long double fair = readNumber(
        "Справедливая стоимость: ", -limit, limit, false);
    long double p = readNumber(
        "Вероятность восстановления (0-1): ", 0, 1, false);
    int months = (int)readNumber(
        "Длительность (1-120 мес.): ", 1, 120, true);

    long double loss = book - fair;
    if (loss < 0)
        loss = 0;

    // Округляем резерв до копеек.
    long double reserve = round(loss * (1 - p) * 100) / 100;
    long double adjusted = book - reserve;
    long double level = reserve / book * 100;

    cout << fixed << setprecision(2);
    cout << "Резерв: " << reserve << "\n";
    cout << "Скорректированная стоимость: " << adjusted << "\n";
    cout << "Уровень обесценения: " << level << "%\n";
    if (months < 12)
        cout << "Признак постоянства: временное\n";
    else
        cout << "Признак постоянства: постоянное\n";

    cout << "МСФО 9: нет данных об изменении кредитного риска.\n";
    if (reserve > 0)
        cout << "Учебная проводка: Дт Расходы Кт Резерв "
             << reserve << " руб.\n";
    else
        cout << "Проводка не требуется.\n";
    return 0;
}
