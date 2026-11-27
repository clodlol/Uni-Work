#include <iostream>
#include <stdexcept>

#include <rsa.h>

uint64 mul_mod(uint64 a, uint64 b, uint64 m)
{
    if (m == 0)
    {
        throw std::invalid_argument("mul_mod called with m = 0\n");
    }

    a %= m;
    b %= m;
    uint64 res = 0;
    while (b > 0)
    {
        if ((b & 1) == 1)
        {
            res = (res + a) % m;
        }

        a = (a + a) % m;
        b /= 2;
    }

    return res;
}

uint64 mod_exp(uint64 b, uint64 n, uint64 m)
{
    if (m == 0)
    {
        throw std::invalid_argument("mod_exp called with m = 0\n");
    }

    uint64 x = 1 % m;
    uint64 power = b % m;
    while (n > 0)
    {
        if ((n & 1) == 1)
        {
            x = mul_mod(x, power, m);
        }
        power = mul_mod(power, power, m);
        n = n / 2;
    }

    return x;
}

uint64 gcd(uint64 a, uint64 b)
{
    return (b == 0) ? a : gcd(b, a % b);
}

long long extended_gcd(long long a, long long b,
                       long long &s, long long &t)
{
}