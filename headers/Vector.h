// Vector.h
#pragma once

#include "MutableArraySequence.h"
#include <cmath>

template <typename T>
class Vector {
private:
    MutableArraySequence<T> data;

public:
    Vector() = default;

    Vector(T* arr, int size) {
        for (int i = 0; i < size; ++i) {
            data.Append(arr[i]);
        }
    }

    int GetSize() const { return data.GetLength(); }
    T Get(int index) const { return data.Get(index); }
    T operator[](int index) const { return data.Get(index); }

    // Сложение
    Vector<T> Add(const Vector<T>& other) const {
        if (GetSize() != other.GetSize()) throw InvalidArgumentException();
        Vector<T> result;
        for (int i = 0; i < GetSize(); ++i) {
            result.data.Append(data.Get(i) + other.data.Get(i));
        }
        return result;
    }

    // Умножение на скаляр
    Vector<T> Multiply(T scalar) const {
        Vector<T> result;
        for (int i = 0; i < GetSize(); ++i) {
            result.data.Append(data.Get(i) * scalar);
        }
        return result;
    }

    // Скалярное произведение
    T Dot(const Vector<T>& other) const {
        if (GetSize() != other.GetSize()) throw InvalidArgumentException();
        T result = 0;
        for (int i = 0; i < GetSize(); ++i) {
            result += data.Get(i) * other.data.Get(i);
        }
        return result;
    }

    // Норма
    double Norm() const {
        double sum = 0;
        for (int i = 0; i < GetSize(); ++i) {
            sum += data.Get(i) * data.Get(i);
        }
        return std::sqrt(sum);
    }

    // Операторы
    Vector<T> operator+(const Vector<T>& other) const { return Add(other); }
    Vector<T> operator*(T scalar) const { return Multiply(scalar); }
    T operator*(const Vector<T>& other) const { return Dot(other); }
};