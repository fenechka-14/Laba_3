// Deque.h
#pragma once

#include "LinearContainer.h"

template <typename T>
class Deque : public LinearContainer<T, Deque<T>> {
public:
    using LinearContainer<T, Deque<T>>::LinearContainer;

    // Добавление в начало
    void PushFront(const T& item) {
        this->data.Prepend(item);
    }

    // Добавление в конец
    void PushBack(const T& item) {
        this->data.Append(item);
    }

    // Удаление из начала
    T PopFront() {
        if (this->data.GetLength() == 0) throw EmptyStructerException();
        T front = this->data.GetFirst();
        this->data.RemoveAt(0);
        return front;
    }

    // Удаление из конца
    T PopBack() {
        if (this->data.GetLength() == 0) throw EmptyStructerException();
        T back = this->data.GetLast();
        this->data.RemoveAt(this->data.GetLength() - 1);
        return back;
    }

    // Просмотр начала (без удаления)
    T& Front() {
        if (this->data.GetLength() == 0) throw EmptyStructerException();
        return this->data.GetFirst();
    }

    // Просмотр конца (без удаления)
    T& Back() {
        if (this->data.GetLength() == 0) throw EmptyStructerException();
        return this->data.GetLast();
    }

    // Константные версии
    const T& Front() const {
        if (this->data.GetLength() == 0) throw EmptyStructerException();
        return this->data.GetFirst();
    }

    const T& Back() const {
        if (this->data.GetLength() == 0) throw EmptyStructerException();
        return this->data.GetLast();
    }
};