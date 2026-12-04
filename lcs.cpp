#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

std::string findLCS(const std::string& s1, const std::string& s2)
{
    int n = s1.size(), m = s2.size();
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            if (s1[i - 1] == s2[j - 1])
            {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } 
            else
            {
                dp[i][j] = std::max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    // Восстановление строки
    std::string lcs = "";
    int i = n, j = m;
    while (i > 0 && j > 0)
    {
        if (s1[i - 1] == s2[j - 1])
        {
            lcs = s1[i - 1] + lcs;
            i--;
            j--;
        }
        else if (dp[i - 1][j] > dp[i][j - 1])
        {
            i--;
        }
        else
        {
            j--;
        }
    }
    return lcs;
}

void demo(const std::string& s1, const std::string& s2)
{
    std::string lcs = findLCS(s1, s2);
    std::cout << "s1 = \"" << s1 << "\"\n";
    std::cout << "s2 = \"" << s2 << "\"\n";
    std::cout << "LCS = \"" << lcs << "\" (длина " << lcs.size() << ")\n\n";
}

int main()
{
    demo("ABCBDAB", "BDCABA");       // классический пример
    demo("AGGTAB", "GXTXAYB");       // из учебников
    demo("ABCDEF", "ABCDEF");        // идентичные строки
    demo("ABC", "DEF");              // нет общих символов
    demo("", "ABC");                 // пустая строка
    demo("AB", "BA");                // общие символы в разном порядке
    demo("aaaa", "aa");              // повторяющиеся символы

    return 0;
}