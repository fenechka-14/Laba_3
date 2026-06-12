#include "../headers/Vector.h"
#include <iostream>
#include <cmath>

#define CHECK(condition, message) \
    if (!(condition)) { \
        std::cout << "[FAIL] " << message << std::endl; \
        return 1; \
    }

#define CHECK_THROWS(expression, message) \
    try { \
        expression; \
        std::cout << "[FAIL] " << message << " (exception expected)" << std::endl; \
        return 1; \
    } catch (const InvalidArgumentException&) { \
    }

#define TEST_OK(name) \
    std::cout << "[OK] " << name << std::endl;

int main_Vector() {
    // ----------------------------------------------------------------------
    // Тест 1: Конструктор по умолчанию
    // ----------------------------------------------------------------------
    {
        Vector<int> v;
        CHECK(v.GetSize() == 0, "Default constructor: size should be 0");
        TEST_OK("Default constructor");
    }

    // ----------------------------------------------------------------------
    // Тест 2: Конструктор из массива
    // ----------------------------------------------------------------------
    {
        int arr[] = {1, 2, 3, 4, 5};
        Vector<int> v(arr, 5);
        CHECK(v.GetSize() == 5, "Array constructor: size should be 5");
        CHECK(v.Get(0) == 1, "Array constructor: v[0] = 1");
        CHECK(v.Get(2) == 3, "Array constructor: v[2] = 3");
        CHECK(v.Get(4) == 5, "Array constructor: v[4] = 5");
        TEST_OK("Constructor from array");
    }

    // ----------------------------------------------------------------------
    // Тест 3: Оператор []
    // ----------------------------------------------------------------------
    {
        int arr[] = {10, 20, 30, 40};
        Vector<int> v(arr, 4);
        CHECK(v[0] == 10, "operator[]: v[0] = 10");
        CHECK(v[1] == 20, "operator[]: v[1] = 20");
        CHECK(v[2] == 30, "operator[]: v[2] = 30");
        CHECK(v[3] == 40, "operator[]: v[3] = 40");
        TEST_OK("operator[]");
    }

    // ----------------------------------------------------------------------
    // Тест 4: Сложение векторов
    // ----------------------------------------------------------------------
    {
        int arr1[] = {1, 2, 3};
        int arr2[] = {4, 5, 6};
        Vector<int> v1(arr1, 3);
        Vector<int> v2(arr2, 3);

        Vector<int> v3 = v1.Add(v2);

        CHECK(v3.GetSize() == 3, "Add: size should be 3");
        CHECK(v3[0] == 5, "Add: 1+4=5");
        CHECK(v3[1] == 7, "Add: 2+5=7");
        CHECK(v3[2] == 9, "Add: 3+6=9");
        TEST_OK("Vector addition");
    }

    // ----------------------------------------------------------------------
    // Тест 5: Сложение с разной длиной (исключение)
    // ----------------------------------------------------------------------
    {
        int arr1[] = {1, 2, 3};
        int arr2[] = {4, 5};
        Vector<int> v1(arr1, 3);
        Vector<int> v2(arr2, 2);

        CHECK_THROWS(v1.Add(v2), "Add with different sizes should throw");
        TEST_OK("Add with different sizes throws exception");
    }

    // ----------------------------------------------------------------------
    // Тест 6: Умножение на скаляр
    // ----------------------------------------------------------------------
    {
        int arr[] = {1, 2, 3, 4};
        Vector<int> v1(arr, 4);

        Vector<int> v2 = v1.Multiply(3);

        CHECK(v2.GetSize() == 4, "Multiply: size should be 4");
        CHECK(v2[0] == 3, "Multiply: 1*3=3");
        CHECK(v2[1] == 6, "Multiply: 2*3=6");
        CHECK(v2[2] == 9, "Multiply: 3*3=9");
        CHECK(v2[3] == 12, "Multiply: 4*3=12");
        TEST_OK("Scalar multiplication");
    }

    // ----------------------------------------------------------------------
    // Тест 7: Скалярное произведение
    // ----------------------------------------------------------------------
    {
        int arr1[] = {1, 2, 3};
        int arr2[] = {4, 5, 6};
        Vector<int> v1(arr1, 3);
        Vector<int> v2(arr2, 3);

        int dot = v1.Dot(v2);

        CHECK(dot == 32, "Dot: 1*4 + 2*5 + 3*6 = 4+10+18 = 32");
        TEST_OK("Dot product");
    }

    // ----------------------------------------------------------------------
    // Тест 8: Норма вектора
    // ----------------------------------------------------------------------
    {
        int arr[] = {3, 4};
        Vector<int> v(arr, 2);

        double norm = v.Norm();

        CHECK(std::abs(norm - 5.0) < 0.0001, "Norm: sqrt(3^2+4^2)=5");
        TEST_OK("Euclidean norm");
    }

    // ----------------------------------------------------------------------
    // Тест 9: Норма для пустого вектора
    // ----------------------------------------------------------------------
    {
        Vector<int> v;

        double norm = v.Norm();

        CHECK(std::abs(norm - 0.0) < 0.0001, "Norm of empty vector: 0");
        TEST_OK("Norm of empty vector");
    }

    // ----------------------------------------------------------------------
    // Тест 10: Оператор +
    // ----------------------------------------------------------------------
    {
        int arr1[] = {1, 2, 3};
        int arr2[] = {4, 5, 6};
        Vector<int> v1(arr1, 3);
        Vector<int> v2(arr2, 3);

        Vector<int> v3 = v1 + v2;

        CHECK(v3[0] == 5, "operator+: 1+4=5");
        CHECK(v3[1] == 7, "operator+: 2+5=7");
        CHECK(v3[2] == 9, "operator+: 3+6=9");
        TEST_OK("operator+");
    }

    // ----------------------------------------------------------------------
    // Тест 11: Оператор * (умножение на скаляр)
    // ----------------------------------------------------------------------
    {
        int arr[] = {1, 2, 3};
        Vector<int> v1(arr, 3);

        Vector<int> v2 = v1 * 3;

        CHECK(v2[0] == 3, "operator* (scalar): 1*3=3");
        CHECK(v2[1] == 6, "operator* (scalar): 2*3=6");
        CHECK(v2[2] == 9, "operator* (scalar): 3*3=9");
        TEST_OK("operator* (scalar)");
    }

    // ----------------------------------------------------------------------
    // Тест 12: Оператор * (скалярное произведение)
    // ----------------------------------------------------------------------
    {
        int arr1[] = {1, 2, 3};
        int arr2[] = {4, 5, 6};
        Vector<int> v1(arr1, 3);
        Vector<int> v2(arr2, 3);

        int dot = v1 * v2;

        CHECK(dot == 32, "operator* (dot): 32");
        TEST_OK("operator* (dot product)");
    }

    // ----------------------------------------------------------------------
    // Тест 13: Копирование
    // ----------------------------------------------------------------------
    {
        int arr[] = {1, 2, 3};
        Vector<int> v1(arr, 3);

        Vector<int> v2 = v1;

        CHECK(v2.GetSize() == 3, "Copy: size should be 3");
        CHECK(v2[0] == 1, "Copy: v2[0]=1");
        CHECK(v2[1] == 2, "Copy: v2[1]=2");
        CHECK(v2[2] == 3, "Copy: v2[2]=3");
        TEST_OK("Copy constructor");
    }

    // ----------------------------------------------------------------------
    // Тест 14: Разные типы (double)
    // ----------------------------------------------------------------------
    {
        double arr1[] = {1.5, 2.5, 3.5};
        double arr2[] = {0.5, 1.5, 2.5};
        Vector<double> v1(arr1, 3);
        Vector<double> v2(arr2, 3);

        Vector<double> v3 = v1 + v2;
        CHECK(std::abs(v3[0] - 2.0) < 0.0001, "Double: 1.5+0.5=2.0");
        CHECK(std::abs(v3[1] - 4.0) < 0.0001, "Double: 2.5+1.5=4.0");
        CHECK(std::abs(v3[2] - 6.0) < 0.0001, "Double: 3.5+2.5=6.0");

        double dot = v1 * v2;
        CHECK(std::abs(dot - 13.25) < 0.0001, "Double dot: 1.5*0.5+2.5*1.5+3.5*2.5=13.25");
        TEST_OK("Different types (double)");
    }

    std::cout << std::endl << "=== Vector TESTS PASSED ===" << std::endl;
    return 0;
}

int main() {
    return main_Vector();
}