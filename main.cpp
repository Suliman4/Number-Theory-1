#include <bits/stdc++.h>
using namespace std;

const int N = 1e6;

// ==========================================
// 1. Sieve of Eratosthenes (Boolean Only - For Prime Checking)
// Complexity: O(N log(log N))
// Note: Outer loop stops at sqrt(N). Best if you ONLY need to check isPrimeCheck[x].
// ==========================================
vector<bool> isPrimeCheck(N + 1, true);

void sieve_boolean_only() {
    isPrimeCheck[0] = false;
    isPrimeCheck[1] = false;
    // CRITICAL: Condition must be <= N, not N + 1 to avoid Out of Bounds
    for (long long i = 2; i * i <= N; i++) {
        if (isPrimeCheck[i] == true) {
            for (long long j = i * i; j <= N; j += i) {
                isPrimeCheck[j] = false;
            }
        }
    }
}

// ==========================================
// 2. Sieve of Eratosthenes (With Primes List - For Factorization)
// Complexity: O(N log(log N))
// Note: Outer loop goes up to N to properly populate the 'primes' vector.
// ==========================================
vector<bool> isPrime(N + 1, true);
vector<long long> primes;

void sieve_for_factorization() {
    isPrime[0] = isPrime[1] = false;
    for (long long i = 2; i <= N; i++) {
        if (isPrime[i]) {
            primes.push_back(i); // Store the prime

            // Start from i * i to prevent redundant operations
            for (long long j = i * i; j <= N; j += i) {
                isPrime[j] = false;
            }
        }
    }
}

// ==========================================
// 3. Prime Factorization (Using Precomputed Sieve)
// Complexity: O(number of primes <= sqrt(N))
// Note: Highly efficient for multiple queries. Requires sieve_for_factorization() to be called first.
// ==========================================
vector<long long> primeFactor_sieve(long long n) {
    vector<long long> factors;
    for (long long p : primes) {
        if (p * p > n) break; // Optimization: Stop checking past sqrt(n)

        while (n % p == 0) {
            factors.push_back(p);
            n /= p;
        }
    }
    // If n > 1, the remaining part is a prime number itself
    if (n > 1) {
        factors.push_back(n);
    }
    return factors;
}

// ==========================================
// 4. Prime Factorization (Standalone / Without Sieve)
// Complexity: O(sqrt(N))
// Note: Use this when N is too large for a sieve (e.g., N = 10^12) and you only have a few queries.
// ==========================================
vector<long long> primeFactor_standalone(long long n) {
    vector<long long> factors;
    for (long long i = 2; i * i <= n; i++) {
        while (n % i == 0) {
            factors.push_back(i);
            n /= i;
        }
    }
    if (n > 1) {
        factors.push_back(n);
    }
    return factors;
}

/*
    Notes for explanation:
    - Sieve Outer Loop Difference:
        * In `sieve_boolean_only`, we stop at `i * i <= N` because any composite number up to N must have a prime factor <= sqrt(N). This is a slight optimization.
        * In `sieve_for_factorization`, we MUST go up to `N` to push all primes (even those > sqrt(N)) into the `primes` vector.
    - Sieve Inner Loop: Explain why `j = i * i`. Smaller multiples like 2*i, 3*i were already crossed out when we processed 2 and 3.
    - Sieve Overflow: Emphasize the use of `long long` in `j = i * i`. If `i` is 10^5, `i * i` becomes 10^10, which causes an integer overflow if you use `int`.
    - Sieve vs Standalone:
        * Use Standalone if N is huge (up to 10^12) but you only need to factorize one or two numbers.
        * Use Sieve if N is smaller (up to 10^7) but you have 10^5 queries (Time Limit Exceeded risk otherwise).
*/
