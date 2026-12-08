#include <iostream>

// Итеративный вариант
long long binPow(long long a, long long n, long long m)
{
    a %= m;
    long long res = 1;
    while (n > 0)
    {
        if (n & 1) res = (res * a) % m;     // Если текущий бит равен 1
        a = (a * a) % m;
        n >>= 1;    // Делим степень на 2 (сдвиг вправо)
    }
    return res;
}

// Рекурсивный вариант (для понимани сути)
long long binPowRecursive(long long a, long long n, long long m)
{
    if (n == 0) return 1;
    long long res = binPowRecursive((a * a) % m, n / 2, m);
    if (n % 2 == 1) res = (res * a) % m;
    return res;
}

int main()
{
    std::cout << "=== Быстрое возведение в степень по модулю ===\n";

    // Проверка совпадений двух реализаций
    std::cout << "--- Сравнение итеративной и рекурсивной версий ---\n";
    for (long long a : {2, 3, 5, 7, 10})
    {
        for (long long n : {0, 1, 5, 10, 20})
        {
            long long m = 1000000007;
            long long r1 = binPow(a, n, m);
            long long r2 = binPowRecursive(a, n, m);
            std::cout << "  " << a << "^" << n << " mod " << m << " = "
                        << r1 << (r1 == r2 ? "  ✔" : "  ✘ (рекурсивная дала " + std::to_string(r2) + ")") << "\n";
        }
    }

    std::cout << "\n--- Примеры по модулю 1000 ---\n";
    std::cout << "  2^10   mod 1000 = " << binPow(2, 10, 1000) << "\n";   // 24
    std::cout << "  3^100  mod 1000 = " << binPow(3, 100, 1000) << "\n";  // 1
    std::cout << "  7^1000 mod 1000 = " << binPow(7, 1000, 1000) << "\n"; // 1
    std::cout << "  5^0    mod 1000 = " << binPow(5, 0, 1000) << "\n";    // 1
    std::cout << "  0^5    mod 1000 = " << binPow(0, 5, 1000) << "\n";    // 0

    std::cout << "\n--- Малые модули ---\n";
    std::cout << "  2^10 mod 7  = " << binPow(2, 10, 7) << "\n";   // 2
    std::cout << "  3^4  mod 5  = " << binPow(3, 4, 5) << "\n";    // 1
    std::cout << "  10^9 mod 3  = " << binPow(10, 9, 3) << "\n";   // 1

    std::cout << "\n--- Большие степени ---\n";
    long long MOD = 1000000007;
    std::cout << "  2^(10^18) mod " << MOD << " = "
              << binPow(2, 1000000000000000000LL, MOD) << "\n";

    return 0;
}