#pragma once //zapobiega wielokrotnemu dołączaniu tego samego pliku nagłówkowego
#include <string>
#include <random>
#include <fstream>
#include <iostream>
#include <chrono>

// Generuje plik z 'n' losowymi liczbami całkowitymi z przedziału [min, max], po jednej w linii.
// Używa mt19937 z nowym ziarnem przy każdym wywołaniu
template <typename T>
void generate_random(const std::string& path, T min, T max, int n) {
    std::mt19937 gen(std::random_device{}()); 
    std::uniform_int_distribution<T> dist(min, max);
    std::ofstream file(path);
    for (int i = 0; i < n; i++) file << dist(gen) << "\n";
}

// Mierzy czas (w nanosekundach) pojedynczego wywołania metody: obiekt->metoda(argumenty...)
template <typename Obj, typename Method, typename... Args> // parametr pack dla dowolnej liczby argumentów
unsigned long long measure_time(Obj* obj, Method met, Args... args) { // args... to przekazywane argumenty
    auto t0 = std::chrono::steady_clock::now();
    (obj->*met)(args...); // wywołanie metody na obiekcie z podanymi argumentami
    auto t1 = std::chrono::steady_clock::now(); 
    return std::chrono::duration_cast<std::chrono::nanoseconds>(t1-t0).count();
}