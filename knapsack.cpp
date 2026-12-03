#include <iostream>
#include <vector>
#include <algorithm>

int knapsack(int W, const std::vector<int>& weights, const std::vector<int>& values)
{
    int n = weights.size();
    std::vector<int> dp(W + 1, 0);  // dp[j] - макс. стоимость для веса j

    for (int i = 0; i < n; i++)
    {
        // Идем с конца, чтобы не использовать один предмет дважды
        for (int j = W; j >= weights[i]; j--)
        {
            dp[j] = std::max(dp[j], dp[j - weights[i]] + values[i]);
        }
    }
    return dp[W];
}

// Версия с восстановлением выбранных предметов
int knapsackWithItems(int W, const std::vector<int>& weights, const std::vector<int>& values, std::vector<int>& chosen)
{
    int n = weights.size();
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(W + 1, 0));

    // Заполняем таблицу
    for (int i = 1; i <= n; i++)
    {
        for (int j = 0; j <= W; j++)
        {
            dp[i][j] = dp[i - 1][j];    // Не берем предмет i - 1
            if (weights[i - 1] <= j)
            {
                dp[i][j] = std::max(dp[i][j], dp[i - 1][j - weights[i - 1]] + values[i - 1]);
            }
        }
    }

    // Восстанавливаем путь - какие предметы взяты
    int j = W;
    for (int i = n; i > 0; i--)
    {
        if (dp[i][j] != dp[i -1][j])    // Предмет i - 1 был взят
        {
            chosen.push_back(i - 1);
            j -= weights[i - 1];
        }
    }
    std::reverse(chosen.begin(), chosen.end());
    return dp[n][W];
}

void printResult(const std::string& label, int W,
                const std::vector<int>& weights,
                const std::vector<int>& values)
{
    std::cout << "=== " << label << " ===\n";
    std::cout << "Вместимость рюкзака: " << W << "\n";
    std::cout << "Предметы (вес, стоимость): ";
    for (size_t i = 0; i < weights.size(); i++)
    {
        std::cout << "(" << weights[i] << ", " << values[i] << ") ";
    }
    std::cout << "\n";

    std::cout << "Макс. стоимость (1D dp): " << knapsack(W, weights, values) << "\n";

    std::vector<int> chosen;
    int best = knapsackWithItems(W, weights, values, chosen);
    std::cout << "Макс. стоимость (2D dp): " << best << "\n";
    std::cout << "Выбранные предметы (индексы): ";
    for (int idx : chosen)
        std::cout << idx << " ";
    std::cout << "\n\n";
}

int main()
{
    // Пример 1: классический
    {
        int W = 10;
        std::vector<int> weights = {5, 4, 6, 3};
        std::vector<int> values = {10, 40, 30, 50};
        printResult("Пример 1", W, weights, values);
    }

    // Пример 2: все предметы влезают
    {
        int W = 50;
        std::vector<int> weights = {10, 20, 30};
        std::vector<int> values = {60, 100, 120};
        printResult("Пример 2", W, weights, values);
    }

    // Пример 3: только один предмет влезает
    {
        int W = 3;
        std::vector<int> weights = {5, 4, 6};
        std::vector<int> values = {10, 40, 30};
        printResult("Пример 3", W, weights, values);
    }

    // Пример 4: пустой набор
    {
        int W = 10;
        std::vector<int> weights = {};
        std::vector<int> values = {};
        printResult("Пример 4 (нет предметов)", W, weights, values);
    }
    return 0;
}