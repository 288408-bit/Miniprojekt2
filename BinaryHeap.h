#pragma once
#include "PriorityQueue.h"

/*
 * Kopiec binarny typu MAX oparty na własnej tablicy dynamicznej.
 * Rodzic węzła i: (i-1)/2, dzieci: 2i+1, 2i+2
 * insert      - O(log n)
 * extract_max - O(log n)
 * find_max    - O(1)
 * modify_key  - O(n) wyszukiwanie + O(log n) naprawa
 * return_size - O(1)
 */
class BinaryHeap : public PriorityQueue {
private:
    struct Node { int element; unsigned int priority; };

    Node* array;
    int capacity;
    int size;

    void reallocate(int new_cap); // zmienia rozmiar tablicy (powiększenie lub pomniejszenie)
    void swap(int a, int b);
    void sift_up(int i);
    void sift_down(int i);

public:
    BinaryHeap(); // konstruktor domyślny
    ~BinaryHeap(); // destruktor

    void insert(int element, unsigned int priority) override;
    int extract_max() override;
    int find_max() const override;
    void modify_key(int element, unsigned int new_p) override;
    int return_size() const override;
    PriorityQueue* clone() const override; // głęboka kopia. mierzenie czasu bez niszczenia oryginalnego zestawu danych badawczych
    void display() const;
};
