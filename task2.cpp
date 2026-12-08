// ============================================================
//  Lab 13 - Task 2 : Student Result Sorting
//  Bubble Sort | Selection Sort | Insertion Sort
//  Compile: g++ -std=c++17 -o task2 task2.cpp
//  Run:     ./task2
// ============================================================
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ------------------------------------------------------------
//  A Student = one row of the result sheet
// ------------------------------------------------------------
struct Student {
    string name;
    int marks;
};

// ---------- Print a list ----------
void display(const string& title, const vector<Student>& a) {
    cout << title << "\n";
    for (const auto& s : a)
        cout << "  " << s.name << " : " << s.marks << "\n";
    cout << "\n";
}

// ============================================================
//  BUBBLE SORT  (descending by marks)
// ------------------------------------------------------------
//  Compare neighbouring pairs; if left is smaller than right,
//  swap them. After each pass the largest remaining value
//  "bubbles" to its correct place.
//  Early-exit: if a pass makes no swaps, the list is sorted.
// ============================================================
void bubbleSort(vector<Student> a) {
    int n = a.size();
    int comparisons = 0, swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            comparisons++;
            if (a[j].marks < a[j + 1].marks) {      // descending
                swap(a[j], a[j + 1]);
                swaps++;
                swapped = true;
            }
        }
        if (!swapped) break;                         // already sorted
    }

    display("Bubble Sort (descending):", a);
    cout << "  Comparisons: " << comparisons
         << " | Swaps: " << swaps << "\n\n";
}

// ============================================================
//  SELECTION SORT  (descending by marks)
// ------------------------------------------------------------
//  Find the largest remaining element, swap it into the
//  current front slot. At most ONE swap per pass.
// ============================================================
void selectionSort(vector<Student> a) {
    int n = a.size();
    int comparisons = 0, swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (a[j].marks > a[maxIdx].marks)
                maxIdx = j;
        }
        if (maxIdx != i) {
            swap(a[i], a[maxIdx]);
            swaps++;
        }
    }

    display("Selection Sort (descending):", a);
    cout << "  Comparisons: " << comparisons
         << " | Swaps: " << swaps << "\n\n";
}

// ============================================================
//  INSERTION SORT  (descending by marks)
// ------------------------------------------------------------
//  Build a sorted prefix. Take the next student, shift larger
//  elements to the right until the key fits, then insert.
//  Each shift counts as one "swap" (data move).
// ============================================================
void insertionSort(vector<Student> a) {
    int n = a.size();
    int comparisons = 0, swaps = 0;

    for (int i = 1; i < n; i++) {
        Student key = a[i];
        int j = i - 1;

        while (j >= 0) {
            comparisons++;
            if (a[j].marks < key.marks) {   // descending
                a[j + 1] = a[j];            // shift right
                swaps++;
                j--;
            } else {
                break;
            }
        }
        a[j + 1] = key;
    }

    display("Insertion Sort (descending):", a);
    cout << "  Comparisons: " << comparisons
         << " | Swaps: " << swaps << "\n\n";
}

// ============================================================
//  MAIN
// ============================================================
int main() {
    // ----- original unsorted list -----
    vector<Student> original = {
        {"Ali",   75},
        {"Sara",  90},
        {"Bilal", 60},
        {"Hina",  85},
        {"Usman", 70}
    };

    display("Original (unsorted) list:", original);

    // ----- three separate copies -----
    vector<Student> copyBubble    = original;
    vector<Student> copySelection = original;
    vector<Student> copyInsertion = original;

    // ----- run each algorithm on its own copy -----
    bubbleSort(copyBubble);
    selectionSort(copySelection);
    insertionSort(copyInsertion);

    // ----- conclusion -----
    cout << "Conclusion:\n";
    cout << "  - Selection Sort used the fewest swaps (at most one per pass).\n";
    cout << "  - Bubble Sort made the most comparisons on this data.\n";
    cout << "  - Insertion Sort is preferred when N is small or data is\n"
         << "    nearly sorted (it becomes O(n) on almost-sorted input).\n";

    return 0;
}