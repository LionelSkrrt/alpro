# Pembahasan: Divide & Conquer dan Algoritma Paralel pada Simulator Pelabuhan

Dokumen ini melengkapi project **Simulator Pelabuhan Kontainer Cerdas**
dengan pembahasan dua topik:

1. Algoritma **Divide & Conquer (D&C)** -> diwujudkan dengan **Merge Sort**
2. **Algoritma paralel** -> diwujudkan dengan **Parallel Merge Sort**
   dan **loading kontainer multi-derek**

Di akhir, ada analisis kompleksitas dan keterkaitan dengan Stack & Queue.

---

## 1. Studi Kasus

Pelabuhan kontainer modern sangat sibuk: ratusan kontainer harus dimuat
ke kapal dengan **prioritas** tertentu (mis. barang ekspor cepat,
barang berbahaya, barang reguler) dalam waktu sangat terbatas.

Ada dua keputusan algoritmik utama:

- **Pengurutan kontainer** sebelum loading (agar kontainer prioritas
  tinggi dimuat duluan, dan dalam prioritas yang sama, kontainer ringan
  dulu di bawah, yang berat di atas - biar tidak menggepok yang ringan).
- **Loading paralel** menggunakan beberapa derek (crane) untuk mempercepat
  proses.

Kedua hal ini tepat menjadi kasus **Divide & Conquer** dan **algoritma
paralel**.

---

## 2. Divide & Conquer: Merge Sort

### 2.1 Prinsip D&C

Divide & Conquer terdiri dari tiga fase:

1. **Divide**  : pecah masalah menjadi sub-masalah yang lebih kecil.
2. **Conquer** : selesaikan tiap sub-masalah secara rekursif.
3. **Combine** : gabungkan hasil sub-masalah menjadi solusi utuh.

### 2.2 Penerapan pada Sortir Kontainer

Pada `include/MergeSort.hpp`:

- **Divide**  : array kontainer dibagi dua di indeks `tengah`.
- **Conquer** : `mergeSortRekursif` memanggil dirinya untuk separuh kiri
  dan separuh kanan.
- **Combine** : fungsi `merge` menggabungkan dua subarray terurut
  menjadi satu array terurut dengan two-pointer.

Komparator yang dipakai pada simulator:

```cpp
auto cmp = [](const Container& a, const Container& b) {
    if (a.prioritas != b.prioritas) return a.prioritas > b.prioritas; // desc
    return a.berat < b.berat;                                          // asc
};
```

Artinya: kontainer dengan **prioritas lebih tinggi dimuat lebih dulu**;
jika prioritasnya sama, **yang lebih ringan didahulukan** (sehingga di
palka kapal kontainer berat ada di atas, kontainer ringan di bawah -
sesuai praktik load planning).

### 2.3 Analisis Kompleksitas

Misal `n` adalah jumlah kontainer.

- Rekurensi: `T(n) = 2 T(n/2) + O(n)` -> **`O(n log n)`** (Master Theorem case 2).
- Memori tambahan: `O(n)` untuk buffer `merge`.
- **Stabil**: kontainer dengan key yang sama menjaga urutan kedatangan
  (ini penting saat prioritas sama agar yang datang duluan dimuat duluan).

Dibandingkan dengan algoritma kuadratik (`Bubble Sort` `O(n^2)`), pada
`n = 200000`:

- `O(n^2)` ~ 4 x 10^10 operasi -> menit-an.
- `O(n log n)` ~ 3.5 x 10^6 operasi -> milidetik.

### 2.4 Mengapa D&C Cocok Di Sini?

- Sub-masalah independen -> mudah dijalankan paralel (bagian 3).
- Stabil -> menjaga FIFO dalam prioritas yang sama (sesuai dengan
  Queue masuk pelabuhan).
- Performa konsisten `O(n log n)` worst case (penting saat ramai).

---

## 3. Algoritma Paralel

### 3.1 Konsep

Algoritma paralel memecah pekerjaan menjadi sub-pekerjaan yang
dikerjakan bersamaan oleh beberapa unit eksekusi (thread / core CPU /
mesin terpisah). Tujuannya: **mengurangi waktu wall-clock** dengan
memanfaatkan beberapa unit eksekusi sekaligus.

Tantangannya:

- **Pembagian beban (load balancing)**: tiap pekerja tidak boleh
  menganggur sementara yang lain kewalahan.
- **Sinkronisasi**: akses ke data bersama harus aman (race condition).
- **Overhead**: pembuatan thread, sinkronisasi, dan komunikasi punya
  biaya. Untuk masalah kecil, paralel justru bisa lebih lambat.

Hukum Amdahl: jika fraksi `p` dari program bisa diparalel dengan `k`
pekerja, speedup maksimum adalah `1 / ((1 - p) + p / k)`. Bagian serial
yang tersisa membatasi kecepatan.

### 3.2 Parallel Merge Sort

Pada `include/ParallelMergeSort.hpp`:

- Pada tiap pemanggilan rekursif, jika sisa **kedalaman** dan ukuran
  sub-array cukup besar (>1024), separuh kiri dijalankan di **thread baru**
  sementara thread saat ini mengerjakan separuh kanan.
- Setelah keduanya selesai (`join`), kedua hasil digabung serial.
- Kedalaman dibatasi `log2(jumlah core)` -> banyaknya thread `~= jumlah
  core`. Ini mencegah "ledakan thread" yang malah memperlambat.

```text
                    sortir paralel (depth 2, 4 core)
                         /                   \
                  thread_A                  thread_B
                    /  \                     /  \
              t_A1  t_A2               t_B1   t_B2  (serial di sini)
```

**Speedup teoritis** dengan `k` core: mendekati `k` pada bagian *divide*,
namun *combine* tetap serial -> mengikuti hukum Amdahl. Pada percobaan
`n = 200000`, speedup tipikal 2-3x untuk 4 core.

### 3.3 Loading Paralel Multi-Derek

Pada `loadingParalel` di `src/main.cpp`:

- Beberapa **derek** (= thread) memuat kontainer dari array `kapal`.
- **Pembagian tugas**: `std::atomic<int> indeks` -> tiap derek mengambil
  indeks berikutnya tanpa kunci (lock-free work stealing sederhana).
- **Sinkronisasi log**: `std::mutex` melindungi `std::cout` agar tidak
  saling menimpa.
- **Tanpa shared mutable state lain**: derek hanya membaca data
  kontainer (read-only), statistik per-derek disimpan di variabel lokal
  lalu digabung di akhir.

Pola ini disebut **dynamic work stealing**: cocok ketika tiap pekerjaan
punya waktu yang **tidak seragam** (kontainer berat butuh waktu lebih
lama). Kalau dibagi statis (`derek-1` dapat indeks 0..n/k-1, dst), bisa
ada derek yang nganggur sambil yang lain masih bekerja.

### 3.4 Race Condition: Mengapa Tidak Terjadi?

- Pembacaan `kontainer[idx]` aman karena setiap derek mengambil `idx`
  yang **unik** (jaminan dari `fetch_add`).
- Tulisan ke `hasil[i]` aman karena tiap derek `i` punya slot sendiri.
- Tulisan ke `std::cout` dilindungi mutex.

---

## 4. Keterkaitan dengan Stack & Queue

| Tahap                       | Struktur data | Operasi          |
|-----------------------------|---------------|------------------|
| Truk antri di gerbang       | Queue         | enqueue/dequeue  |
| Penyimpanan di yard         | Stack         | push/pop         |
| Persiapan loading (sortir)  | DynamicArray  | Merge Sort (D&C) |
| Loading ke kapal            | DynamicArray  | thread paralel   |

Alasan pemilihan struktur:

- **Queue** untuk gerbang: keadilan FIFO -> truk yang datang lebih dulu
  dilayani lebih dulu (analog antrian bank).
- **Stack** untuk yard: kontainer fisik benar-benar **ditumpuk**.
  Mengakses kontainer di tengah tumpukan secara langsung tidak mungkin
  -> harus mengambil dari atas dulu (LIFO).
- **DynamicArray** untuk kapal & sortir: butuh **akses indeks acak**
  agar bisa di-merge sort dan diakses paralel oleh banyak derek.

Inilah inti pelajaran: **pemilihan struktur data ditentukan oleh pola
akses yang dibutuhkan**, bukan sekadar kebiasaan.

---

## 5. Kompleksitas Ringkasan

| Operasi                          | Kompleksitas        |
|----------------------------------|---------------------|
| `Queue::enqueue` / `dequeue`     | `O(1)`              |
| `Stack::push` / `pop`            | `O(1)`              |
| `DynamicArray::push` (amortisasi)| `O(1)`              |
| Merge Sort (serial)              | `O(n log n)` waktu, `O(n)` memori |
| Merge Sort (paralel, k core)     | `O((n/k) log n + n)` |
| Loading paralel (k derek)        | `O(n/k)` work per derek |

---

## 6. Demo Saat Presentasi (Saran Alur)

1. **Buka aplikasi** -> jelaskan menu.
2. **Demo otomatis** (`8`) untuk mengisi sistem dengan cepat.
3. **Tampilkan status** (`4`) -> tunjuk antrian truk (Queue) dan
   tumpukan kontainer (Stack) di terminal.
4. Tunjukkan **ENQUEUE / DEQUEUE / PUSH / POP** satu-per-satu (1, 2, 3).
5. Jelaskan kenapa harus disortir, lalu **D&C Merge Sort** (`5`).
6. Jalankan **loading paralel** (`6`) -> tunjuk log derek yang
   bekerja saling-silang.
7. Tutup dengan **benchmark** (`7`, `n = 200000`) untuk menunjukkan
   speedup paralel vs serial.

---

## 7. Referensi Singkat

- Cormen, Leiserson, Rivest, Stein, *Introduction to Algorithms* (CLRS),
  bab Merge Sort dan Multithreaded Algorithms.
- Hukum Amdahl: G. Amdahl, 1967.
- Dokumentasi C++17 `<thread>`, `<mutex>`, `<atomic>`.
