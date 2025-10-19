#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>


template<typename Element>
class ArraySequence {
private:
    std::vector<Element> data; 
public:
   
    bool add(const Element& e, int position) {
        if (position < 1 || position > static_cast<int>(data.size()) + 1)
            return false; 
        data.insert(data.begin() + (position - 1), e);
        return true;
    }


    void clear() {
        data.clear();
    }


    bool contains(const Element& e) const {
        return std::find(data.begin(), data.end(), e) != data.end();
    }

    
    bool isEmpty() const {
        return data.empty();
    }

    
    bool remove(const Element& e) {
        auto it = std::find(data.begin(), data.end(), e);
        if (it == data.end()) return false;
        data.erase(it);
        return true;
    }

   
    int size() const {
        return static_cast<int>(data.size());
    }

   
    Element get(int i) const {
        if (i < 1 || i > size()) throw std::out_of_range("get: posicao invalida");
        return data[i - 1];
    }

   
    void imprimir() const {
        std::cout << "{ ";
        for (const auto& x : data) std::cout << x << " ";
        std::cout << "}";
    }
};


template<typename Element>
class ListSequence {
private:
    struct Node {
        Element value;
        Node* next;
        Node(const Element& v, Node* n = nullptr) : value(v), next(n) {}
    };

    Node* head = nullptr;
    int count = 0;

public:
    ListSequence() = default;

    ~ListSequence() { clear(); }

    
    bool add(const Element& e, int position) {
        if (position < 1 || position > count + 1) return false;
        if (position == 1) {
            head = new Node(e, head);
        } else {
            Node* prev = head;
            for (int i = 1; i < position - 1; ++i) prev = prev->next;
            prev->next = new Node(e, prev->next);
        }
        ++count;
        return true;
    }

    
    void clear() {
        Node* cur = head;
        while (cur) {
            Node* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
        head = nullptr;
        count = 0;
    }

    
    bool contains(const Element& e) const {
        for (Node* cur = head; cur; cur = cur->next)
            if (cur->value == e) return true;
        return false;
    }

    bool isEmpty() const { return count == 0; }

   
    bool remove(const Element& e) {
        Node* cur = head;
        Node* prev = nullptr;
        while (cur) {
            if (cur->value == e) {
                if (!prev) head = cur->next;
                else prev->next = cur->next;
                delete cur;
                --count;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    int size() const { return count; }

    
    Element get(int i) const {
        if (i < 1 || i > count) throw std::out_of_range("get: posicao invalida");
        Node* cur = head;
        for (int k = 1; k < i; ++k) cur = cur->next;
        return cur->value;
    }

    
    void imprimir() const {
        std::cout << "{ ";
        for (Node* cur = head; cur; cur = cur->next) std::cout << cur->value << " ";
        std::cout << "}";
    }
};


int main() {
    std::cout << "--- DEMONSTRACAO TAD SEQUENCIA (ArraySequence) ---\n";
    ArraySequence<int> aseq;
    std::cout << "add(10,1) -> " << (aseq.add(10,1) ? "true" : "false") << "\n";
    std::cout << "add(20,2) -> " << (aseq.add(20,2) ? "true" : "false") << "\n";
    std::cout << "add(30,2) -> " << (aseq.add(30,2) ? "true" : "false") << " (insere no meio)\n";
    std::cout << "Sequencia A (array): ";
    aseq.imprimir();
    std::cout << "\nsize() -> " << aseq.size() << "\n";
    std::cout << "get(2) -> " << aseq.get(2) << "\n";
    std::cout << "contains(20) -> " << (aseq.contains(20) ? "true" : "false") << "\n";
    std::cout << "remove(20) -> " << (aseq.remove(20) ? "true" : "false") << "\n";
    std::cout << "A apos remove: "; aseq.imprimir(); std::cout << "\n";
    std::cout << "isEmpty() -> " << (aseq.isEmpty() ? "true" : "false") << "\n";
    aseq.clear();
    std::cout << "apos clear() size() -> " << aseq.size() << " isEmpty() -> " << (aseq.isEmpty() ? "true" : "false") << "\n\n";

    std::cout << "--- DEMONSTRACAO TAD SEQUENCIA (ListSequence) ---\n";
    ListSequence<int> lseq;
    std::cout << "add(1,1) -> " << (lseq.add(1,1) ? "true" : "false") << "\n";
    std::cout << "add(2,2) -> " << (lseq.add(2,2) ? "true" : "false") << "\n";
    std::cout << "add(3,3) -> " << (lseq.add(3,3) ? "true" : "false") << "\n";
    std::cout << "add(10,2) -> " << (lseq.add(10,2) ? "true" : "false") << " (insere no meio)\n";
    std::cout << "Sequencia L (lista): ";
    lseq.imprimir();
    std::cout << "\nsize() -> " << lseq.size() << "\n";
    std::cout << "get(2) -> " << lseq.get(2) << "\n";
    std::cout << "contains(99) -> " << (lseq.contains(99) ? "true" : "false") << "\n";
    std::cout << "remove(10) -> " << (lseq.remove(10) ? "true" : "false") << "\n";
    std::cout << "L apos remove: "; lseq.imprimir(); std::cout << "\n";
    std::cout << "isEmpty() -> " << (lseq.isEmpty() ? "true" : "false") << "\n";
    lseq.clear();
    std::cout << "apos clear() size() -> " << lseq.size() << " isEmpty() -> " << (lseq.isEmpty() ? "true" : "false") << "\n";

    return 0;
}
