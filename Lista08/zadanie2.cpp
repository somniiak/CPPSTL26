#include <iostream>
#include <print>
#include <regex>
#include <string>

// https://regex101.com/r/Kj8unj/1

int main()
{
    const std::string months31 =
        R"((?:0[1-9]|[12][0-9]|3[01])-(?:01|03|05|07|08|10|12))";

    const std::string months30 =
        R"((?:0[1-9]|[12][0-9]|30)-(?:04|06|09|11))";

    const std::string february =
        R"((?:0[1-9]|1[0-9]|2[0-8])-02)";

    const std::regex date_regex(
        "(?:" + months31 + "|" + months30 + "|" + february + ")" + R"(-\d{4})"
    );

    std::string input;
    while (true)
    {
        std::print("Liczba: ");
        if (!std::getline(std::cin, input))
                break;

        std::println("{} | {}", input,
            std::regex_match(input, date_regex) ? "POPRAWNA" : "ZŁA");
    }

    return 0;
}
