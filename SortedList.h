#pragma once //zapobiega wielokrotnemu dołączaniu tego samego pliku nagłówkowego
#include "PriorityQueue.h"

/*
 * Posortowana lista jednokierunkowa (malejąco po priorytecie).
 * Głowa zawsze wskazuje na element o najwyższym priorytecie.
 *
 * insert      - O(n)  - musi znaleźć odpowiednią pozycję
 * extract_max - O(1)  - usunięcie głowy
 * find_max    - O(1)  - podgląd głowy
 * modify_key  - O(n)  - usunięcie + ponowne wstawienie
 * return_size - O(1)
 */
class SortedList : public PriorityQueue {
private:
    struct Node {
        int element;
        unsigned int priority;
        Node* next;
    };

    Node* head;
    int size;

public:
    SortedList(); // konstruktor domyślny
    ~SortedList(); // destruktor

    void insert(int element, unsigned int priority) override;
    int extract_max() override;
    int find_max() const override;
    void modify_key(int element, unsigned int new_p) override;
    int return_size() const override;
    PriorityQueue* clone() const override;
    void display() const;
};