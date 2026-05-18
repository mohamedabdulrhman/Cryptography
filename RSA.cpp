#include <iostream>
using namespace std;

// Function to check LW number is prime
bool isPrime(int n) {
    if (n <= 1) return false;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0)
            return false;
    }
    return true;
}

// GCD (Greatest Common Divisor)
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// BExtended Euclidean Algorithm
int modInverse(int e, int phi) {
    int t = 0, newt = 1;
    int r = phi, newr = e;

    while (newr != 0) {
        int q = r / newr;

        int temp = newt;
        newt = t - q * newt;
        t = temp;

        temp = newr;
        newr = r - q * newr;
        r = temp;
    }

    if (r > 1) return -1; // not invertible
    if (t < 0) t += phi;

    return t;
}

// Modular Exponentiation (fast power)
long long modExp(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;

    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;

        base = (base * base) % mod;
        exp /= 2;
    }

    return result;
}

int main() {
    int p, q;

    // Input primes
    cout << "Enter prime number p: ";
    cin >> p;

    cout << "Enter prime number q: ";
    cin >> q;

    if (!isPrime(p) || !isPrime(q)) {
        cout << "Error: p or q is not prime!" << endl;
        return 0;
    }

    // Step 1: n = p * q
    int n = p * q;

    // Step 2: phi(n)
    int phi = (p - 1) * (q - 1);

    // Step 3: choose e
    int e;
    for (e = 2; e < phi; e++) {
        if (gcd(e, phi) == 1)
            break;
    }

    // Step 4: compute d
    int d = modInverse(e, phi);

    // Print keys
    cout << "\n--- RSA Parameters ---" << endl;
    cout << "p = " << p << endl;
    cout << "q = " << q << endl;
    cout << "n = " << n << endl;
    cout << "phi(n) = " << phi << endl;

    cout << "\nPublic Key (e, n): (" << e << ", " << n << ")" << endl;
    cout << "Private Key (d, n): (" << d << ", " << n << ")" << endl;

    // Input plaintext
    int message;
    cout << "\nEnter plaintext (integer): ";
    cin >> message;

    // Encryption
    long long cipher = modExp(message, e, n);
    cout << "Ciphertext: " << cipher << endl;

    // Decryption
    long long decrypted = modExp(cipher, d, n);
    cout << "Decrypted Plaintext: " << decrypted << endl;

    return 0;
}