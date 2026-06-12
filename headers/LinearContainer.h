#pragma once

#include "MutableListSequence.h"
#include "Exception.h"
#include <utility>

template <typename T, typename Derived>
class LinearContainer {
protected:
    MutableListSequence<T> data;

public:
    // Конструкторы

    //пустой контейнер
    LinearContainer() = default;
    //из готовой последовательности
    explicit LinearContainer(const MutableListSequence<T>& seq) : data(seq) {}
    //копирование
    LinearContainer(const LinearContainer& other) : data(other.data) {}
    //деструктор
    ~LinearContainer() = default;
    //оператор присваивания
    LinearContainer& operator=(const LinearContainer& other) {
        if (this != &other) {
            data = other.data;
        }
        return *this;
    }

    // Общие методы

    int GetSize() const { return data.GetLength(); }
    bool IsEmpty() const { return data.GetLength() == 0; }
    T Get(int index) const { return data.Get(index); }

    // Иммутабельные операции
    Derived Map(T (*func)(const T&)) const {
        MutableListSequence<T> copy(data);
        copy.Map(func);
        return Derived(copy);
    }

    Derived Where(bool (*pred)(const T&)) const {
        MutableListSequence<T> copy(data);
        copy.Where(pred);
        return Derived(copy);
    }

    T Reduce(T (*func)(const T&, const T&), const T& init) const {
        return data.Reduce(func, init);
    }

    Derived Concat(const LinearContainer<T, Derived>& other) const {
        MutableListSequence<T> copy(data);
        Sequence<T>* otherSeq = const_cast<MutableListSequence<T>*>(&other.data);
        copy.Concat(otherSeq);
        return Derived(copy);
    }

    //извлекает последовательность
    Derived GetSubContainer(int start, int end) const {
        if (start < 0 || end >= data.GetLength() || start > end) {
            throw IndexOutOfRangeException();
        }
        // Создаём копию и вызываем GetSubSequence на ней (не const)
        MutableListSequence<T> temp(data);
        Sequence<T>* sub = temp.GetSubSequence(start, end);
        MutableListSequence<T> result;
        for (int i = 0; i < sub->GetLength(); ++i) {
            result.Append(sub->Get(i));
        }
        delete sub;
        return Derived(result);
    }

    // Новые методы для ЛР3
    int FindSubsequence(const LinearContainer<T, Derived>& pattern) const {
        int n = data.GetLength();
        int m = pattern.data.GetLength();
        if (m == 0) return 0;
        if (m > n) return -1;
        for (int i = 0; i <= n - m; ++i) {
            bool ok = true;
            for (int j = 0; j < m; ++j) {
                if (data.Get(i + j) != pattern.data.Get(j)) {
                    ok = false;
                    break;
                }
            }
            if (ok) return i;
        }
        return -1;
    }

    std::pair<Derived, Derived> Split(bool (*pred)(const T&)) const {
        MutableListSequence<T> trueSeq;
        MutableListSequence<T> falseSeq;
        for (int i = 0; i < data.GetLength(); ++i) {
            const T& item = data.Get(i);
            if (pred(item)) {
                trueSeq.Append(item);
            } else {
                falseSeq.Append(item);
            }
        }
        return { Derived(trueSeq), Derived(falseSeq) };
    }
};