#include "BinaryHeap.h"
#include "SortedList.h"
#include "utility.h"
#include <iostream>
#include <fstream>
#include <string>
#include <random>
#include <cstdio>
#include <iomanip>

// Wczytuje pary "element priorytet" z pliku tekstowego do kolejki
void load_from_file(const std::string& path, PriorityQueue& q) { //zarówno BinaryHeap, jak i SortedList dziedziczą po PriorityQueue, więc można użyć tej samej funkcji
    std::ifstream file(path);
    if (!file.is_open()) { std::cout << "  Error: cannot open file\n"; return; }
    int e; unsigned int p;
    int count = 0;
    while (file >> e >> p) { q.insert(e, p); count++; }
    std::cout << "  Loaded " << count << " elements.\n";
} // zlonosc O(n)

// Menu drugiego poziomu - operacje na wybranej strukturze
template <typename Queue>
void structure_menu(Queue& q, const std::string& name) {
    std::mt19937 gen(std::random_device{}());  //mt19937 z nowym ziarnem dla losowych danych generowanych w menu (nie wpływa na pomiary, które mają własne ziarno)
    int choice;
    do {
        std::cout << "\n--- " << name << " ---\n"
                  << "  1.Load from file  2.Insert  3.Extract max  4.Find max\n"
                  << "  5.Modify key  6.Size  7.Display  8.Generate random  0.Back\n"
                  << "Choice: ";
        std::cin >> choice;
        try {
            if (choice == 1) {
                std::string path; std::cout << "Path: "; std::cin >> path;
                while (q.return_size() > 0) q.extract_max();  // czyszczenie starych danych
                load_from_file(path, q);
            } else if (choice == 2) {
                int e; unsigned int p;
                std::cout << "Element: "; std::cin >> e;
                std::cout << "Priority: "; std::cin >> p;
                q.insert(e, p); std::cout << "  Inserted.\n";
            } else if (choice == 3) { std::cout << "  Removed: " << q.extract_max() << "\n";
            } else if (choice == 4) { std::cout << "  Maximum: " << q.find_max() << "\n";
            } else if (choice == 5) {
                int e; unsigned int p;
                std::cout << "Element: "; std::cin >> e;
                std::cout << "New priority: "; std::cin >> p;
                q.modify_key(e, p); std::cout << "  Updated.\n";
            } else if (choice == 6) { std::cout << "  Size: " << q.return_size() << "\n";
            } else if (choice == 7) { q.display();
            } else if (choice == 8) {
                int n; std::cout << "Count: "; std::cin >> n;
                std::uniform_int_distribution<int> de(-100000, 100000);
                std::uniform_int_distribution<unsigned int> dp(0u, (unsigned int)(n * 10));
                for (int i = 0; i < n; i++) q.insert(de(gen), dp(gen));
                std::cout << "  Generated " << n << " elements.\n";
            }
        } catch (const std::exception& ex) { std::cout << "  Error: " << ex.what() << "\n"; }
    } while (choice != 0);
}

// Mierzy wszystkie 7 operacji dla jednej kolejki, dodaje czasy do tablicy sum[7]
// Dla operacji O(1) (find_max, return_size) powtarzamy pętlę 1000x, aby uniknąć sztucznych zer
void measure_queue(PriorityQueue& original, int size, unsigned long long sum[7]) {
    const int REPS_O1 = 1000;
    PriorityQueue* t;

    // insert: najwyższy priorytet - O(log n), element wędruje na samą górę
    t = original.clone(); // klonujemy oryginalną kolejkę, aby nie niszczyć danych do kolejnych pomiarów (zgodnie z wymaganiem)
    sum[0] += measure_time(t, &PriorityQueue::insert, 100002, (unsigned int)(size*10+2));
    delete t;

    // insert: najniższy priorytet - O(log n), element zostaje na dole
    t = original.clone();
    sum[1] += measure_time(t, &PriorityQueue::insert, -100002, 0u);
    delete t;

    // extract_max - O(log n)
    t = original.clone();
    sum[2] += measure_time(t, &PriorityQueue::extract_max);
    delete t;

    // find_max - O(1), powtarzane 1000x w celu uniknięcia pomiaru 0 ns
    t = original.clone();
    { auto t0 = std::chrono::steady_clock::now();
      for (int k = 0; k < REPS_O1; k++) t->find_max();
      auto t1 = std::chrono::steady_clock::now();
      sum[3] += std::chrono::duration_cast<std::chrono::nanoseconds>(t1-t0).count() / REPS_O1; }
    delete t;

    // increase_key: element z najniższym priorytetem otrzymuje najwyższy
    t = original.clone();
    sum[4] += measure_time(t, &PriorityQueue::modify_key, -100001, (unsigned int)(size*10+2));
    delete t;

    // decrease_key: element z najwyższym priorytetem otrzymuje najniższy
    t = original.clone();
    sum[5] += measure_time(t, &PriorityQueue::modify_key, 999999, 0u);
    delete t;

    // return_size - O(1), powtarzane 1000x w celu uniknięcia pomiaru 0 ns
    t = original.clone();
    { auto t0 = std::chrono::steady_clock::now();
      for (int k = 0; k < REPS_O1; k++) t->return_size();
      auto t1 = std::chrono::steady_clock::now();
      sum[6] += std::chrono::duration_cast<std::chrono::nanoseconds>(t1-t0).count() / REPS_O1; }
    delete t;
}

// Pomiary czasu dla obu struktur, wyniki zapisywane do 7 plików CSV
void run_measurements() {
    const int SIZES[] = {5000,10000,15000,20000,25000,30000,35000,
                         40000,50000,60000,70000,80000,90000,100000};
    const int N = 14;  // liczba punktów pomiarowych (wymagane min. 8)
    const int REP = 10;  // powtórzenia dla każdego rozmiaru (wiarygodna średnia dzięki nowemu ziarnu)

    // Automatyczne tworzenie folderu results/ (jeśli nie istnieje)
    system("mkdir -p results"); 

    // Jeden plik CSV na każdą operację
    const std::string names[] = {"results/insert_max.csv","results/insert_min.csv",
        "results/extract_max.csv","results/find_max.csv",
        "results/increase_key.csv","results/decrease_key.csv","results/return_size.csv"}; // nazwy plików wynikowych
    const std::string op_labels[] = {"insert(max p)","insert(min p)","extract_max",
        "find_max","increase_key","decrease_key","return_size"}; // etykiety operacji do wyświetlenia w terminalu
    std::ofstream files[7];
    for (int i = 0; i < 7; i++) {
        files[i].open(names[i]);
        files[i] << "Size;BinaryHeap[ns];SortedList[ns]\n";
    }

    // Nagłówek tabeli wyników w terminalu
    std::cout << "\n" << std::string(72, '-') << "\n";
    std::cout << std::left  << std::setw(16) << "Operation"
              << std::right << std::setw(12) << "Size"
              << std::setw(18) << "BinaryHeap[ns]"
              << std::setw(18) << "SortedList[ns]" << "\n";
    std::cout << std::string(72, '-') << "\n";

    const std::string fe = "temp_elem.txt", fp = "temp_prior.txt";
    std::cout << "\nRunning measurements... (this may take a while)\n";

    for (int ri = 0; ri < N; ri++) {
        int SIZE = SIZES[ri];
        std::cout << "  SIZE=" << SIZE << "  ";
        unsigned long long sum[2][7] = {}; // sum[0] dla BinaryHeap, sum[1] dla SortedList; każda z 7 operacji ma osobny slot

        for (int rep = 0; rep < REP; rep++) {
            // generate_random() używa nowego ziarna przy każdym wywołaniu = inne dane w każdym powtórzeniu
            generate_random(fp, 0u, (unsigned int)(SIZE*10), SIZE-2);
            generate_random(fe, -100000, 100000, SIZE-2);

            // Dwa znane elementy dopisywane na koniec:
            //   element=-100001, priority=0         <- gwarantowany najniższy priorytet
            //   element= 100001, priority=SIZE*10+1 <- gwarantowany najwyższy priorytet
            // Zapewnia to, że modify_key zawsze znajdzie element do modyfikacji
            { std::ofstream ofp(fp,std::ios::app), ofe(fe,std::ios::app);
              ofp << 0 << "\n" << SIZE*10+1 << "\n" << 1 << "\n";
              ofe << -100001 << "\n" << 100001 << "\n" << 999999 << "\n"; }

            // Obie struktury otrzymują dokładnie te same dane (zgodnie z wymaganiem)
            BinaryHeap heap; SortedList list;
            { std::ifstream ife(fe), ifp(fp); int e; unsigned int p;
              while (ife>>e && ifp>>p) { heap.insert(e,p); list.insert(e,p); } }

            measure_queue(heap, SIZE, sum[0]);
            measure_queue(list, SIZE, sum[1]);
            std::cout << "."; std::cout.flush();
        }
        std::cout << "\n";

        for (int op = 0; op < 7; op++) {
            unsigned long long bh = sum[0][op]/REP, sl = sum[1][op]/REP;
            files[op] << SIZE << ";" << bh << ";" << sl << "\n";
            // Wyświetlenie wyników w terminalu
            std::cout << std::left  << std::setw(16) << op_labels[op]
                      << std::right << std::setw(12) << SIZE
                      << std::setw(18) << bh
                      << std::setw(18) << sl << "\n";
        }
        std::cout << std::string(72, '-') << "\n";
    }

    std::remove(fe.c_str()); std::remove(fp.c_str());
    std::cout << "Done. Results saved in results/\n";
}

// Menu pierwszego poziomu
int main() {
    BinaryHeap heap;
    SortedList list;
    int choice;
    do {
        std::cout << "\n===== MAX PRIORITY QUEUE =====\n"
                  << "  1. Binary Heap\n  2. Sorted List\n"
                  << "  3. Run measurements\n  0. Exit\nChoice: ";
        std::cin >> choice;
        if (choice == 1) structure_menu(heap, "Binary Heap");
        else if (choice == 2) structure_menu(list, "Sorted List");
        else if (choice == 3) run_measurements();
    } while (choice != 0);
    return 0;
}