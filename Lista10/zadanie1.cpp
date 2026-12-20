#include <iostream>
#include <locale>
#include <string>

int main()
{
    std::locale::global(std::locale(""));
    std::wcout.imbue(std::locale());

    std::wstring text = L"Zażółć gęślą jaźń";
    std::wcout << text << std::endl;

    return 0;
}