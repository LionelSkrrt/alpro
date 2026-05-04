# Simulator Pelabuhan Kontainer Cerdas

Project tugas Algoritma & Pemrograman: implementasi konsep **STACK** dan
**QUEUE** untuk kasus dunia nyata, ditambah pembahasan algoritma
**Divide & Conquer (D&C)** dan **algoritma paralel**.

> Bahasa: C++17. Tanpa fungsi instan: **tidak** menggunakan `std::stack`,
> `std::queue`, `std::vector`, `std::sort`, dsb. Semua struktur data dan
> algoritma utama ditulis dari nol.

---

## 1. Studi Kasus Dunia Nyata

Pelabuhan kontainer (mis. Tanjung Priok / Tanjung Perak) sehari-hari
melibatkan empat aktivitas yang persis cocok dengan konsep mata kuliah:

| Konsep              | Wujud nyata di pelabuhan                                          |
|---------------------|-------------------------------------------------------------------|
| **Queue (FIFO)**    | Truk antri di gerbang masuk; yang datang duluan dilayani duluan.  |
| **Stack (LIFO)**    | Kontainer ditumpuk di yard; kontainer paling atas yang diambil.   |
| **Divide & Conquer**| Sebelum dimuat ke kapal, kontainer disortir prioritas (Merge Sort).|
| **Paralel**         | Beberapa derek memuat kontainer ke kapal secara bersamaan.        |

---

## 2. Struktur Project

```
alpro/
├── include/
│   ├── Stack.hpp              # Stack generik (linked list, dari nol)
│   ├── Queue.hpp              # Queue generik (linked list, dari nol)
│   ├── Container.hpp          # Struct Container & Truk
│   ├── DynamicArray.hpp       # Dynamic array generik (pengganti vector)
│   ├── MergeSort.hpp          # Merge Sort (Divide & Conquer)
│   └── ParallelMergeSort.hpp  # Merge Sort paralel (multi-thread)
├── src/
│   └── main.cpp               # Simulator interaktif
├── docs/
│   └── PEMBAHASAN.md          # Pembahasan D&C & paralel + analisis kasus
├── Makefile
└── README.md
```

---

## 3. Cara Menjalankan

```bash
make            # build
./pelabuhan     # jalankan
make run        # build + run
make clean      # bersihkan binary
```

Membutuhkan compiler C++17 dan `pthread` (g++ atau clang++ di Linux/Mac).

---

## 4. Menu Simulator

```
1. Truk masuk antrian gerbang        (ENQUEUE)
2. Layani truk -> tumpuk kontainer   (DEQUEUE + PUSH)
3. Bongkar kontainer atas ke kapal   (POP)
4. Tampilkan status pelabuhan
5. Sortir kontainer kapal (D&C Merge Sort)
6. Loading paralel ke kapal (Multi-thread)
7. Benchmark sortir: serial vs paralel
8. Demo otomatis (isi cepat)
0. Keluar
```

Skenario tipikal demo presentasi:

1. Pilih `8` -> demo otomatis (mengisi truk + kontainer dengan cepat).
2. Pilih `4` -> tampilkan status (lihat antrian truk dan tumpukan kontainer).
3. Pilih `1`–`3` -> demonstrasikan ENQUEUE, DEQUEUE, PUSH, POP satu-per-satu.
4. Pilih `5` -> jalankan Merge Sort (D&C) untuk mengurutkan kontainer kapal.
5. Pilih `6` -> jalankan loading multi-derek (paralel).
6. Pilih `7` -> benchmark serial vs paralel untuk N besar (mis. 200000).

---

## 5. Implementasi Tanpa Fungsi Instan

- `Stack<T>` dan `Queue<T>` ditulis sebagai **singly linked list**
  bertemplate, mendukung `push`/`pop`/`top` dan `enqueue`/`dequeue`/`front`
  dengan kompleksitas `O(1)` per operasi.
- `DynamicArray<T>` mengganti `std::vector` (tumbuh dengan strategi *doubling*).
- `mergeSort` ditulis manual: bagi tengah, rekursi, gabung -> O(n log n).
- `mergeSortParalel` membagi sub-masalah menjadi thread terpisah hingga
  kedalaman log2(jumlah core), lalu menggabung secara serial.
- Loading paralel memakai `std::thread`, `std::mutex` (untuk log)
  dan `std::atomic<int>` (untuk pembagian pekerjaan tanpa kunci).

---

## 6. Pembahasan Algoritma

Penjelasan lengkap tentang algoritma D&C, algoritma paralel, analisis
kompleksitas, dan kaitannya dengan kasus pelabuhan ada di
[`docs/PEMBAHASAN.md`](docs/PEMBAHASAN.md).
