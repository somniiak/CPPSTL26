#include <algorithm>
#include <cmath>
#include <fstream>
#include <functional>
#include <iterator>
#include <print>
#include <vector>

int main()
{
    std::ifstream file("zadanie1.txt");

    if (!file.is_open())
        throw std::runtime_error("Nie można otworzyć pliku!");

    std::istream_iterator<double> fileReader(file), fileReaderEOF;
    std::vector<double> numbers(fileReader, fileReaderEOF);

    double avg = std::ranges::fold_left(
        numbers, 0.0, std::plus{}) / numbers.size();

    double dev = std::sqrt(
        std::ranges::fold_left(
            numbers, 0.0, [avg](double acc, const double xi) {
                return acc + std::pow(xi - avg, 2);
            }) / numbers.size());

    std::println("Średnia                : {:.3f}", avg);
    std::println("Odchylenie standardowe : {:.3f}", dev);

    return 0;
}