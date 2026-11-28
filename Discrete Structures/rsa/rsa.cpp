#include <iostream>
#include <stdexcept>
#include <stack>

#include "rsa.h"

uint64 mul_mod(uint64 a, uint64 b, uint64 m)
{
    if (m == 0)
    {
        throw std::invalid_argument("mul_mod called with m = 0");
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
        throw std::invalid_argument("mod_exp called with m = 0");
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
    std::stack<long long> quotients;

    auto r0 = a;
    auto r1 = b;

    while (r1 != 0)
    {
        quotients.push(r0 / r1);
        auto temp = r0;
        r0 = r1;
        r1 = temp % r1;
    }

    long long x = 1, y = 0;
    while (!quotients.empty())
    {
        auto temp = x;
        x = y;
        y = temp - ((quotients.top()) * y);
        quotients.pop();
    }

    s = x;
    t = y;

    return r0;
}

uint64 mod_inverse(uint64 a, uint64 m)
{
    if (m == 0)
    {
        throw std::invalid_argument("mod_inverse got called with m = 0");
    }

    long long s, t;
    long long gcd = extended_gcd(a, m, s, t);

    if (gcd != 1)
    {
        throw std::invalid_argument("no inverse exists");
    }

    long long r = s % (long long)m;
    if (r < 0)
        r += m;

    return r;
}

bool is_prime(uint64 n)
{
    if (n < 2)
        return false;

    for (uint64 d = 2; d <= n / d; d++)
    {
        if (n % d == 0)
            return false;
    }

    return true;
}

void generate_keys(uint64 p, uint64 q, uint64 e,
                   uint64 &n, uint64 &d)
{
    if (!is_prime(p) || !is_prime(q))
        throw std::invalid_argument("p and q must both be prime");

    if (p == q)
        throw std::invalid_argument("p and q must be distinct");

    uint64 phi = (p - 1) * (q - 1);

    if (e <= 1 || e >= phi || gcd(e, phi) != 1)
        throw std::invalid_argument("e must satisfy 1 < e < phi and gcd(e, phi) = 1");

    uint64 d_tmp = mod_inverse(e, phi);

    n = p * q;
    d = d_tmp;
}

uint64 encrypt(uint64 M, uint64 n, uint64 e)
{
    if (M >= n)
        throw std::invalid_argument("message must be smaller than n");

    return mod_exp(M, e, n);
}

uint64 decrypt(uint64 C, uint64 n, uint64 d)
{
    if (C >= n)
        throw std::invalid_argument("ciphertext must be smaller than n");

    return mod_exp(C, d, n);
}

int block_size(uint64 n)
{
    if (n <= 25)
        throw std::invalid_argument("n too small");

    int k = 1;
    uint64 z = 25;
    while (k < 9)
    {
        z = z * 100 + 25;
        if (z >= n)
            break;
        k++;
    }
    return k;
}

std::string encrypt_text(const std::string &text, uint64 n, uint64 e)
{
    std::string plaintext;
    int k = block_size(n);

    if (k == 0)
        throw std::invalid_argument("block_size returned 0");

    for (char c : text)
    {
        if (!isalpha(c))
            continue;

        if (islower(c))
            c = toupper(c);

        plaintext.push_back(c);
    }

    while (plaintext.size() % k != 0)
    {
        plaintext.push_back('X');
    }

    std::string ciphertext;

    for (uint64 i = 0; i < plaintext.size(); i += k)
    {
        uint64 M = 0;
        for (uint64 j = i; j < i + k; ++j)
        {
            M *= 100;
            M += (plaintext[j] - 'A');
        }

        M = encrypt(M, n, e);

        std::string blockStr = std::to_string(M);
        int nSize = std::to_string(n).size();
        while (blockStr.size() < nSize)
        {
            blockStr.insert(blockStr.begin(), '0');
        }

        ciphertext += blockStr;
        ciphertext += ' ';
    }

    ciphertext.pop_back(); // remove trailing space

    return ciphertext;
}

std::string decrypt_text(const std::string &blocks, uint64 n, uint64 d)
{
    std::string plaintext;
    uint64 num = 0;
    bool hasDigits = false;
    int k = block_size(n);
    if (k == 0)
        throw std::invalid_argument("block_size returned 0");

    for (char c : blocks + " ")
    {
        if (c == ' ')
        {
            if (!hasDigits)
                continue;

            uint64 M = decrypt(num, n, d);
            std::string blockText;
            for (int i = 0; i < k; i++, M /= 100)
            {
                int currChar = M % 100;
                if (currChar > 25)
                    throw std::invalid_argument("invalid char");

                blockText.insert(blockText.begin(), 'A' + currChar);
            }

            plaintext += blockText;

            num = 0;
            hasDigits = false;
            continue;
        }

        if (c < '0' || c > '9')
            throw std::invalid_argument("invalid character");

        num = num * 10 + (c - '0');
        hasDigits = true;
    }

    return plaintext;
}