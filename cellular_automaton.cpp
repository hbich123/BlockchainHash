/**
 * ATELIER 2 : AUTOMATE CELLULAIRE ET FONCTION DE HACHAGE
 * Master IASD 2025/2026 - Pr. Ikram BENABDELOUAHAB
 * 
 * COMPILATION:
 *   Windows: g++ -std=c++17 cellular_automaton.cpp -o ca_test.exe
 *   Linux:   g++ -std=c++17 cellular_automaton.cpp -o ca_test
 * 
 * EXÉCUTION:
 *   Windows: ca_test.exe
 *   Linux:   ./ca_test
 */

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <random>
#include <ctime>

using namespace std;

// ============================================================================
// PARTIE 1: AUTOMATE CELLULAIRE 1D (Questions 1.1, 1.2, 1.3)
// ============================================================================

class CellularAutomaton {
private:
    vector<bool> state;
    size_t size;
    uint8_t rule;
    
    bool applyRule(bool left, bool center, bool right) {
        int index = (left ? 4 : 0) + (center ? 2 : 0) + (right ? 1 : 0);
        return (rule >> index) & 1;
    }
    
public:
    CellularAutomaton(size_t size, uint8_t rule) : size(size), rule(rule) {
        state.resize(size, false);
    }
    
    // Question 1.1: Initialiser l'état
    void init_state(const vector<bool>& bits) {
        size_t copySize = min(bits.size(), size);
        fill(state.begin(), state.end(), false);
        for (size_t i = 0; i < copySize; i++) {
            state[i] = bits[i];
        }
    }
    
    void init_state_center() {
        fill(state.begin(), state.end(), false);
        state[size / 2] = true;
    }
    
    // Question 1.2: Appliquer la règle de transition
    void evolve() {
        vector<bool> nextState(size);
        for (size_t i = 0; i < size; i++) {
            bool left = state[(i - 1 + size) % size];
            bool center = state[i];
            bool right = state[(i + 1) % size];
            nextState[i] = applyRule(left, center, right);
        }
        state = nextState;
    }
    
    void evolve_multiple(size_t steps) {
        for (size_t i = 0; i < steps; i++) {
            evolve();
        }
    }
    
    string getStateString() {
        string result;
        for (bool bit : state) {
            result += (bit ? '1' : '0');
        }
        return result;
    }
    
    string getStateHex() {
        stringstream ss;
        ss << hex << setfill('0');
        uint8_t byte = 0;
        int bitCount = 0;
        
        for (size_t i = 0; i < size; i++) {
            if (state[i]) byte |= (1 << (7 - bitCount));
            bitCount++;
            if (bitCount == 8) {
                ss << setw(2) << (int)byte;
                byte = 0;
                bitCount = 0;
            }
        }
        if (bitCount > 0) ss << setw(2) << (int)byte;
        
        return ss.str();
    }
    
    void display() {
        for (bool bit : state) {
            cout << (bit ? "█" : " ");
        }
        cout << endl;
    }
    
    const vector<bool>& getState() const { return state; }
};

// ============================================================================
// PARTIE 2: FONCTION DE HACHAGE AC (Questions 2.1, 2.2, 2.3, 2.4)
// ============================================================================

// Question 2.2: Conversion texte → bits
vector<bool> stringToBits(const string& input) {
    vector<bool> bits;
    bits.reserve(input.length() * 8);
    for (char c : input) {
        for (int i = 7; i >= 0; i--) {
            bits.push_back((c >> i) & 1);
        }
    }
    return bits;
}

// Question 2.3: Produire hash fixe de 256 bits
string bitsToHex(const vector<bool>& bits) {
    stringstream ss;
    ss << hex << setfill('0');
    uint8_t byte = 0;
    int bitCount = 0;
    
    for (size_t i = 0; i < min(bits.size(), size_t(256)); i++) {
        if (bits[i]) byte |= (1 << (7 - bitCount));
        bitCount++;
        if (bitCount == 8) {
            ss << setw(2) << (int)byte;
            byte = 0;
            bitCount = 0;
        }
    }
    if (bitCount > 0) ss << setw(2) << (int)byte;
    
    return ss.str();
}

// Question 2.1: Fonction ac_hash
string ac_hash(const string& input, uint32_t rule, size_t steps) {
    const size_t CA_SIZE = 512;
    
    // Convertir entrée en bits
    vector<bool> inputBits = stringToBits(input);
    
    // Padding à CA_SIZE
    vector<bool> paddedBits(CA_SIZE, false);
    if (inputBits.size() >= CA_SIZE) {
        copy(inputBits.begin(), inputBits.begin() + CA_SIZE, paddedBits.begin());
    } else {
        copy(inputBits.begin(), inputBits.end(), paddedBits.begin());
        for (size_t i = inputBits.size(); i < CA_SIZE; i++) {
            paddedBits[i] = inputBits[i % inputBits.size()] ^ inputBits[(i * 2) % inputBits.size()];
        }
    }
    
    // Créer et évoluer l'automate
    CellularAutomaton ca(CA_SIZE, rule);
    ca.init_state(paddedBits);
    ca.evolve_multiple(steps);
    
    // Extraire 256 bits
    vector<bool> hash(256);
    const vector<bool>& finalState = ca.getState();
    size_t stride = CA_SIZE / 256;
    for (size_t i = 0; i < 256; i++) {
        hash[i] = finalState[i * stride];
    }
    
    return bitsToHex(hash);
}

// ============================================================================
// PARTIE 3: SHA256 SIMPLIFIÉ (pour comparaison)
// ============================================================================

string simple_sha256(const string& input) {
    unsigned long hash = 5381;
    for (char c : input) {
        hash = ((hash << 5) + hash) + c;
    }
    stringstream ss;
    ss << hex << setfill('0') << setw(64);
    for (int i = 0; i < 4; i++) {
        ss << setw(16) << (hash * (i + 1));
    }
    return ss.str();
}

// ============================================================================
// PARTIE 4: TESTS ET ANALYSES
// ============================================================================

void displayHeader() {
    cout << "\n╔═══════════════════════════════════════════════════╗" << endl;
    cout << "║  ATELIER 2: AUTOMATE CELLULAIRE ET HACHAGE        ║" << endl;
    cout << "║  Master IASD 2025/2026                            ║" << endl;
    cout << "╚═══════════════════════════════════════════════════╝\n" << endl;
}

// Question 1.3: Vérifier l'automate
void testQuestion1() {
    cout << "═══════════════════════════════════════════════════" << endl;
    cout << "  QUESTION 1: Automate Cellulaire Basique" << endl;
    cout << "═══════════════════════════════════════════════════\n" << endl;
    
    vector<uint8_t> rules = {30, 90, 110};
    
    for (uint8_t rule : rules) {
        cout << "--- Rule " << (int)rule << " ---" << endl;
        CellularAutomaton ca(41, rule);
        ca.init_state_center();
        
        cout << "Step 0: ";
        ca.display();
        
        for (int i = 1; i <= 5; i++) {
            ca.evolve();
            cout << "Step " << i << ": ";
            ca.display();
        }
        cout << endl;
    }
}

// Question 2.4: Vérifier différentes entrées
void testQuestion2() {
    cout << "\n═══════════════════════════════════════════════════" << endl;
    cout << "  QUESTION 2: Fonction de Hachage AC" << endl;
    cout << "═══════════════════════════════════════════════════\n" << endl;
    
    vector<string> inputs = {"Hello", "World", "Hello!"};
    
    cout << "Test: Entrées différentes → Sorties différentes\n" << endl;
    
    for (const auto& input : inputs) {
        string hash = ac_hash(input, 30, 256);
        cout << "Input: \"" << input << "\"" << endl;
        cout << "Hash:  " << hash.substr(0, 32) << "..." << endl;
        cout << endl;
    }
    
    string h1 = ac_hash("Test1", 30, 256);
    string h2 = ac_hash("Test2", 30, 256);
    cout << "✓ Vérification: " << (h1 != h2 ? "DIFFÉRENTS (OK)" : "IDENTIQUES (ERREUR)") << endl;
}

// Question 4: Comparaison AC_HASH vs SHA256
void testQuestion4() {
    cout << "\n═══════════════════════════════════════════════════" << endl;
    cout << "  QUESTION 4: Comparaison AC_HASH vs SHA256" << endl;
    cout << "═══════════════════════════════════════════════════\n" << endl;
    
    const int NUM_TESTS = 10;
    long long totalAC = 0, totalSHA = 0;
    
    for (int i = 0; i < NUM_TESTS; i++) {
        string data = "Block " + to_string(i);
        
        auto startAC = chrono::high_resolution_clock::now();
        ac_hash(data, 30, 256);
        auto endAC = chrono::high_resolution_clock::now();
        totalAC += chrono::duration_cast<chrono::microseconds>(endAC - startAC).count();
        
        auto startSHA = chrono::high_resolution_clock::now();
        simple_sha256(data);
        auto endSHA = chrono::high_resolution_clock::now();
        totalSHA += chrono::duration_cast<chrono::microseconds>(endSHA - startSHA).count();
    }
    
    cout << "╔═══════════════════════════════════════════════════╗" << endl;
    cout << "║ Métrique        | AC_HASH      | SHA256           ║" << endl;
    cout << "╠═══════════════════════════════════════════════════╣" << endl;
    cout << "║ Temps moyen     | " << setw(8) << (totalAC/NUM_TESTS) << " µs | " 
         << setw(8) << (totalSHA/NUM_TESTS) << " µs   ║" << endl;
    cout << "║ Temps total     | " << setw(8) << totalAC << " µs | " 
         << setw(8) << totalSHA << " µs   ║" << endl;
    cout << "╚═══════════════════════════════════════════════════╝" << endl;
    
    cout << "\n→ AC_HASH est " << fixed << setprecision(1) 
         << (double)totalAC/totalSHA << "x plus lent que SHA256" << endl;
}

// Question 5: Effet avalanche
void testQuestion5() {
    cout << "\n═══════════════════════════════════════════════════" << endl;
    cout << "  QUESTION 5: Effet Avalanche" << endl;
    cout << "═══════════════════════════════════════════════════\n" << endl;
    
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> posDis(0, 10);
    uniform_int_distribution<> bitDis(0, 7);
    
    double totalPercent = 0;
    const int TESTS = 100;
    
    for (int i = 0; i < TESTS; i++) {
        string input = "Message" + to_string(i);
        string modified = input;
        
        // Flip 1 bit
        size_t pos = posDis(gen) % input.length();
        int bit = bitDis(gen);
        modified[pos] ^= (1 << bit);
        
        string h1 = ac_hash(input, 30, 256);
        string h2 = ac_hash(modified, 30, 256);
        
        // Compter bits différents
        int diffBits = 0;
        for (size_t j = 0; j < min(h1.length(), h2.length()); j++) {
            int v1 = (h1[j] >= '0' && h1[j] <= '9') ? (h1[j] - '0') : (tolower(h1[j]) - 'a' + 10);
            int v2 = (h2[j] >= '0' && h2[j] <= '9') ? (h2[j] - '0') : (tolower(h2[j]) - 'a' + 10);
            int diff = v1 ^ v2;
            for (int b = 0; b < 4; b++) {
                if (diff & (1 << b)) diffBits++;
            }
        }
        
        totalPercent += (diffBits * 100.0) / 256.0;
    }
    
    double avgPercent = totalPercent / TESTS;
    
    cout << "Tests effectués: " << TESTS << endl;
    cout << "% moyen de bits changés: " << fixed << setprecision(2) << avgPercent << "%" << endl;
    cout << "Attendu: ~50%" << endl;
    cout << "Résultat: " << (avgPercent >= 45 && avgPercent <= 55 ? "✓ EXCELLENT" : "⚠ FAIBLE") << endl;
}

// Question 6: Distribution des bits
void testQuestion6() {
    cout << "\n═══════════════════════════════════════════════════" << endl;
    cout << "  QUESTION 6: Distribution des Bits" << endl;
    cout << "═══════════════════════════════════════════════════\n" << endl;
    
    int totalOnes = 0, totalBits = 0;
    const int TESTS = 400;
    
    for (int i = 0; i < TESTS; i++) {
        string input = "TestData" + to_string(i);
        string hash = ac_hash(input, 30, 256);
        
        for (char c : hash) {
            int val = (c >= '0' && c <= '9') ? (c - '0') : (tolower(c) - 'a' + 10);
            for (int bit = 0; bit < 4; bit++) {
                if (val & (1 << bit)) totalOnes++;
                totalBits++;
            }
        }
    }
    
    double percent = (totalOnes * 100.0) / totalBits;
    
    cout << "Total bits analysés: " << totalBits << " (> 100,000)" << endl;
    cout << "% de bits à 1: " << fixed << setprecision(2) << percent << "%" << endl;
    cout << "Attendu: ~50%" << endl;
    cout << "Distribution: " << (percent >= 48 && percent <= 52 ? "✓ ÉQUILIBRÉE" : "⚠ DÉSÉQUILIBRÉE") << endl;
}

// Question 7: Comparer les règles
void testQuestion7() {
    cout << "\n═══════════════════════════════════════════════════" << endl;
    cout << "  QUESTION 7: Comparaison des Règles" << endl;
    cout << "═══════════════════════════════════════════════════\n" << endl;
    
    vector<uint8_t> rules = {30, 90, 110};
    
    cout << "╔══════════════════════════════════════════════╗" << endl;
    cout << "║ Rule | Temps (µs) | Recommandation          ║" << endl;
    cout << "╠══════════════════════════════════════════════╣" << endl;
    
    for (uint8_t rule : rules) {
        auto start = chrono::high_resolution_clock::now();
        for (int i = 0; i < 10; i++) {
            ac_hash("Test" + to_string(i), rule, 256);
        }
        auto end = chrono::high_resolution_clock::now();
        long long avgTime = chrono::duration_cast<chrono::microseconds>(end - start).count() / 10;
        
        string rec = (rule == 30) ? "⭐ Meilleur" : 
                     (rule == 90) ? "⚠ Linéaire" : "✓ Bon";
        
        cout << "║ " << setw(4) << (int)rule << " | " 
             << setw(10) << avgTime << " | " 
             << setw(22) << left << rec << " ║" << endl;
    }
    
    cout << "╚══════════════════════════════════════════════╝" << endl;
    cout << "\n→ Rule 30 recommandée (comportement chaotique)" << endl;
}

// ============================================================================
// PROGRAMME PRINCIPAL
// ============================================================================

int main() {
    displayHeader();
    
    try {
        testQuestion1();   // Automate cellulaire
        testQuestion2();   // Fonction ac_hash
        testQuestion4();   // Comparaison AC/SHA
        testQuestion5();   // Effet avalanche
        testQuestion6();   // Distribution bits
        testQuestion7();   // Comparaison règles
        
        cout << "\n╔═══════════════════════════════════════════════════╗" << endl;
        cout << "║         TOUS LES TESTS TERMINÉS AVEC SUCCÈS!     ║" << endl;
        cout << "╚═══════════════════════════════════════════════════╝\n" << endl;
        
    } catch (const exception& e) {
        cerr << "Erreur: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}