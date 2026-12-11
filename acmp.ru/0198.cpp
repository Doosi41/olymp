// acmp №198 · Система линейных уравнений
// https://acmp.ru/index.asp?main=task&id_task=198
// Сложность: 57%
//
// Примеры:
//   2 / 5 9 62 / 9 -3 54 → 7 3
//   3 / 7 -9 1 2 / 0 6 5 -15 / 3 -3 2 -9 → 8 5 -9

#include <iostream>
#include <vector>

using namespace std;

using Matrix = vector<vector<long long>>;

bool is_prime(int number) {
    for (int factor = 2; 1LL * factor * factor <= number; ++factor) {
        if (number % factor == 0) {
            return false;
        }
    }
    return true;
}

long long power_mod(long long base, int exponent, int modulus) {
    long long result = 1;
    for (; exponent > 0; exponent /= 2) {
        if (exponent % 2 != 0) {
            result = result * base % modulus;
        }
        base = base * base % modulus;
    }
    return result;
}

bool solve_mod(Matrix matrix, int prime, vector<int>& answer) {
    int n = static_cast<int>(matrix.size());
    for (auto& row : matrix) {
        for (long long& coefficient : row) {
            if (coefficient < 0) {
                coefficient += prime;
            }
        }
    }

    for (int column = 0; column < n; ++column) {
        int pivot = column;
        while (pivot < n && matrix[pivot][column] == 0) {
            ++pivot;
        }
        if (pivot == n) {
            return false;
        }
        matrix[pivot].swap(matrix[column]);
        auto& current = matrix[column];
        long long inverse = power_mod(current[column], prime - 2, prime);
        for (int j = column; j <= n; ++j) {
            current[j] = current[j] * inverse % prime;
        }
        for (int i = 0; i < n; ++i) {
            if (i == column || matrix[i][column] == 0) {
                continue;
            }
            long long multiplier = matrix[i][column];
            for (int j = column; j <= n; ++j) {
                matrix[i][j] = (matrix[i][j] + prime - multiplier * current[j] % prime) % prime;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        long long residue = matrix[i][n];
        answer[i] = static_cast<int>(residue > prime / 2 ? residue - prime : residue);
    }
    return true;
}

int main() {
    int n;
    cin >> n;
    Matrix matrix(n, vector<long long>(n + 1));
    for (auto& row : matrix) {
        for (long long& coefficient : row) {
            cin >> coefficient;
        }
    }

    // A nonzero determinant cannot be divisible by every prime tried.
    // The promised small integer roots are recovered from their residues.
    vector<int> answer(n);
    for (int prime = 1'000'000'007; ; prime += 2) {
        if (is_prime(prime) && solve_mod(matrix, prime, answer)) {
            break;
        }
    }
    for (int i = 0; i < n; ++i) {
        cout << answer[i] << (i + 1 == n ? '\n' : ' ');
    }
}
