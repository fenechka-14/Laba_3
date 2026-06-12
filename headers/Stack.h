#pragma once

#include "LinearContainer.h"

template <typename T>
class Stack : public LinearContainer<T, Stack<T>> {
public:
    using LinearContainer<T, Stack<T>>::LinearContainer;

    // Мутабельные операции
    void Push(const T& item) { this->data.Append(item); }

    T Pop() {
        if (this->data.GetLength() == 0) throw EmptyStructerException();
        T top = this->data.GetLast();
        this->data.RemoveAt(this->data.GetLength() - 1);
        return top;
    }

    T& Top() {
        if (this->data.GetLength() == 0) throw EmptyStructerException();
        return this->data.GetLast();
    }

    // Обёртка для совместимости с тестами
    Stack<T> GetSubStack(int start, int end) const {
        return this->GetSubContainer(start, end);
    }
};