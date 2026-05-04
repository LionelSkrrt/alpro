#ifndef DYNAMIC_ARRAY_HPP
#define DYNAMIC_ARRAY_HPP

#include <stdexcept>

template <typename T>
class DynamicArray {
private:
    T* data;
    int sizeCount;
    int kapasitas;

    void grow(int kapasitasBaru) {
        T* baru = new T[kapasitasBaru];
        for (int i = 0; i < sizeCount; i++) {
            baru[i] = data[i];
        }
        delete[] data;
        data = baru;
        kapasitas = kapasitasBaru;
    }

public:
    DynamicArray() : data(nullptr), sizeCount(0), kapasitas(0) {}

    explicit DynamicArray(int n) : data(nullptr), sizeCount(0), kapasitas(0) {
        if (n > 0) {
            data = new T[n];
            kapasitas = n;
        }
    }

    DynamicArray(const DynamicArray& other)
        : data(nullptr), sizeCount(0), kapasitas(0) {
        if (other.kapasitas > 0) {
            data = new T[other.kapasitas];
            kapasitas = other.kapasitas;
            sizeCount = other.sizeCount;
            for (int i = 0; i < sizeCount; i++) data[i] = other.data[i];
        }
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) return *this;
        delete[] data;
        data = nullptr;
        kapasitas = 0;
        sizeCount = 0;
        if (other.kapasitas > 0) {
            data = new T[other.kapasitas];
            kapasitas = other.kapasitas;
            sizeCount = other.sizeCount;
            for (int i = 0; i < sizeCount; i++) data[i] = other.data[i];
        }
        return *this;
    }

    ~DynamicArray() { delete[] data; }

    void push(const T& value) {
        if (sizeCount == kapasitas) {
            grow(kapasitas == 0 ? 4 : kapasitas * 2);
        }
        data[sizeCount++] = value;
    }

    T& operator[](int idx) {
        if (idx < 0 || idx >= sizeCount) throw std::out_of_range("Index OOB");
        return data[idx];
    }

    const T& operator[](int idx) const {
        if (idx < 0 || idx >= sizeCount) throw std::out_of_range("Index OOB");
        return data[idx];
    }

    int size() const { return sizeCount; }
    bool isEmpty() const { return sizeCount == 0; }
};

#endif
