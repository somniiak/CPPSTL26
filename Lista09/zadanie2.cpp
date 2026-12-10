#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iterator>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>

int totient(int n)
{
    int count = 0;

    for (int i = 1; i <= n; i++)
        if (std::gcd(i, n) == 1)
            count++;
    
    return count;
}

int main(int argc, char** argv)
{
    if (argc != 2)
        throw std::invalid_argument("Podaj dodatnią liczbę naturalną!");

    int num = std::stoi(argv[1]);
    std::vector<int> values(num);

    std::generate(values.begin(), values.end(), [i = 1]() mutable {
        return totient(i++);
    });

    std::ofstream file("phi.txt");
    std::ostream_iterator<int> totientIter(file, "; ");
    std::copy(values.cbegin(), values.cend(), totientIter);

    return 0;
}