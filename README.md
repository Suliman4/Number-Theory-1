# Basic Number Theory for Competitive Programming

This repository contains foundational C++ implementations for basic Number Theory concepts, specifically focusing on Divisibility, Divisors, Greatest Common Divisor (GCD), and Least Common Multiple (LCM).

## Topics Covered

### 1. Greatest Common Divisor (GCD) [View Code](/Number%20Theory/Numbers/main.cpp#L7-L10)
The GCD of two integers is the largest positive integer that divides each of the integers without a remainder. We use the Euclidean algorithm which is efficient and runs in $O(\log(\min(a, b)))$.

```cpp
long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}
```

### 2. Least Common Multiple (LCM)
The LCM of two integers is the smallest positive integer that is divisible by both numbers. 
**Important:** We compute it using the formula `(a / gcd(a, b)) * b` instead of `(a * b) / gcd(a, b)` to prevent integer overflow during the multiplication step.

```cpp
long long lcm(long long a, long long b) {
    if (a == 0 || b == 0) return 0;
    return (a / gcd(a, b)) * b;
}
```

### 3. Divisors (Generating and Counting)
Finding or counting divisors can be done efficiently in $O(\sqrt{N})$ by iterating up to the square root of $N$. Divisors always come in pairs (e.g., if $d$ divides $N$, then $N/d$ also divides $N$).

#### Get All Divisors (Unsorted)
```cpp
vector<int> get_divisors(int n) {
    vector<int> divisors;
    for (int i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            divisors.push_back(i);
            // Add the pair if it's not a perfect square root
            if (i * i != n) divisors.push_back(n / i); 
        }
    }
    return divisors;
}
```

#### Count Divisors
```cpp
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
```

### 4. GCD of an Entire Array
To find the GCD of multiple numbers, we can iteratively take the GCD of the current result and the next number in the array.

```cpp
int array_gcd(const vector<int>& a) {
    int g = 0; // GCD(x, 0) = x, so 0 is the perfect initial value
    for (int x : a) {
        g = gcd(g, x);
    }
    return g;
}
```

## Mathematical Notes & Edge Cases
Understanding edge cases is crucial in number theory:

**LCM Properties:**
* `LCM(a, 0) = 0`
* `LCM(a, 1) = a`
* `LCM(a, a) = a`

**GCD Properties:**
* `GCD(a, 0) = a`
* `GCD(a, 1) = 1`
* `GCD(a, a) = a`

---
*Happy Coding!*
