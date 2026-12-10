#include <cstdint>
#include <filesystem>
#include <iostream>
#include <print>
#include <string>

namespace fs = std::filesystem;

int main()
{
    std::string input;

    while (std::getline(std::cin, input))
    {
        fs::path dir(input);

        if (!fs::exists(dir) || !fs::is_directory(dir))
        {
            std::println(stderr, "{} nie jest istniejącym katalogiem!\n", input);
            continue;
        }

        std::uintmax_t totalSize = 0;
        std::size_t fileCount = 0;

        for (const auto& entry : fs::recursive_directory_iterator(dir))
        {
            if (fs::is_regular_file(entry))
            {
                totalSize += entry.file_size();
                fileCount++;
            }
        }

        std::println("Liczba plików  : {}", fileCount);
        std::println("Łączny rozmiar : {}B\n", totalSize);
    }

    return 0;
}
