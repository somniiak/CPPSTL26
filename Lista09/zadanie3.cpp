#include <chrono>
#include <format>
#include <print>
#include <stdexcept>
#include <filesystem>

namespace fs = std::filesystem;

int main(int argc, char** argv)
{
    if (argc <= 1)
        throw std::runtime_error("Podaj ścieżki plików/katalogów!");

    for (int i = 1; i < argc; i++)
    {
        fs::path file(argv[i]);

        if (!fs::exists(file))
        {
            std::println("{} nie istnieje!", file.string());
            continue;
        }

        std::string fileInfo;
        fileInfo += std::format("Nazwa: {}", argv[i]);

        if (fs::is_directory(file))
            fileInfo += std::format("\nTyp: katalog");

        if (fs::is_regular_file(file))
            fileInfo += std::format("\nTyp: plik\nRozmiar pliku: {}",
                fs::file_size(file));
        
        auto time = std::chrono::floor<std::chrono::seconds>(
            fs::last_write_time(file));
        fileInfo += std::format("\nData modyfikacji: {}", time);

        fileInfo += std::format("\nŚcieżka kanoniczna: {}",
            fs::canonical(file).string());

        std::println("{}\n", fileInfo);
    }

    return 0;
}
