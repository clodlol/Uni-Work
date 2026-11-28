// test_rsa.cpp  (B9)
// Build: cl /std:c++17 /O2 /EHsc rsa.cpp test_rsa.cpp /Fe:test_rsa.exe
// Run:   ./test_rsa
#include <cassert>
#include <iostream>
#include <stdexcept>

#include "rsa.h"

// Runs `call` and checks that it throws std::invalid_argument.
#define ASSERT_THROWS(call)                   \
    do                                        \
    {                                         \
        bool threw_ = false;                  \
        try                                   \
        {                                     \
            call;                             \
        }                                     \
        catch (const std::invalid_argument &) \
        {                                     \
            threw_ = true;                    \
        }                                     \
        assert(threw_);                       \
    } while (0)

int main()
{
    // ---- B0 mul_mod ----
    assert(mul_mod(7, 8, 5) == 1);
    assert(mul_mod(0, 99, 7) == 0);
    assert(mul_mod(123456789012ULL, 987654321098ULL, 1000036000099ULL) ==
           813538246183ULL);

    // ---- B1 mod_exp ----
    assert(mod_exp(3, 644, 645) == 36);
    assert(mod_exp(1819, 13, 2537) == 2081);
    assert(mod_exp(5, 0, 7) == 1);
    assert(mod_exp(2, 1000000000ULL, 1000000007ULL) == 140625001ULL);
    assert(mod_exp(5, 3, 1) == 0); // m = 1 gives 0

    // ---- B2 gcd ----
    assert(gcd(252, 198) == 18);
    assert(gcd(13, 2436) == 1);
    assert(gcd(17, 0) == 17);

    // ---- B3 extended_gcd ----
    {
        long long s, t;
        long long g = extended_gcd(252, 198, s, t);
        assert(g == 18 && s == 4 && t == -5); // 18 = 4*252 - 5*198
        g = extended_gcd(4620, 101, s, t);
        assert(g == 1 && s == -35 && t == 1601); // 1 = -35*4620 + 1601*101
    }

    // ---- B4 mod_inverse ----
    assert(mod_inverse(3, 7) == 5);
    assert(mod_inverse(101, 4620) == 1601);
    assert(mod_inverse(13, 2436) == 937);
    assert(mod_inverse(43, 600) == 307); // negative-s cast pitfall
    ASSERT_THROWS(mod_inverse(2, 6));    // gcd(2, 6) = 2: no inverse

    // ---- B5 is_prime ----
    assert(is_prime(2) && is_prime(2539) && is_prime(1000003));
    assert(!is_prime(0) && !is_prime(1) && !is_prime(2537) && !is_prime(561));

    // ---- B6 generate_keys ----
    {
        uint64 n, d;
        generate_keys(43, 59, 13, n, d);
        assert(n == 2537 && d == 937);
        ASSERT_THROWS(generate_keys(42, 59, 13, n, d)); // 42 not prime
        ASSERT_THROWS(generate_keys(43, 43, 13, n, d)); // p == q
        ASSERT_THROWS(generate_keys(43, 59, 2, n, d));  // gcd(2, 2436) = 2
    }

    // ---- B7 encrypt / decrypt ----
    assert(encrypt(1819, 2537, 13) == 2081);
    assert(encrypt(1415, 2537, 13) == 2182);
    assert(decrypt(981, 2537, 937) == 704);
    assert(decrypt(461, 2537, 937) == 1115);
    ASSERT_THROWS(encrypt(2537, 2537, 13));  // M >= n
    ASSERT_THROWS(decrypt(2537, 2537, 937)); // C >= n

    // ---- B8 block_size / encrypt_text / decrypt_text ----
    assert(block_size(2537) == 2);
    ASSERT_THROWS(block_size(25)); // even "Z" (25) is not < n
    assert(encrypt_text("STOP", 2537, 13) == "2081 2182");
    assert(encrypt_text("Stop!", 2537, 13) == "2081 2182");
    assert(encrypt_text("abc", 2537, 13) == "0001 0027"); // padded to ABCX
    assert(decrypt_text("0981 0461", 2537, 937) == "HELP");
    assert(decrypt_text(encrypt_text("DISCRETE", 2537, 13), 2537, 937) ==
           "DISCRETE");

    std::cout << "All tests passed" << std::endl;

    std::cin.get();
    return 0;
}