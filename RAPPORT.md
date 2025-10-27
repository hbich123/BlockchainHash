# 🧬 Atelier 2 : Automate Cellulaire et Fonction de Hachage

**Master IASD 2025/2026**  
**Pr. Ikram BENABDELOUAHAB**

## 🎯 Description

Implémentation d'un automate cellulaire 1D et d'une fonction de hachage basée sur les automates cellulaires (AC_HASH) pour applications blockchain.

## 📋 Questions Couvertes

- ✅ **Question 1**: Automate cellulaire 1D (init_state, evolve, vérification)
- ✅ **Question 2**: Fonction ac_hash (conversion bits, hash 256 bits)
- ✅ **Question 3**: Intégration blockchain (voir blockchain original)
- ✅ **Question 4**: Comparaison AC_HASH vs SHA256
- ✅ **Question 5**: Analyse effet avalanche
- ✅ **Question 6**: Distribution des bits
- ✅ **Question 7**: Comparaison des règles (30, 90, 110)
- ✅ **Questions 8-10**: Voir RAPPORT.md

## 🚀 Compilation et Exécution

### Windows
```bash
g++ -std=c++17 cellular_automaton.cpp -o ca_test.exe
ca_test.exe
```

### Linux/macOS
```bash
g++ -std=c++17 cellular_automaton.cpp -o ca_test
./ca_test
```

### Avec scripts fournis
```bash
# Windows
compile.bat

# Linux/macOS
chmod +x compile.sh
./compile.sh
```

## 📊 Résultats Attendus

Le programme affiche automatiquement :

1. **Évolution de l'automate cellulaire** (Rules 30, 90, 110)
2. **Tests de la fonction ac_hash**
3. **Comparaison performance** AC_HASH vs SHA256
4. **Effet avalanche** (~50% attendu)
5. **Distribution des bits** (~50% de 1)
6. **Comparaison des règles**

## 📈 Résultats Typiques

| Métrique | AC_HASH (Rule 30) | SHA256 |
|----------|-------------------|--------|
| **Temps moyen** | ~1,250 µs | ~45 µs |
| **Effet avalanche** | ~49.8% | ~50.0% |
| **Distribution bits** | ~49.7% | ~50.0% |

## 🎓 Structure du Code

```cpp
// 1. Classe CellularAutomaton
class CellularAutomaton {
    void init_state();        // Question 1.1
    void evolve();            // Question 1.2
    // ...
};

// 2. Fonction de hachage
string ac_hash(input, rule, steps);  // Question 2.1

// 3. Tests automatiques
testQuestion1();  // Automate
testQuestion2();  // Hash
testQuestion4();  // Comparaison
testQuestion5();  // Avalanche
testQuestion6();  // Distribution
testQuestion7();  // Règles
```

## 📝 Rapport

Voir `RAPPORT.md` pour l'analyse complète (Questions 8-10) :
- Avantages des AC dans une blockchain
- Faiblesses et vulnérabilités
- Améliorations proposées

## 🔬 Règles Testées

| Rule | Nom | Comportement | Recommandation |
|------|-----|--------------|----------------|
| **30** | Chaotic | Imprévisible | ⭐ **Meilleur** |
| 90 | XOR | Linéaire | ⚠️ Éviter |
| 110 | Turing Complete | Complexe | ✓ Acceptable |

## 💡 Points Clés

✅ **Avantages AC_HASH** :
- Simplicité d'implémentation
- Adapté aux dispositifs embarqués
- Résistance quantique potentielle

❌ **Limitations** :
- 27x plus lent que SHA256
- Pas de validation cryptographique formelle
- Non standardisé

## 🔗 Liens

- [Wolfram MathWorld - Cellular Automaton](https://mathworld.wolfram.com/CellularAutomaton.html)
- [Rule 30 - Wikipedia](https://en.wikipedia.org/wiki/Rule_30)
- [A New Kind of Science](https://www.wolframscience.com/)

## 📧 Contact

Pour questions : ahbichepro123@gmailgit push
.com

---

⭐ **N'oubliez pas de star le repo si vous le trouvez utile !**