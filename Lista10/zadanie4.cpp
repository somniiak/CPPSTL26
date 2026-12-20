#include <algorithm>
#include <iostream>
#include <locale>
#include <string>
#include <vector>

int main()
{
    std::vector<std::wstring> life = {
        L"gżegżółka", L"łasica",    L"łania",    L"lemur",
        L"jeżówka",   L"jałowiec",  L"łubin",    L"łączeń",
        L"łyszczec",  L"złocień",   L"złotokap", L"żeniszek",
        L"żurawka",   L"żeleźniak", L"bąk",      L"bąkojad",
    };

    std::locale pl("pl_PL.UTF-8");
    std::wcout.imbue(pl);

    const std::collate<wchar_t>& coll =
        std::use_facet<std::collate<wchar_t>>(pl);

    std::sort(life.begin(), life.end());

    std::wcout << L"Sortowanie bez kolatora:\n";
    for (const std::wstring& entity : life)
        std::wcout << entity << L" ";
    std::wcout << L"\n";

    std::sort(life.begin(), life.end(),
        [&](const std::wstring& a, const std::wstring& b) {
            return coll.compare(
                a.data(), a.data() + a.size(),
                b.data(), b.data() + b.size()) < 0;
    });

    std::wcout << L"\nSortowanie kolatorem:\n";
    for (const std::wstring& entity : life)
        std::wcout << entity << L" ";
    std::wcout << L"\n";

    return 0;
}