#ifndef QUEUE_HPP
#define QUEUE_HPP

#include <stdexcept>

template <typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* frontNode;
    Node* backNode;
    int sizeCount;

public:
    Queue() : frontNode(nullptr), backNode(nullptr), sizeCount(0) {}

    ~Queue() {
        while (frontNode != nullptr) {
            Node* tmp = frontNode;
            frontNode = frontNode->next;
            delete tmp;
        }
    }

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void enqueue(const T& value) {
        Node* baru = new Node(value);
        if (backNode == nullptr) {
            frontNode = backNode = baru;
        } else {
            backNode->next = baru;
            backNode = baru;
        }
        sizeCount++;
    }

    T dequeue() {
        if (frontNode == nullptr) {
            throw std::runtime_error("Queue kosong: tidak bisa dequeue");
        }
        Node* tmp = frontNode;
        T value = tmp->data;
        frontNode = frontNode->next;
        if (frontNode == nullptr) backNode = nullptr;
        delete tmp;
        sizeCount--;
        return value;
    }

    const T& front() const {
        if (frontNode == nullptr) {
            throw std::runtime_error("Queue kosong: tidak bisa front");
        }
        return frontNode->data;
    }

    bool isEmpty() const { return frontNode == nullptr; }
    int size() const { return sizeCount; }

    template <typename Fn>
    void forEachFrontBack(Fn fn) const {
        Node* cur = frontNode;
        int idx = 0;
        while (cur != nullptr) {
            fn(idx, cur->data);
            cur = cur->next;
            idx++;
        }
    }
};

#endif
