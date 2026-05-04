#ifndef STACK_HPP
#define STACK_HPP

#include <stdexcept>

template <typename T>
class Stack {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* topNode;
    int sizeCount;

public:
    Stack() : topNode(nullptr), sizeCount(0) {}

    ~Stack() {
        while (topNode != nullptr) {
            Node* tmp = topNode;
            topNode = topNode->next;
            delete tmp;
        }
    }

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const T& value) {
        Node* baru = new Node(value);
        baru->next = topNode;
        topNode = baru;
        sizeCount++;
    }

    T pop() {
        if (topNode == nullptr) {
            throw std::runtime_error("Stack kosong: tidak bisa pop");
        }
        Node* tmp = topNode;
        T value = tmp->data;
        topNode = topNode->next;
        delete tmp;
        sizeCount--;
        return value;
    }

    const T& top() const {
        if (topNode == nullptr) {
            throw std::runtime_error("Stack kosong: tidak bisa top");
        }
        return topNode->data;
    }

    bool isEmpty() const { return topNode == nullptr; }
    int size() const { return sizeCount; }

    template <typename Fn>
    void forEachTopDown(Fn fn) const {
        Node* cur = topNode;
        int idx = 0;
        while (cur != nullptr) {
            fn(idx, cur->data);
            cur = cur->next;
            idx++;
        }
    }
};

#endif
