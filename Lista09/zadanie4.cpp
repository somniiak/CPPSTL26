#include <algorithm>
#include <filesystem>
#include <iostream>
#include <print>
#include <string>
#include <vector>

namespace fs = std::filesystem;

int main()
{
    std::string input;

    while(std::getline(std::cin, input))
    {
        fs::path dir(input);

        if (!fs::exists(dir) || !fs::is_directory(dir))
        {
            std::println(stderr, "{} nie jest istniejącym katalogiem!", input);
            continue;
        }

        std::vector<fs::path> directories;
        std::vector<fs::path> files;

        for (const auto& entry : fs::directory_iterator(dir))
        {
            if (entry.is_directory())
                directories.push_back(entry.path().filename());
            else
                files.push_back(entry.path().filename());
        }

        std::sort(directories.begin(), directories.end());
        std::sort(files.begin(), files.end());

        for(const auto& directory : directories)
            std::println("├─ {}/", directory.string());

        for(const auto& file : files)
            std::println("├─ {}", file.string());

        std::println();
    }

    return 0;
}