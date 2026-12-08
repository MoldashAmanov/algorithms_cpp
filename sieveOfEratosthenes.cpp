#include <iostream>
#include <vector>

std::vector<int> sieveOfEratosthenes(int n)
{
    std::vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;

    for (int p = 2; p * p <= n; p++)
    {
        if (is_prime[p])
        {
            for (int i = p * p; i <= n; i += p)
                is_prime[i] = false;
        }
    }
    std::vector<int> primes;
    for (int p = 2; p <= n; p++)
    {
        if (is_prime[p])
            primes.push_back(p);
    }
    return primes;
}

// Проверка: является ли число простым (через то же решето)
bool isPrime(int n)
{
    if (n < 2) 
        return false;
    std::vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int p = 2; p * p <= n; p++)
        if (is_prime[p])
            for (int i = p * p; i <= n; i += p)
                is_prime[i] = false;
    return is_prime[n];
}

void demo(int n)
{
    std::cout << "=== Простые числа до " << n << " ===\n";
    std::vector<int> primes = sieveOfEratosthenes(n);
    std::cout << "Найдено простых: " << primes.size() << "\n";
    std::cout << "Список: ";
    for (int p : primes) std::cout << p << " ";
    std::cout << "\n\n";
}

int main()
{
    demo(10);
    demo(30);
    demo(50);
    demo(1);
    demo(0);
    demo(2);

    std::cout << "=== Проверка isPrime ===\n";
    for (int x : {1, 2, 3, 4, 17, 25, 29, 97, 100})
        std::cout << "  isPrime(" << x << ") = " << (isPrime(x) ? "true" : "false") << "\n";
    
    return 0;
}