#include "BinaryHeap.h"
#include <iostream>

BinaryHeap::BinaryHeap() : capacity(16), size(0) {
    array = new Node[capacity];
} // konstruktor domyślny
BinaryHeap::~BinaryHeap() { delete[] array; } // destruktor

// Realokuje tablicę do nowego rozmiaru (używane zarówno do powiększania, jak i pomniejszania)
void BinaryHeap::reallocate(int new_cap) {
    Node* new_arr = new Node[new_cap];
    for (int i = 0; i < size; i++) new_arr[i] = array[i];
    delete[] array;
    array = new_arr; capacity = new_cap;
}

// Zamienia dwa elementy w tablicy
void BinaryHeap::swap(int a, int b) {
    Node tmp = array[a]; array[a] = array[b]; array[b] = tmp;   
}

// Przesuwa element w górę, aż własność kopca zostanie przywrócona (wywoływane po insert)
void BinaryHeap::sift_up(int i) {
    while (i > 0) {
        int parent = (i-1)/2;
        if (array[parent].priority >= array[i].priority) break;
        swap(i, parent); i = parent;    
    }
} // zlonosc O(log n)

// Przesuwa element w dół, aż własność kopca zostanie przywrócona (wywoływane po extract_max)
void BinaryHeap::sift_down(int i) {
    while (true) { 
        int max_idx = i, left = 2*i+1, right = 2*i+2;
        if (left < size && array[left].priority > array[max_idx].priority) max_idx = left; 
        if (right < size && array[right].priority > array[max_idx].priority) max_idx = right;
        if (max_idx == i) break;
        swap(i, max_idx); i = max_idx; // kontynuuj w dół jeśli rodzic był mniejszy od któregoś dziecka
    } 
} // zlonosc O(log n)

// Wstawia element z danym priorytetem - O(log n)
void BinaryHeap::insert(int element, unsigned int priority) {
    if (size == capacity) reallocate(capacity * 2);
    array[size] = {element, priority};
    sift_up(size++);
}

// Usuwa i zwraca element o najwyższym priorytecie - O(log n)
int BinaryHeap::extract_max() {
    if (size == 0) throw std::runtime_error("Heap is empty!");
    int result = array[0].element;
    array[0] = array[--size];
    // zmniejsza tablicę, gdy wypełnienie spada poniżej 25% (min. pojemność = 16)
    if (size < capacity/4 && capacity > 16) reallocate(capacity/2);
    if (size > 0) sift_down(0);
    return result;
}

// Zwraca element o najwyższym priorytecie bez usuwania - O(1)
int BinaryHeap::find_max() const {
    if (size == 0) throw std::runtime_error("Heap is empty!");
    return array[0].element;
}

// Zmienia priorytet elementu - O(n) wyszukiwanie + O(log n) naprawa
void BinaryHeap::modify_key(int element, unsigned int new_p) {
    for (int i = 0; i < size; i++) {
        if (array[i].element == element) {
            unsigned int old_p = array[i].priority;
            array[i].priority = new_p;
            if (new_p > old_p) sift_up(i); // priorytet zwiększony -> przesuń w górę
            else sift_down(i); // priorytet zmniejszony -> przesuń w dół
            return;
        }
    }
    throw std::runtime_error("modify_key: element not found!");
}

// Zwraca liczbę elementów - O(1)
int BinaryHeap::return_size() const { return size; }

// Głęboka kopia kopca
PriorityQueue* BinaryHeap::clone() const {
    BinaryHeap* copy = new BinaryHeap();
    copy->reallocate(capacity);
    copy->size = size;
    for (int i = 0; i < size; i++) copy->array[i] = array[i];
    return copy;
}

// Wyświetla zawartość (maksymalnie 10 elementów)
void BinaryHeap::display() const {
    if (size == 0) { std::cout << "  (empty)\n"; return; }
    std::cout << "  Size: " << size << ", max: element=" << array[0].element
              << " priority=" << array[0].priority << "\n";
    for (int i = 0; i < (size < 10 ? size : 10); i++)
        std::cout << "    [" << i << "] " << array[i].element << " (p=" << array[i].priority << ")\n";
}       