#include <iostream>
#include <string>
#include <vector>
#include <map>

using namespace std;

class DeterministicFiniteAutomaton {
private:
    int startState;
    vector<bool> isFinal;
    // Таблиця переходів: transition[стан][символ] = наступний_стан
    vector<map<char, int>> transition;

public:
    DeterministicFiniteAutomaton(int numStates, int start, const vector<int>& finalStates)
        : startState(start), isFinal(numStates, false), transition(numStates) {
        for (int f : finalStates) {
            isFinal[f] = true;
        }
    }

    void addTransition(int from, char symbol, int to) {
        transition[from][symbol] = to;
    }

    bool processWord(const string& word, bool trace = true) {
        int currentState = startState;
        if (trace) {
            cout << "Слово \"" << word << "\": q" << currentState;
        }

        for (char ch : word) {
            if (transition[currentState].find(ch) == transition[currentState].end()) {
                if (trace) {
                    cout << " --(" << ch << ")--> [Недопустимий символ] -> ВIДХИЛЕНО\n";
                }
                return false;
            }
            currentState = transition[currentState][ch];
            if (trace) {
                cout << " --(" << ch << ")--> q" << currentState;
            }
        }

        bool accepted = isFinal[currentState];
        if (trace) {
            cout << (accepted ? " [ПРИЙНЯТО]\n" : " [ВIДХИЛЕНО]\n");
        }
        return accepted;
    }
};

int main() {
    // Ініціалізація автомата для варіанта 7: Q = {q0..q4}, q0 = 0, F = {q4}
    DeterministicFiniteAutomaton dfa(5, 0, {4});

    // Переходи з q0
    dfa.addTransition(0, 'a', 1);
    dfa.addTransition(0, 'b', 2);
    // Переходи з q1
    dfa.addTransition(1, 'a', 3);
    dfa.addTransition(1, 'b', 4);
    // Переходи з q2
    dfa.addTransition(2, 'a', 4);
    dfa.addTransition(2, 'b', 3);
    // Переходи з q3
    dfa.addTransition(3, 'a', 3);
    dfa.addTransition(3, 'b', 4);
    // Переходи з q4
    dfa.addTransition(4, 'a', 4);
    dfa.addTransition(4, 'b', 4);

    vector<string> testWords = {"", "a", "b", "aa", "ab", "ba", "bb", "aab", "bbb", "aaaa"};

    cout << "=== Iмiтацiя роботи ДСА (Завдання 1, варiант 7) ===\n";
    for (const string& w : testWords) {
        dfa.processWord(w);
    }

    // Інтерактивна перевірка власного слова
    string userWord;
    cout << "\nВведiть слово над алфавiтом {a, b} для перевiрки: ";
    if (cin >> userWord) {
        dfa.processWord(userWord);
    }

    return 0;
}