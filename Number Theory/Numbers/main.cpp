#include <bits/stdc++.h>
using namespace std;

// ==========================================
// 1. Greatest Common Divisor (GCD)
// ==========================================
long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}

// ==========================================
// 2. Least Common Multiple (LCM)
// Note: Uses long long to prevent integer overflow
// ==========================================
long long lcm(long long a, long long b) {
    if (a == 0 || b == 0) return 0;
    return (a / gcd(a, b)) * b;
}

// ==========================================
// 3. Get All Divisors of N (Unsorted)
// Complexity: O(sqrt(N))
// ==========================================
vector<int> get_divisors(int n) {
    vector<int> divisors;
    for (int i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            divisors.push_back(i);
            if (i * i != n) divisors.push_back(n / i); // Add the pair
        }
    }
    return divisors;
}

// ==========================================
// 4. Count Divisors of N
// Complexity: O(sqrt(N))
// ==========================================
int count_divisors(int n) {
    int count = 0;
    for (int i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            count++;
            if (i * i != n) count++;
        }
    }
    return count;
}

// ==========================================
// 5. Compute GCD for an entire array
// ==========================================
int array_gcd(const vector<int>& a) {
    int g = 0;
    for (int x : a) {
        g = gcd(g, x);
    }
    return g;
}

/*
    Notes for explanation:
    LCM(a, 0) = 0
    LCM(a, 1) = a
    LCM(a, a) = a

    GCD(a, 0) = a
    GCD(a, 1) = 1
    GCD(a, a) = a
*/
