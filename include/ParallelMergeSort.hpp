#ifndef PARALLEL_MERGE_SORT_HPP
#define PARALLEL_MERGE_SORT_HPP

#include "DynamicArray.hpp"
#include "MergeSort.hpp"
#include <thread>

namespace alg {

template <typename T, typename Cmp>
void mergeSortParalelRekursif(DynamicArray<T>& arr, int kiri, int kanan,
                              Cmp cmp, int kedalaman) {
    if (kiri >= kanan) return;

    int tengah = kiri + (kanan - kiri) / 2;

    if (kedalaman > 0 && (kanan - kiri) > 1024) {
        std::thread tKiri([&] {
            mergeSortParalelRekursif(arr, kiri, tengah, cmp, kedalaman - 1);
        });
        mergeSortParalelRekursif(arr, tengah + 1, kanan, cmp, kedalaman - 1);
        tKiri.join();
    } else {
        mergeSortRekursif(arr, kiri, tengah, cmp);
        mergeSortRekursif(arr, tengah + 1, kanan, cmp);
    }

    merge(arr, kiri, tengah, kanan, cmp);
}

template <typename T, typename Cmp>
void mergeSortParalel(DynamicArray<T>& arr, Cmp cmp) {
    if (arr.size() <= 1) return;
    unsigned int hw = std::thread::hardware_concurrency();
    if (hw == 0) hw = 2;
    int kedalaman = 0;
    unsigned int n = hw;
    while (n > 1) { kedalaman++; n >>= 1; }
    mergeSortParalelRekursif(arr, 0, arr.size() - 1, cmp, kedalaman);
}

}

#endif
