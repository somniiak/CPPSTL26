#include <ctime>
#include <iomanip>
#include <ios>
#include <iostream>
#include <locale>
#include <vector>

int main()
{
    std::vector<std::locale> locales = {
        std::locale("en_US.UTF-8"),
        std::locale("en_GB.UTF-8"),
        std::locale("ja_JP.UTF-8"),
        std::locale("de_DE.UTF-8"),
        std::locale("pl_PL.UTF-8"),
    };

    for (const std::locale& locale : locales) {
        std::cout.imbue(locale);
        std::cout << locale.name() << ":\n";

        std::cout << "Liczby całkowite:\n";
        std::cout << 67 << ", " << 69 << ", " << 71 << "\n";

        std::cout << "Liczby zmiennoprzecinkowe:\n";
        std::cout << std::fixed << std::setprecision(2);
        std::cout << 21.37 << ", " << 67.69 << ", " << 42.00 << "\n";

        std::cout << "Wartości pieniężne:\n";
        std::cout << std::showbase;
        std::cout << std::put_money(42) << ", ";
        std::cout << std::put_money(21.37) << ", ";
        std::cout << std::put_money(6.7) << "\n";

        std::tm date1{};
        date1.tm_year = 2000 - 1900;
        date1.tm_mon = 12 - 1;
        date1.tm_mday = 21;
        date1.tm_hour = 13;
        date1.tm_min = 54;

        std::tm date2{};
        date2.tm_year = 2025 - 1900;
        date2.tm_mon = 5 - 1;
        date2.tm_mday = 13;
        date2.tm_hour = 15;
        date2.tm_min = 42;

        time_t curtime = time(nullptr);
        std::tm date3 = *localtime(&curtime);

        std::cout << "Daty i godziny:\n";
        std::cout << std::put_time(&date1, "%x %X") << "\n";
        std::cout << std::put_time(&date2, "%x %X") << "\n";
        std::cout << std::put_time(&date3, "%x %X") << "\n";


        std::cout << std::endl;
    }

    return 0;
}