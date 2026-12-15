#include <iostream>
#include <vector>
using namespace std;

bool isPrime(long long x) {
    if (x < 2) return false;
    for (long long i = 2; i * i <= x; i++) {
        if (x % i == 0) return false;
    }
    return true;
}
int main() {
    int t;
    cin >> t;
    while (t--) {
        long long n;
        cin >> n;
        for (long long p = 2; p <= n / 2; p++) {
            if (isPrime(p) && isPrime(n - p)) {
                cout << n << " = " << p << " + " << n - p << endl;
                break;
            }
        }
    }
    return 0;
}

