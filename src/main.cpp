// =====================================================================
//  SIMULATOR PELABUHAN KONTAINER CERDAS
//  Implementasi STACK, QUEUE, Divide & Conquer, dan Algoritma Paralel
//  Tanpa fungsi instan (tanpa STL container & tanpa std::sort)
// =====================================================================

#include "Stack.hpp"
#include "Queue.hpp"
#include "Container.hpp"
#include "DynamicArray.hpp"
#include "MergeSort.hpp"
#include "ParallelMergeSort.hpp"

#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <mutex>
#include <atomic>
#include <random>
#include <iomanip>

// ----------------------- Utilitas tampilan ---------------------------

static void garis(char c = '=', int n = 70) {
    for (int i = 0; i < n; i++) std::cout << c;
    std::cout << '\n';
}

static void judulBox(const std::string& judul) {
    garis('=');
    int padding = (70 - (int)judul.size()) / 2;
    if (padding < 0) padding = 0;
    for (int i = 0; i < padding; i++) std::cout << ' ';
    std::cout << judul << '\n';
    garis('=');
}

static long sekarangMs() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(
               steady_clock::now().time_since_epoch())
        .count();
}

// ----------------------- Generator data ------------------------------

static std::string genIdContainer(int seq) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "CTR-%05d", seq);
    return std::string(buf);
}

static std::string genPlat(int seq) {
    static const char* huruf[] = {"B", "D", "F", "L", "AB", "BG"};
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%s %d XYZ",
                  huruf[seq % 6], 1000 + (seq * 37) % 8999);
    return std::string(buf);
}

static const char* genTujuan(int seq) {
    static const char* tujuan[] = {
        "Surabaya", "Makassar", "Medan", "Singapura",
        "Tokyo",    "Rotterdam", "Sydney", "Mumbai"};
    return tujuan[seq % 8];
}

static const char* genSopir(int seq) {
    static const char* nama[] = {"Budi", "Sari", "Joko", "Dewi",
                                 "Andi", "Rini", "Bayu", "Lina"};
    return nama[seq % 8];
}

// --------------------- State global pelabuhan ------------------------

struct Pelabuhan {
    Queue<Truk> antrianTruk;
    Stack<Container> yardPenyimpanan;
    DynamicArray<Container> kapalSiapBerangkat;
    int counterContainer = 1;
    int counterTruk = 1;
};

// --------------------------- Operasi --------------------------------

static void truKmasuk(Pelabuhan& p) {
    Truk t(genPlat(p.counterTruk), genSopir(p.counterTruk - 1),
           20 + (p.counterTruk * 7) % 21, sekarangMs());
    p.antrianTruk.enqueue(t);
    std::cout << "[ENQUEUE] Truk " << t.platNomor
              << " (sopir: " << t.namaSopir
              << ") masuk antrian gerbang.\n";
    p.counterTruk++;
}

static void prosesAntrianTruk(Pelabuhan& p) {
    if (p.antrianTruk.isEmpty()) {
        std::cout << "[INFO] Antrian truk kosong.\n";
        return;
    }
    Truk t = p.antrianTruk.dequeue();
    std::cout << "[DEQUEUE] Truk " << t.platNomor
              << " dilayani petugas gerbang.\n";

    std::string id = genIdContainer(p.counterContainer++);
    int berat = 5000 + (p.counterContainer * 137) % 25000;
    int prioritas = 1 + (p.counterContainer * 53) % 10;
    Container c(id, genTujuan(p.counterContainer), berat, prioritas,
                sekarangMs());

    p.yardPenyimpanan.push(c);
    std::cout << "[PUSH ] Kontainer " << c.id
              << " ditumpuk di yard (tujuan: " << c.tujuan
              << ", berat: " << c.berat << " kg, prioritas: " << c.prioritas
              << ").\n";
}

static void bongkarKontainerAtas(Pelabuhan& p) {
    if (p.yardPenyimpanan.isEmpty()) {
        std::cout << "[INFO] Yard kosong, tidak ada kontainer untuk dibongkar.\n";
        return;
    }
    Container c = p.yardPenyimpanan.pop();
    std::cout << "[POP  ] Kontainer " << c.id
              << " dibongkar dari atas tumpukan -> dipindah ke kapal.\n";
    p.kapalSiapBerangkat.push(c);
}

static void tampilkanStatus(const Pelabuhan& p) {
    judulBox("STATUS PELABUHAN");

    std::cout << "Antrian truk di gerbang (FIFO, total "
              << p.antrianTruk.size() << "):\n";
    if (p.antrianTruk.isEmpty()) {
        std::cout << "  (kosong)\n";
    } else {
        p.antrianTruk.forEachFrontBack([](int idx, const Truk& t) {
            std::cout << "  " << (idx == 0 ? "[DEPAN] " : "        ")
                      << t.platNomor << "  sopir: " << t.namaSopir << '\n';
        });
    }

    std::cout << "\nYard penyimpanan kontainer (LIFO, total "
              << p.yardPenyimpanan.size() << "):\n";
    if (p.yardPenyimpanan.isEmpty()) {
        std::cout << "  (kosong)\n";
    } else {
        p.yardPenyimpanan.forEachTopDown([](int idx, const Container& c) {
            std::cout << "  " << (idx == 0 ? "[ATAS ] " : "        ")
                      << c.id << "  -> " << c.tujuan
                      << "  (" << c.berat << " kg, prio "
                      << c.prioritas << ")\n";
        });
    }

    std::cout << "\nKapal: kontainer siap berangkat (total "
              << p.kapalSiapBerangkat.size() << "):\n";
    if (p.kapalSiapBerangkat.isEmpty()) {
        std::cout << "  (kosong)\n";
    } else {
        for (int i = 0; i < p.kapalSiapBerangkat.size(); i++) {
            const Container& c = p.kapalSiapBerangkat[i];
            std::cout << "  " << std::setw(3) << (i + 1) << ". "
                      << c.id << "  -> " << c.tujuan
                      << "  (" << c.berat << " kg, prio "
                      << c.prioritas << ")\n";
        }
    }
    garis('-');
}

// --------------- Divide & Conquer: sortir kontainer ------------------

static void sortirKontainerDanC(Pelabuhan& p) {
    if (p.kapalSiapBerangkat.size() < 2) {
        std::cout << "[INFO] Minimal 2 kontainer di kapal untuk diurutkan.\n";
        return;
    }
    std::cout << "[D&C ] Menjalankan Merge Sort pada "
              << p.kapalSiapBerangkat.size()
              << " kontainer berdasarkan prioritas (desc) lalu berat (asc)...\n";

    auto cmp = [](const Container& a, const Container& b) {
        if (a.prioritas != b.prioritas) return a.prioritas > b.prioritas;
        return a.berat < b.berat;
    };

    long t0 = sekarangMs();
    alg::mergeSort(p.kapalSiapBerangkat, cmp);
    long t1 = sekarangMs();

    std::cout << "[D&C ] Selesai dalam " << (t1 - t0) << " ms.\n";
}

// ------------------ Algoritma Paralel: loading kapal -----------------
//
// Beberapa derek (crane) memuat kontainer dari kapal ke palka secara
// paralel. Tiap derek mengambil indeks via atomic counter, lalu
// "memuat" kontainer (disimulasikan dengan komputasi sibuk).
// ---------------------------------------------------------------------

struct HasilLoading {
    int totalDimuat;
    long totalBeratDimuat;
};

static void derekKerja(const DynamicArray<Container>& kontainer,
                       std::atomic<int>& indeks,
                       HasilLoading& hasil,
                       std::mutex& mtxLog,
                       int idDerek) {
    HasilLoading lokal{0, 0};
    while (true) {
        int idx = indeks.fetch_add(1);
        if (idx >= kontainer.size()) break;
        const Container& c = kontainer[idx];

        // Simulasi waktu memuat berbanding lurus dengan berat
        volatile long sibuk = 0;
        long iter = 200000L + c.berat * 10L;
        for (long k = 0; k < iter; k++) sibuk += k;
        (void)sibuk;

        lokal.totalDimuat += 1;
        lokal.totalBeratDimuat += c.berat;

        {
            std::lock_guard<std::mutex> kunci(mtxLog);
            std::cout << "  [Derek-" << idDerek << "] memuat " << c.id
                      << " (" << c.berat << " kg) -> " << c.tujuan << '\n';
        }
    }
    hasil = lokal;
}

static void loadingParalel(Pelabuhan& p) {
    if (p.kapalSiapBerangkat.isEmpty()) {
        std::cout << "[INFO] Tidak ada kontainer untuk dimuat.\n";
        return;
    }

    unsigned int jumlahDerek = std::thread::hardware_concurrency();
    if (jumlahDerek == 0) jumlahDerek = 2;
    if ((int)jumlahDerek > p.kapalSiapBerangkat.size()) {
        jumlahDerek = p.kapalSiapBerangkat.size();
    }

    std::cout << "[PAR ] Menjalankan " << jumlahDerek
              << " derek paralel untuk memuat "
              << p.kapalSiapBerangkat.size() << " kontainer...\n";

    std::atomic<int> indeks(0);
    std::mutex mtxLog;
    DynamicArray<HasilLoading> hasil((int)jumlahDerek);
    for (unsigned int i = 0; i < jumlahDerek; i++) {
        hasil.push({0, 0});
    }

    std::thread* derek = new std::thread[jumlahDerek];
    long t0 = sekarangMs();
    for (unsigned int i = 0; i < jumlahDerek; i++) {
        derek[i] = std::thread(derekKerja,
                               std::cref(p.kapalSiapBerangkat),
                               std::ref(indeks),
                               std::ref(hasil[(int)i]),
                               std::ref(mtxLog),
                               (int)i + 1);
    }
    for (unsigned int i = 0; i < jumlahDerek; i++) derek[i].join();
    long t1 = sekarangMs();
    delete[] derek;

    int totalDimuat = 0;
    long totalBerat = 0;
    for (int i = 0; i < hasil.size(); i++) {
        totalDimuat += hasil[i].totalDimuat;
        totalBerat += hasil[i].totalBeratDimuat;
    }

    std::cout << "[PAR ] Selesai dalam " << (t1 - t0) << " ms. "
              << "Total dimuat: " << totalDimuat
              << " kontainer, total berat: " << totalBerat << " kg.\n";

    // Setelah dimuat, kosongkan kapal (sudah diberangkatkan).
    p.kapalSiapBerangkat = DynamicArray<Container>();
}

// ----------------- Benchmark serial vs paralel -----------------------

static void benchmarkSortir() {
    judulBox("BENCHMARK MERGE SORT: SERIAL vs PARALEL");

    int N;
    std::cout << "Jumlah kontainer untuk benchmark (mis. 200000): ";
    if (!(std::cin >> N) || N <= 0) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "[INFO] Input tidak valid.\n";
        return;
    }

    std::mt19937 rng(42);
    std::uniform_int_distribution<int> distBerat(1000, 30000);
    std::uniform_int_distribution<int> distPrio(1, 10);

    DynamicArray<Container> arrSerial(N);
    DynamicArray<Container> arrParalel(N);
    for (int i = 0; i < N; i++) {
        Container c(genIdContainer(i + 1), genTujuan(i),
                    distBerat(rng), distPrio(rng), sekarangMs());
        arrSerial.push(c);
        arrParalel.push(c);
    }

    auto cmp = [](const Container& a, const Container& b) {
        if (a.prioritas != b.prioritas) return a.prioritas > b.prioritas;
        return a.berat < b.berat;
    };

    long t0 = sekarangMs();
    alg::mergeSort(arrSerial, cmp);
    long t1 = sekarangMs();

    long t2 = sekarangMs();
    alg::mergeSortParalel(arrParalel, cmp);
    long t3 = sekarangMs();

    std::cout << "  Serial   : " << (t1 - t0) << " ms\n";
    std::cout << "  Paralel  : " << (t3 - t2) << " ms\n";
    if ((t3 - t2) > 0) {
        double sp = (double)(t1 - t0) / (double)(t3 - t2);
        std::cout << "  Speedup  : " << std::fixed << std::setprecision(2)
                  << sp << "x\n";
    }

    bool sama = true;
    for (int i = 0; i < arrSerial.size(); i++) {
        if (arrSerial[i].id != arrParalel[i].id ||
            arrSerial[i].prioritas != arrParalel[i].prioritas) {
            sama = false;
            break;
        }
    }
    std::cout << "  Verifikasi hasil: "
              << (sama ? "IDENTIK (benar)" : "BERBEDA (salah!)") << '\n';
    garis('-');
}

// --------------------------- Demo otomatis ---------------------------

static void demoOtomatis(Pelabuhan& p) {
    std::cout << "[DEMO] Mengisi 6 truk -> proses semua -> bongkar 3 kontainer.\n";
    for (int i = 0; i < 6; i++) truKmasuk(p);
    for (int i = 0; i < 6; i++) prosesAntrianTruk(p);
    for (int i = 0; i < 3; i++) bongkarKontainerAtas(p);
    tampilkanStatus(p);
}

// ------------------------------ Menu ---------------------------------

static void cetakMenu() {
    garis('=');
    std::cout << "  SIMULATOR PELABUHAN KONTAINER CERDAS\n";
    std::cout << "  Stack | Queue | Divide & Conquer | Paralel\n";
    garis('=');
    std::cout << " 1. Truk masuk antrian gerbang        (ENQUEUE)\n";
    std::cout << " 2. Layani truk -> tumpuk kontainer   (DEQUEUE + PUSH)\n";
    std::cout << " 3. Bongkar kontainer atas ke kapal   (POP)\n";
    std::cout << " 4. Tampilkan status pelabuhan\n";
    std::cout << " 5. Sortir kontainer kapal (D&C Merge Sort)\n";
    std::cout << " 6. Loading paralel ke kapal (Multi-thread)\n";
    std::cout << " 7. Benchmark sortir: serial vs paralel\n";
    std::cout << " 8. Demo otomatis (isi cepat)\n";
    std::cout << " 0. Keluar\n";
    garis('-');
    std::cout << "Pilihan: ";
}

int main() {
    Pelabuhan p;
    judulBox("SELAMAT DATANG DI PELABUHAN KONTAINER CERDAS");
    std::cout << "Studi kasus dunia nyata:\n";
    std::cout << "  - QUEUE  : antrian truk di gerbang masuk (FIFO)\n";
    std::cout << "  - STACK  : tumpukan kontainer di yard (LIFO)\n";
    std::cout << "  - D&C    : sortir kontainer berdasar prioritas (Merge Sort)\n";
    std::cout << "  - PARALEL: beberapa derek memuat kontainer ke kapal\n";

    while (true) {
        cetakMenu();
        int pilih;
        if (!(std::cin >> pilih)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "[INFO] Masukan tidak valid.\n";
            continue;
        }
        switch (pilih) {
            case 1: truKmasuk(p); break;
            case 2: prosesAntrianTruk(p); break;
            case 3: bongkarKontainerAtas(p); break;
            case 4: tampilkanStatus(p); break;
            case 5: sortirKontainerDanC(p); break;
            case 6: loadingParalel(p); break;
            case 7: benchmarkSortir(); break;
            case 8: demoOtomatis(p); break;
            case 0:
                std::cout << "Terima kasih. Pelabuhan ditutup.\n";
                return 0;
            default:
                std::cout << "[INFO] Pilihan tidak dikenali.\n";
        }
    }
}
