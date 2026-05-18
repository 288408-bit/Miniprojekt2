#include "SortedList.h"
#include <iostream>

SortedList::SortedList() : head(nullptr), size(0) {} // konstruktor domyślny

SortedList::~SortedList() {
    while (head) { Node* tmp = head; head = head->next; delete tmp; }
} // destruktor - zwalnia pamięć wszystkich węzłów

// Wstawia element na odpowiednią pozycję (lista pozostaje posortowana malejąco) - O(n)
// Elementy o równym priorytecie zachowują kolejność FIFO (nowy element trafia za istniejące)
void SortedList::insert(int element, unsigned int priority) {
    Node* new_node = new Node{element, priority, nullptr};
    size++;

    // lista jest pusta lub nowy element ma najwyższy priorytet
    if (!head || priority > head->priority) {
        new_node->next = head; head = new_node; return;
    }

    // znajdź pozycję: za ostatnim węzłem z priorytetem >= nowy priorytet
    Node* cur = head;
    while (cur->next && cur->next->priority >= priority) cur = cur->next; //przeskocz węzły o wyższym lub równym priorytecie (FIFO)
    new_node->next = cur->next;
    cur->next = new_node;
}

// Usuwa i zwraca element o najwyższym priorytecie (głowę) - O(1)
int SortedList::extract_max() {
    if (!head) throw std::runtime_error("List is empty!");
    int result = head->element;
    Node* tmp = head; head = head->next;
    delete tmp; size--;
    return result;
}

// Zwraca element o najwyższym priorytecie bez usuwania - O(1)
int SortedList::find_max() const {
    if (!head) throw std::runtime_error("List is empty!");
    return head->element;
}

// Zmienia priorytet elementu: usuwa go i wstawia ponownie z nowym priorytetem - O(n)
void SortedList::modify_key(int element, unsigned int new_p) {
    if (!head) throw std::runtime_error("List is empty!");
    Node* prev = nullptr;
    Node* cur = head;
    while (cur && cur->element != element) { prev = cur; cur = cur->next; }
    if (!cur) throw std::runtime_error("modify_key: element not found!");

    // usuń węzeł z listy
    if (prev) prev->next = cur->next;
    else head = cur->next;
    delete cur; size--;

    insert(element, new_p);  // ponowne wstawienie na odpowiednią pozycję
}

// Zwraca liczbę elementów - O(1)
int SortedList::return_size() const { return size; }

// Głęboka kopia listy
PriorityQueue* SortedList::clone() const {
    SortedList* copy = new SortedList();
    if (!head) return copy; 
    copy->head = new Node{head->element, head->priority, nullptr}; // skopiuj głowę
    Node* src = head->next;
    Node* dst = copy->head;
    while (src) {
        dst->next = new Node{src->element, src->priority, nullptr}; 
        dst = dst->next; src = src->next;
    }
    copy->size = size;
    return copy;
}

// Wyświetla zawartość (maksymalnie 10 elementów)
void SortedList::display() const {
    if (!head) { std::cout << "  (empty)\n"; return; }
    std::cout << "  Size: " << size << ", max: element=" << head->element
              << " priority=" << head->priority << "\n";
    Node* cur = head;
    for (int i = 0; i < 10 && cur; i++, cur = cur->next)
        std::cout << "    [" << i << "] " << cur->element << " (p=" << cur->priority << ")\n";
}