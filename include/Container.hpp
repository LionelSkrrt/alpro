#ifndef CONTAINER_HPP
#define CONTAINER_HPP

#include <string>

struct Container {
    std::string id;
    std::string tujuan;
    int berat;
    int prioritas;
    long waktuMasuk;

    Container()
        : id(""), tujuan(""), berat(0), prioritas(0), waktuMasuk(0) {}

    Container(const std::string& id_, const std::string& tujuan_,
              int berat_, int prioritas_, long waktuMasuk_)
        : id(id_), tujuan(tujuan_), berat(berat_),
          prioritas(prioritas_), waktuMasuk(waktuMasuk_) {}
};

struct Truk {
    std::string platNomor;
    std::string namaSopir;
    int kapasitas;
    long waktuTiba;

    Truk() : platNomor(""), namaSopir(""), kapasitas(0), waktuTiba(0) {}
    Truk(const std::string& plat, const std::string& sopir, int kap, long tiba)
        : platNomor(plat), namaSopir(sopir), kapasitas(kap), waktuTiba(tiba) {}
};

#endif
