#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Обчислення факторіала
unsigned long long factorial(int n) {
    unsigned long long res = 1;
    for (int i = 2; i <= n; ++i) {
        res *= i;
    }
    return res;
}

// Формула перестановок з повтореннями: n! / (n1! * n2! * ... * nk!)
unsigned long long permutationsWithRepetition(const vector<int>& counts) {
    int total = 0;
    unsigned long long denominator = 1;
    for (int c : counts) {
        total += c;
        denominator *= factorial(c);
    }
    return factorial(total) / denominator;
}

int main() {
    // Дані варіанта 7: 4 запити на A, 3 запити на B, 2 запити на C
    int nA = 4, nB = 3, nC = 2;
    vector<int> counts = {nA, nB, nC};

    unsigned long long formulaResult = permutationsWithRepetition(counts);

    cout << "=== Завдання 3 (Варiант 7: Load Balancing) ===\n";
    cout << "Розподiл запитiв: Server-A = " << nA
         << ", Server-B = " << nB
         << ", Server-C = " << nC << "\n";
    cout << "Кiлькiсть послiдовностей за формулою: " << formulaResult << "\n\n";

    // Пряма генерація всіх унікальних послідовностей для перевірки
    string sequence = string(nA, 'A') + string(nB, 'B') + string(nC, 'C');
    sort(sequence.begin(), sequence.end());

    unsigned long long generatedCount = 0;
    cout << "Першi 10 прикладiв послiдовностей вiдправки:\n";
    do {
        if (generatedCount < 10) {
            cout << "  " << (generatedCount + 1) << ". " << sequence << "\n";
        }
        generatedCount++;
    } while (next_permutation(sequence.begin(), sequence.end()));

    cout << "\nПiдтверджено прямим перебором: " << generatedCount << " послiдовностей.\n";

    return 0;
}