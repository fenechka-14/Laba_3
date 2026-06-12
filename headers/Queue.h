#pragma once

#include "LinearContainer.h"

template <typename T>
class Queue : public LinearContainer<T, Queue<T>> {
public:
    using LinearContainer<T, Queue<T>>::LinearContainer;

    // Мутабельные операции
    void Enqueue(const T& item) { this->data.Append(item); }

    T Dequeue() {
        if (this->data.GetLength() == 0) throw EmptyStructerException();
        T front = this->data.GetFirst();
        this->data.RemoveAt(0);
        return front;
    }

    T& Peek() {
        if (this->data.GetLength() == 0) throw EmptyStructerException();
        return this->data.GetFirst();
    }

    // Обёртка для совместимости с тестами
    Queue<T> GetSubQueue(int start, int end) const {
        return this->GetSubContainer(start, end);
    }
};