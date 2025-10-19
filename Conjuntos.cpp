#include <iostream>
#include <set>
#include <string>

template<typename Element>
class Conjunto {
private:
    std::set<Element> elementos;

public:
    bool add(const Element& e) {
        auto res = elementos.insert(e);
        return res.second;
    }

    void clear() {
        elementos.clear();
    }

    bool contains(const Element& e) const {
        return elementos.find(e) != elementos.end();
    }

    bool isEmpty() const {
        return elementos.empty();
    }

    bool remove(const Element& e) {
        return elementos.erase(e) > 0;
    }

    int size() const {
        return static_cast<int>(elementos.size());
    }

    void imprimir() const {
        std::cout << "{ ";
        for (const auto& x : elementos) std::cout << x << " ";
        std::cout << "}";
    }
};

int main() {
    std::cout << "--- DEMONSTRACAO DO TAD CONJUNTO ---\n";

    Conjunto<int> A;

    std::cout << "Estado inicial do conjunto A: ";
    A.imprimir();
    std::cout << "\n";
    std::cout << "isEmpty() -> " << (A.isEmpty() ? "true" : "false") << "\n";
    std::cout << "size() -> " << A.size() << "\n\n";

    std::cout << "add(10) -> " << (A.add(10) ? "true" : "false") << "\n";
    std::cout << "add(20) -> " << (A.add(20) ? "true" : "false") << "\n";
    std::cout << "add(30) -> " << (A.add(30) ? "true" : "false") << "\n";
    std::cout << "add(20) -> " << (A.add(20) ? "true" : "false") << "\n\n";

    std::cout << "Conjunto A apos adds: ";
    A.imprimir();
    std::cout << "\n";
    std::cout << "size() -> " << A.size() << "\n";
    std::cout << "isEmpty() -> " << (A.isEmpty() ? "true" : "false") << "\n\n";

    std::cout << "contains(20) -> " << (A.contains(20) ? "true" : "false") << "\n";
    std::cout << "contains(50) -> " << (A.contains(50) ? "true" : "false") << "\n\n";

    std::cout << "remove(10) -> " << (A.remove(10) ? "true" : "false") << "\n";
    std::cout << "Conjunto A apos remove(10): ";
    A.imprimir();
    std::cout << "\n";
    std::cout << "size() -> " << A.size() << "\n\n";

    std::cout << "clear()\n";
    A.clear();
    std::cout << "Estado apos clear: ";
    A.imprimir();
    std::cout << "\n";
    std::cout << "isEmpty() apos clear() -> " << (A.isEmpty() ? "true" : "false") << "\n";
    std::cout << "size() apos clear() -> " << A.size() << "\n";

    return 0;
}
