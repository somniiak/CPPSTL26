#include <iostream>
#include <print>
#include <regex>
#include <string>

// https://regex101.com/r/iinuQC/1

int main()
{
    const std::regex town_regex(R"([A-Z][a-z]*(?:(?:-|\s+)[A-Z][a-z]*)*)");

    std::string input;
    while (true)
    {
        std::print("Miejscowość: ");
        if (!std::getline(std::cin, input))
                break;

        std::println("{} | {}", input,
            std::regex_match(input, town_regex) ? "POPRAWNA" : "ZŁA");
    }

    return 0;
}
