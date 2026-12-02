#include <algorithm>
#include <fstream>
#include <print>
#include <regex>
#include <stdexcept>
#include <string>

// https://regex101.com/r/a0c85R/1

const std::regex href_regex(
    R"d(<a\s+(?:[^>]*?\s+)?href="(.*?)".*?>)d"
);

int main(int argc, char** argv)
{
    if (argc != 2)
        throw std::runtime_error("Podaj plik do przeskanowania!");

    const std::string filename = argv[1];
    std::ifstream file(filename);

    if (!file.is_open())
        throw std::runtime_error("Nie można otworzyć pliku!");

    std::string line;
    std::smatch match;

    while(std::getline(file, line))
    {
        std::sregex_iterator beg(line.begin(), line.end(), href_regex);
        std::sregex_iterator end;

        std::for_each(beg, end, [](const std::smatch& m) {
           std::println("{}\n{}\n", m.str(), m[1].str());
        });
    }

    return 0;
}
