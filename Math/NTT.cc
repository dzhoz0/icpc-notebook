// Default: MOD = 998244353 (119 * 2^23 + 1), primitive root G = 3.
// You can swap in other NTT-friendly primes, e.g. NTT<1004535809, 3>.
template <int MOD = 998244353, int G = 3>
struct NTT {
    static long long power(long long base, long long exp) {
        long long res = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp & 1) res = res * base % MOD;
            base = base * base % MOD;
            exp >>= 1;
        }
        return res;
    }

    // In-place iterative NTT. `a.size()` MUST be a power of 2.
    // invert = false -> forward NTT; invert = true -> inverse NTT.
    static void transform(vector<long long>& a, bool invert) {
        int n = (int)a.size();
        for (int i = 1, j = 0; i < n; i++) {
            int bit = n >> 1;
            for (; j & bit; bit >>= 1) j ^= bit;
            j ^= bit;
            if (i < j) swap(a[i], a[j]);
        }

        for (int len = 2; len <= n; len <<= 1) {
            long long wlen = power(G, (MOD - 1) / len);
            if (invert) wlen = power(wlen, MOD - 2);
            for (int i = 0; i < n; i += len) {
                long long w = 1;
                for (int j = 0; j < len / 2; j++) {
                    long long u = a[i + j];
                    long long v = a[i + j + len / 2] * w % MOD;
                    a[i + j] = u + v < MOD ? u + v : u + v - MOD;
                    a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + MOD;
                    w = w * wlen % MOD;
                }
            }
        }

        if (invert) {
            long long inv_n = power(n, MOD - 2);
            for (long long& x : a) x = x * inv_n % MOD;
        }
    }

    // Multiplies two polynomials A(x) and B(x) modulo MOD.
    // Input:  a[i] = coeff of x^i in A(x), b[i] = coeff of x^i in B(x) (values in [0, MOD - 1])
    // Output: vector C of size (a.size() + b.size() - 1) where C[k] = sum_{i+j=k} a[i]*b[j] % MOD
    static vector<long long> multiply(vector<long long> a, vector<long long> b) {
        if (a.empty() || b.empty()) return {};
        int res_sz = (int)a.size() + (int)b.size() - 1;
        int n = 1;
        while (n < res_sz) n <<= 1;
        a.resize(n);
        b.resize(n);

        transform(a, false);
        transform(b, false);
        for (int i = 0; i < n; i++) a[i] = a[i] * b[i] % MOD;
        transform(a, true);

        a.resize(res_sz);
        return a;
    }
};

/*
=== HOW TO USE NTT ===
int main() {
    // Represent (1 + 2x + 3x^2) and (4 + 5x) as coefficient vectors:
    vector<long long> A = {1, 2, 3};
    vector<long long> B = {4, 5};

    // Option 1: Call statically with default mod (998244353)
    vector<long long> C = NTT<>::multiply(A, B);
    // C = {4, 13, 22, 15}  ->  4 + 13x + 22x^2 + 15x^3

    // Option 2: Instantiate (C++17) or specify a custom NTT prime
    NTT ntt;
    vector<long long> C2 = ntt.multiply(A, B);
    vector<long long> C3 = NTT<1004535809, 3>::multiply(A, B);
}
*/
