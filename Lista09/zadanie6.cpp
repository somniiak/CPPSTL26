#include <exception>
#include <filesystem>
#include <iostream>
#include <print>
#include <set>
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

        std::set<fs::path> toRemove;

        for (const auto& entry : fs::recursive_directory_iterator(dir))
        {
            auto path = entry.path();

            if (entry.is_regular_file() && path.extension() == ".cbp")
                toRemove.insert(path.parent_path() / "bin");

            if (entry.is_directory() && path.filename() == ".idea")
                toRemove.insert(path.parent_path() / "cmake-build-debug" / "CMakeFiles");
        }

        if (toRemove.empty())
        {
            std::println("W katalogu nie znaleziono projektów Code::Blocks ani CLion!\n");
            continue;
        }

        for (const auto& path : toRemove)
        {
            if (!fs::is_directory(path)){
                std::println("Pomijanie {}", path.string());
                continue;
            }

            try {
                std::println(stderr, "Usuwanie {}...", path.string());
                fs::remove_all(path);
            } catch (const std::exception& ex) {
                std::println(stderr, "Nie można usunąć katalogu {}\n{}",
                    path.string(), ex.what());
            }
        }
        
    }

    return 0;
}