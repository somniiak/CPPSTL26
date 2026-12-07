#include <iostream>
#include <print>
#include <regex>
#include <string>

// https://regex101.com/r/oYrdQU/1

int main()
{
    const std::regex complex_regex(R"(\(-?[1-9]\d*(?:\.\d+)?[+-]\d+(?:\.\d+)?[Ii]\))");

    std::string input;
    while (true)
    {
        std::print("Liczba: ");
        if (!std::getline(std::cin, input))
                break;

        std::println("{} | {}", input,
            std::regex_match(input, complex_regex) ? "POPRAWNA" : "ZŁA");
    }

    return 0;
}
