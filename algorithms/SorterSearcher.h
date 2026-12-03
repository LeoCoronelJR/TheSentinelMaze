#ifndef SORTER_SEARCHER_H
#define SORTER_SEARCHER_H

#include "../structures/DynamicArray.h"
#include "../structures/List.h"

class SorterSearcher {
private:
    // Encuentra el nodo central en el rango [start, end) usando doble puntero (slow/fast)
    template <typename T>
    static Node<T>* getMiddle(Node<T>* start, Node<T>* end) {
        if (start == end) {
            return nullptr;
        }
        Node<T>* slow = start;
        Node<T>* fast = start->next;

        while (fast != end) {
            fast = fast->next;
            if (fast != end) {
                slow = slow->next;
                fast = fast->next;
            }
        }
        return slow;
    }

public:
    // 1. Bubble Sort Secuencial sobre DynamicArray<T>: O(n^2) peor caso, O(n) ya ordenado
    template <typename T>
    static void bubbleSortSequential(DynamicArray<T>& arr) {
        int n = arr.size();
        for (int i = 0; i < n - 1; ++i) {
            bool swapped = false;
            for (int j = 0; j < n - 1 - i; ++j) {
                if (arr[j + 1] < arr[j]) {
                    T temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                    swapped = true;
                }
            }
            if (!swapped) {
                break; // Optimización: ya está ordenado
            }
        }
    }

    // 2. Bubble Sort Enlazado sobre List<T> (con centinela nil): O(n^2)
    template <typename T>
    static void bubbleSortLinked(List<T>& list) {
        if (list.size() <= 1) {
            return;
        }
        bool swapped = true;
        Node<T>* lastSorted = list.nil;

        while (swapped) {
            swapped = false;
            Node<T>* curr = list.nil->next;

            while (curr->next != lastSorted) {
                if (curr->next->data < curr->data) {
                    T temp = curr->data;
                    curr->data = curr->next->data;
                    curr->next->data = temp;
                    swapped = true;
                }
                curr = curr->next;
            }
            lastSorted = curr;
        }
    }

    // 3. Binary Search Secuencial sobre DynamicArray<T> ordenado: O(log n)
    // Retorna el indice encontrado o -1 si no existe (usa solo < para compatibilidad con Item)
    template <typename T>
    static int binarySearchSequential(const DynamicArray<T>& arr, const T& target) {
        int low = 0;
        int high = arr.size() - 1;

        while (low <= high) {
            int mid = low + (high - low) / 2;

            if (arr[mid] < target) {
                low = mid + 1;
            } else if (target < arr[mid]) {
                high = mid - 1;
            } else {
                return mid; // Encontrado
            }
        }
        return -1;
    }

    // 4. Binary Search Enlazado sobre List<T> ordenada (con centinela nil)
    // Retorna puntero al Node<T> encontrado o nullptr si no existe
    template <typename T>
    static Node<T>* binarySearchLinked(const List<T>& list, const T& target) {
        Node<T>* start = list.nil->next;
        Node<T>* end = list.nil;

        while (start != end) {
            Node<T>* mid = getMiddle(start, end);
            if (mid == nullptr) {
                return nullptr;
            }

            if (mid->data < target) {
                start = mid->next;
            } else if (target < mid->data) {
                end = mid;
            } else {
                return mid; // Encontrado
            }
        }
        return nullptr;
    }
};

#endif // SORTER_SEARCHER_H