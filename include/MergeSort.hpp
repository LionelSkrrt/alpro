#ifndef MERGE_SORT_HPP
#define MERGE_SORT_HPP

#include "DynamicArray.hpp"

namespace alg {

template <typename T, typename Cmp>
void merge(DynamicArray<T>& arr, int kiri, int tengah, int kanan, Cmp cmp) {
    int n1 = tengah - kiri + 1;
    int n2 = kanan - tengah;

    T* L = new T[n1];
    T* R = new T[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[kiri + i];
    for (int j = 0; j < n2; j++) R[j] = arr[tengah + 1 + j];

    int i = 0, j = 0, k = kiri;
    while (i < n1 && j < n2) {
        if (cmp(L[i], R[j])) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

template <typename T, typename Cmp>
void mergeSortRekursif(DynamicArray<T>& arr, int kiri, int kanan, Cmp cmp) {
    if (kiri < kanan) {
        int tengah = kiri + (kanan - kiri) / 2;
        mergeSortRekursif(arr, kiri, tengah, cmp);
        mergeSortRekursif(arr, tengah + 1, kanan, cmp);
        merge(arr, kiri, tengah, kanan, cmp);
    }
}

template <typename T, typename Cmp>
void mergeSort(DynamicArray<T>& arr, Cmp cmp) {
    if (arr.size() > 1) {
        mergeSortRekursif(arr, 0, arr.size() - 1, cmp);
    }
}

}

#endif
