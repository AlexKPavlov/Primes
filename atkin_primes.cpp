#include <iostream>
#include <vector>
#include <cmath>

std::vector<int> sieveAtkin(int limit) {
    std::vector<bool> sieve(limit + 1, false);
    int root = std::sqrt(limit);

    for (int x = 1; x <= root; x++) {
        for (int y = 1; y <= root; y++) {
            int n = 4*x*x + y*y;
            if (n <= limit && (n % 12 == 1 || n % 12 == 5))
                sieve[n] = !sieve[n];

            n = 3*x*x + y*y;
            if (n <= limit && n % 12 == 7)
                sieve[n] = !sieve[n];

            n = 3*x*x - y*y;
            if (x > y && n <= limit && n % 12 == 11)
                sieve[n] = !sieve[n];
        }
    }

    for (int i = 5; i <= root; i++) {
        if (sieve[i]) {
            int k = i * i;
            for (int j = k; j <= limit; j += k)
                sieve[j] = false;
        }
    }

    std::vector<int> primes;
    if (limit >= 2) primes.push_back(2);
    if (limit >= 3) primes.push_back(3);

    for (int i = 5; i <= limit; i += 2)
        if (sieve[i])
            primes.push_back(i);

    return primes;
}

int main() {
    int limit = 1000000000;
    auto primes = sieveAtkin(limit);

    std::cout << "Found " << primes.size() << " primes\n";
    return 0;
}
