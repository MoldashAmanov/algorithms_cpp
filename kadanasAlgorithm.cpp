#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

int maxSubarraySum(const std::vector<int>& arr)
{
    int max_so_far = INT_MIN, current_max = 0;
    for (int x : arr)
    {
        current_max = std::max(x, current_max + x);
        max_so_far = std::max(max_so_far, current_max);
    }
    return max_so_far;
}

// Версия с возвратом границ подмассива
int maxSubarraySumWithRange(const std::vector<int>& arr, int& start, int& end)
{
    int max_so_far = INT_MIN, current_max = 0;
    int cur_start = 0;
    start = 0;
    end = 0;

    for (int i = 0; i < (int)arr.size(); i++)
    {
        if (current_max + arr[i] < arr[i])      // Начинаем новый подмассив с i
        {
            current_max = arr[i];
            cur_start = i;
        }
        else
        {
            current_max += arr[i];
        }

        if (current_max > max_so_far)
        {
            max_so_far = current_max;
            start = cur_start;
            end = i;
        }
    }
    return max_so_far;
}

void demo(const std::string& label, const std::vector<int>& arr)
{
    std::cout << "=== " << label << " ===\n";
    std::cout << "Массив: [";
    for (size_t i = 0; i < arr.size(); i++)
    {
        std::cout << arr[i];
        if (i + 1 < arr.size())
            std::cout << ", ";
    }
    std::cout << "]\n";

    std::cout << "Макс. сумма (Кадане): " << maxSubarraySum(arr) << "\n";

    if (!arr.empty())
    {
        int s, e;
        int best = maxSubarraySumWithRange(arr, s, e);
        std::cout << "Подмассив: [" << s << ".." << e << "] = [";
        for (int i = s; i <= e; i++)
        {
            std::cout << arr[i];
            if (i < e)
                std::cout << ", ";
        }
        std::cout << "], сумма = " << best << "\n";
    }
    std::cout << "\n";
}

int main()
{
    demo("Классический", {-2, 1, -3, 4, -1, 2, 1, -5, 4});
    demo("Все отрицательные", {-5, -2, -8, -1, -4});
    demo("Все положительные", {1, 2, 3, 4, 5});
    demo("Один элемент", {42});
    demo("Чередование", {5, -10, 5, -10, 5});
    demo("Пустой массив", {});

    return 0;
}