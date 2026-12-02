#include <iostream>
#include <print>
#include <regex>
#include <string>

// https://www.regular-expressions.info/numericranges.html
// https://regex101.com/r/RWEf14/1

int main()
{
    const std::regex time_regex(R"((?:[01][0-9]|2[0-3]):[0-5][0-9](?::[0-5][0-9])?)");

    std::string input;
    while (true)
    {
        std::print("Liczba: ");
        if (!std::getline(std::cin, input))
                break;

        std::println("{} | {}", input,
            std::regex_match(input, time_regex) ? "POPRAWNA" : "ZŁA");
    }

    return 0;
}
