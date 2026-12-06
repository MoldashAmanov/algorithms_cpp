#include <iostream>
#include <vector>
#include <string>

std::vector<int> computeLPS(const std::string& pattern)
{
    int m = pattern.size();
    std::vector<int> lps(m, 0);
    int len = 0, i = 1;
    while (i < m)
    {
        if (pattern[i] == pattern[len])
        {
            len++;
            lps[i] = len;
            i++;
        }
        else
        {
            if (len != 0)
                len = lps[len - 1];
            else
            {
                lps[i] = 0;
                i++;
            }
        }
    }
    return lps;
}

std::vector<int> KMPSearch(const std::string& text, const std::string& pattern)
{
    std::vector<int> indices;
    if (pattern.empty())
        return indices;     // Защита от пустого образа
    std::vector<int> lps = computeLPS(pattern);
    int i = 0, j = 0;
    while (i < text.size())
    {
        if (pattern[j] == text[i])
        {
            i++;
            j++;
        }
        if (j == pattern.size())
        {
            indices.push_back(i - j);
            j = lps[j - 1];
        }
        else if (i < text.size() && pattern[j] != text[i])
        {
            if (j != 0)
            {
                j = lps[j - 1];
            }
            else
            {
                i++;
            }
        }
    }
    return indices;
}

void printLPS(const std::string& pattern)
{
    std::vector<int> lps = computeLPS(pattern);
    std::cout << "pattern = \"" << pattern << "\"\n";
    std::cout << "  индексы: ";
    for (size_t i = 0; i < pattern.size(); i++)
    {
        std::cout << i << " ";
    }
    std::cout << "\n  символы: ";
    for (char c : pattern)
    {
        std::cout << c << " ";
    }
    std::cout << "\n  LPS:     ";
    for (int x : lps)
    {
        std::cout << x << " ";
    }
    std::cout << "\n\n";
}

void demo(const std::string& text, const std::string& pattern)
{
    std::cout << "=== Поиск \"" << pattern << "\" в \"" << text << "\" ===\n";
    std::vector<int> res = KMPSearch(text, pattern);
    if (res.empty())
        std::cout << "  Совпадений не найдено\n";
    else
    {
        std::cout << "  Найдено в позициях: ";
        for (int p : res)
        {
            std::cout << p << " ";
        }
    }
    std::cout << "\n";
}

int main()
{
    // Примеры LPS-массива
    std::cout << "--- LPS-массивы ---\n";
    printLPS("ABABAC");
    printLPS("AAAA");
    printLPS("ABCDE");

    // Примеры поиска
    std::cout << "--- Поиск подстроки ---\n";
    demo("ABABDABACDABABCABAB", "ABABCABAB");
    demo("AAAAAB", "AAB");
    demo("hello world", "world");
    demo("abcdef", "xyz");
    demo("abcabcabc", "abc");
    demo("abcabcabc", "");

    return 0;
}