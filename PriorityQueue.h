#pragma once
#include <stdexcept>

// Abstrakcyjna klasa bazowa - kolejka priorytetowa typu MAX.
// Obie implementacje (BinaryHeap i SortedList) dziedziczą po tej klasie.
class PriorityQueue {
public:
    virtual void insert(int element, unsigned int priority) = 0; // dodanie elementu
    virtual int extract_max() = 0; // usunięcie i zwrócenie elementu o największym priorytecie
    virtual int find_max() const = 0; // zwrócenie elementu o największym priorytecie
    virtual void modify_key(int element, unsigned int new_p) = 0; // zmiana priorytetu elementu
    virtual int return_size() const = 0; // zwrócenie rozmiaru
    virtual PriorityQueue* clone() const = 0; // głęboka kopia

    virtual ~PriorityQueue() {} 
};