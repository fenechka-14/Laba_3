#include "Deque.h"
#include <iostream>
#include <string>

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
    } catch (const EmptyStructerException&) { \
    } catch (const IndexOutOfRangeException&) { \
    }

#define TEST_OK(name) \
    std::cout << "[OK] " << name << std::endl;

// Вспомогательные функции
int square(const int& x) { return x * x; }
int addOne(const int& x) { return x + 1; }
bool isEven(const int& x) { return x % 2 == 0; }
bool lessThan3(const int& x) { return x < 3; }
int sum(const int& a, const int& b) { return a + b; }
int multiply(const int& a, const int& b) { return a * b; }
int maxValue(const int& a, const int& b) { return (a > b) ? a : b; }

std::string concatStrings(const std::string& a, const std::string& b) { return a + b; }
std::string addExclamation(const std::string& s) { return s + "!"; }
bool lengthGreaterThan3(const std::string& s) { return s.length() > 3; }

int main_Deque() {
    // ----------------------------------------------------------------------
    // Тест 1: Конструктор по умолчанию
    // ----------------------------------------------------------------------
    {
        Deque<int> d;
        CHECK(d.GetSize() == 0, "Default constructor: size should be 0");
        CHECK(d.IsEmpty() == true, "Default constructor: deque should be empty");
        TEST_OK("Default constructor");
    }

    // ----------------------------------------------------------------------
    // Тест 2: PushBack
    // ----------------------------------------------------------------------
    {
        Deque<int> d;
        d.PushBack(10);
        d.PushBack(20);
        d.PushBack(30);

        CHECK(d.GetSize() == 3, "PushBack: size should be 3");
        CHECK(d.Front() == 10, "PushBack: front should be 10");
        CHECK(d.Back() == 30, "PushBack: back should be 30");
        TEST_OK("PushBack");
    }

    // ----------------------------------------------------------------------
    // Тест 3: PushFront
    // ----------------------------------------------------------------------
    {
        Deque<int> d;
        d.PushFront(30);
        d.PushFront(20);
        d.PushFront(10);

        CHECK(d.GetSize() == 3, "PushFront: size should be 3");
        CHECK(d.Front() == 10, "PushFront: front should be 10");
        CHECK(d.Back() == 30, "PushFront: back should be 30");
        TEST_OK("PushFront");
    }

    // ----------------------------------------------------------------------
    // Тест 4: PopBack
    // ----------------------------------------------------------------------
    {
        Deque<int> d;
        d.PushBack(1);
        d.PushBack(2);
        d.PushBack(3);

        int last = d.PopBack();
        CHECK(last == 3, "PopBack: should return 3");
        CHECK(d.GetSize() == 2, "PopBack: size should be 2");
        CHECK(d.Back() == 2, "PopBack: new back should be 2");
        TEST_OK("PopBack");
    }

    // ----------------------------------------------------------------------
    // Тест 5: PopFront
    // ----------------------------------------------------------------------
    {
        Deque<int> d;
        d.PushBack(1);
        d.PushBack(2);
        d.PushBack(3);

        int first = d.PopFront();
        CHECK(first == 1, "PopFront: should return 1");
        CHECK(d.GetSize() == 2, "PopFront: size should be 2");
        CHECK(d.Front() == 2, "PopFront: new front should be 2");
        TEST_OK("PopFront");
    }

    // ----------------------------------------------------------------------
    // Тест 6: Front и Back (константные)
    // ----------------------------------------------------------------------
    {
        const Deque<int> d = []() {
            Deque<int> tmp;
            tmp.PushBack(42);
            tmp.PushBack(100);
            return tmp;
        }();

        CHECK(d.Front() == 42, "Front const: should return 42");
        CHECK(d.Back() == 100, "Back const: should return 100");
        CHECK(d.GetSize() == 2, "Front/Back const: size unchanged");
        TEST_OK("Front and Back (const)");
    }

    // ----------------------------------------------------------------------
    // Тест 7: Pop на пустом деке
    // ----------------------------------------------------------------------
    {
        Deque<int> d;
        CHECK_THROWS(d.PopFront(), "PopFront on empty deque");
        CHECK_THROWS(d.PopBack(), "PopBack on empty deque");
        TEST_OK("Pop on empty deque throws exception");
    }

    // ----------------------------------------------------------------------
    // Тест 8: Front/Back на пустом деке
    // ----------------------------------------------------------------------
    {
        Deque<int> d;
        CHECK_THROWS(d.Front(), "Front on empty deque");
        CHECK_THROWS(d.Back(), "Back on empty deque");
        TEST_OK("Front/Back on empty deque throws exception");
    }

    // ----------------------------------------------------------------------
    // Тест 9: Конструктор копирования
    // ----------------------------------------------------------------------
    {
        Deque<int> d1;
        d1.PushBack(1);
        d1.PushBack(2);
        d1.PushBack(3);

        Deque<int> d2(d1);

        CHECK(d2.GetSize() == 3, "Copy constructor: size should match");
        CHECK(d2.PopFront() == 1, "Copy constructor: first element");
        CHECK(d2.PopFront() == 2, "Copy constructor: second element");
        CHECK(d2.PopFront() == 3, "Copy constructor: third element");
        CHECK(d1.GetSize() == 3, "Copy constructor: original unchanged");
        TEST_OK("Copy constructor");
    }

    // ----------------------------------------------------------------------
    // Тест 10: Оператор присваивания
    // ----------------------------------------------------------------------
    {
        Deque<int> d1;
        d1.PushBack(1);
        d1.PushBack(2);

        Deque<int> d2;
        d2.PushBack(99);

        d2 = d1;

        CHECK(d2.GetSize() == 2, "Assignment: size should match");
        CHECK(d2.PopFront() == 1, "Assignment: first element");
        CHECK(d2.PopFront() == 2, "Assignment: second element");
        CHECK(d1.GetSize() == 2, "Assignment: original unchanged");
        TEST_OK("Assignment operator");
    }

    // ----------------------------------------------------------------------
    // Тест 11: Map
    // ----------------------------------------------------------------------
    {
        Deque<int> d;
        d.PushBack(1);
        d.PushBack(2);
        d.PushBack(3);

        Deque<int> squared = d.Map(square);

        CHECK(squared.GetSize() == 3, "Map: size should match");
        CHECK(squared.PopFront() == 1, "Map: 1^2 = 1");
        CHECK(squared.PopFront() == 4, "Map: 2^2 = 4");
        CHECK(squared.PopFront() == 9, "Map: 3^2 = 9");
        CHECK(d.GetSize() == 3, "Map: original unchanged");
        TEST_OK("Map");
    }

    // ----------------------------------------------------------------------
    // Тест 12: Where
    // ----------------------------------------------------------------------
    {
        Deque<int> d;
        for (int i = 1; i <= 5; ++i) d.PushBack(i);

        Deque<int> evens = d.Where(isEven);

        CHECK(evens.GetSize() == 2, "Where: should filter to 2 elements");
        CHECK(evens.PopFront() == 2, "Where: first even is 2");
        CHECK(evens.PopFront() == 4, "Where: second even is 4");
        CHECK(d.GetSize() == 5, "Where: original unchanged");
        TEST_OK("Where");
    }

    // ----------------------------------------------------------------------
    // Тест 13: Reduce
    // ----------------------------------------------------------------------
    {
        Deque<int> d;
        d.PushBack(1);
        d.PushBack(2);
        d.PushBack(3);
        d.PushBack(4);

        int result = d.Reduce(sum, 0);
        CHECK(result == 10, "Reduce sum: 1+2+3+4 = 10");

        result = d.Reduce(multiply, 1);
        CHECK(result == 24, "Reduce multiply: 1*2*3*4 = 24");

        result = d.Reduce(maxValue, -100);
        CHECK(result == 4, "Reduce max: max = 4");
        TEST_OK("Reduce");
    }

    // ----------------------------------------------------------------------
    // Тест 14: Concat
    // ----------------------------------------------------------------------
    {
        Deque<int> d1;
        d1.PushBack(1);
        d1.PushBack(2);

        Deque<int> d2;
        d2.PushBack(3);
        d2.PushBack(4);

        Deque<int> result = d1.Concat(d2);

        CHECK(result.GetSize() == 4, "Concat: size should be 4");
        CHECK(result.PopFront() == 1, "Concat: first");
        CHECK(result.PopFront() == 2, "Concat: second");
        CHECK(result.PopFront() == 3, "Concat: third");
        CHECK(result.PopFront() == 4, "Concat: fourth");
        CHECK(d1.GetSize() == 2, "Concat: d1 unchanged");
        CHECK(d2.GetSize() == 2, "Concat: d2 unchanged");
        TEST_OK("Concat");
    }

    // ----------------------------------------------------------------------
    // Тест 15: GetSubContainer
    // ----------------------------------------------------------------------
    {
        Deque<int> d;
        for (int i = 0; i < 10; ++i) d.PushBack(i);

        Deque<int> sub = d.GetSubContainer(3, 7);

        CHECK(sub.GetSize() == 5, "GetSubContainer: size should be 5");
        CHECK(sub.PopFront() == 3, "GetSubContainer: first");
        CHECK(sub.PopFront() == 4, "GetSubContainer: second");
        CHECK(sub.PopFront() == 5, "GetSubContainer: third");
        CHECK(sub.PopFront() == 6, "GetSubContainer: fourth");
        CHECK(sub.PopFront() == 7, "GetSubContainer: fifth");
        CHECK(d.GetSize() == 10, "GetSubContainer: original unchanged");
        TEST_OK("GetSubContainer");
    }

    // ----------------------------------------------------------------------
    // Тест 16: FindSubsequence
    // ----------------------------------------------------------------------
    {
        Deque<int> d;
        for (int i = 1; i <= 5; ++i) d.PushBack(i);

        Deque<int> pattern;
        pattern.PushBack(2);
        pattern.PushBack(3);
        pattern.PushBack(4);

        int index = d.FindSubsequence(pattern);
        CHECK(index == 1, "FindSubsequence: [2,3,4] at index 1");

        pattern = Deque<int>();
        pattern.PushBack(1);
        pattern.PushBack(2);
        index = d.FindSubsequence(pattern);
        CHECK(index == 0, "FindSubsequence: [1,2] at index 0");

        pattern = Deque<int>();
        pattern.PushBack(5);
        index = d.FindSubsequence(pattern);
        CHECK(index == 4, "FindSubsequence: [5] at index 4");

        pattern = Deque<int>();
        pattern.PushBack(6);
        index = d.FindSubsequence(pattern);
        CHECK(index == -1, "FindSubsequence: [6] not found");

        pattern = Deque<int>();
        index = d.FindSubsequence(pattern);
        CHECK(index == 0, "FindSubsequence: empty pattern");
        TEST_OK("FindSubsequence");
    }

    // ----------------------------------------------------------------------
    // Тест 17: Split
    // ----------------------------------------------------------------------
    {
        Deque<int> d;
        d.PushBack(1);
        d.PushBack(2);
        d.PushBack(3);
        d.PushBack(4);
        d.PushBack(5);

        std::pair<Deque<int>, Deque<int>> result = d.Split(lessThan3);
        Deque<int> less = result.first;
        Deque<int> greaterOrEqual = result.second;

        CHECK(less.GetSize() == 2, "Split: first deque size = 2");
        CHECK(less.PopFront() == 1, "Split: first deque element 1");
        CHECK(less.PopFront() == 2, "Split: first deque element 2");

        CHECK(greaterOrEqual.GetSize() == 3, "Split: second deque size = 3");
        CHECK(greaterOrEqual.PopFront() == 3, "Split: second deque element 3");
        CHECK(greaterOrEqual.PopFront() == 4, "Split: second deque element 4");
        CHECK(greaterOrEqual.PopFront() == 5, "Split: second deque element 5");

        CHECK(d.GetSize() == 5, "Split: original unchanged");
        TEST_OK("Split");
    }

    // ----------------------------------------------------------------------
    // Тест 18: FIFO порядок с двух сторон
    // ----------------------------------------------------------------------
    {
        Deque<int> d;
        d.PushBack(1);
        d.PushBack(2);
        d.PushFront(0);
        d.PushFront(-1);

        CHECK(d.PopFront() == -1, "Mixed: first pop -1");
        CHECK(d.PopFront() == 0, "Mixed: second pop 0");
        CHECK(d.PopFront() == 1, "Mixed: third pop 1");
        CHECK(d.PopFront() == 2, "Mixed: fourth pop 2");
        TEST_OK("Mixed operations from both ends");
    }

    // ----------------------------------------------------------------------
    // Тест 19: Цепочка вызовов
    // ----------------------------------------------------------------------
    {
        Deque<int> d;
        for (int i = 1; i <= 10; ++i) d.PushBack(i);

        Deque<int> result = d.Where(isEven).Map(square);

        CHECK(result.GetSize() == 5, "Chain: size = 5");
        CHECK(result.PopFront() == 4, "Chain: 2^2 = 4");
        CHECK(result.PopFront() == 16, "Chain: 4^2 = 16");
        CHECK(result.PopFront() == 36, "Chain: 6^2 = 36");
        CHECK(result.PopFront() == 64, "Chain: 8^2 = 64");
        CHECK(result.PopFront() == 100, "Chain: 10^2 = 100");
        CHECK(d.GetSize() == 10, "Chain: original unchanged");
        TEST_OK("Method chaining");
    }

    // ----------------------------------------------------------------------
    // Тест 20: Разные типы (double)
    // ----------------------------------------------------------------------
    {
        Deque<double> d;
        d.PushBack(1.5);
        d.PushBack(2.5);
        d.PushBack(3.5);

        Deque<double> doubled = d.Map([](const double& x) { return x * 2; });

        CHECK(doubled.PopFront() == 3.0, "Double: 1.5*2 = 3.0");
        CHECK(doubled.PopFront() == 5.0, "Double: 2.5*2 = 5.0");
        CHECK(doubled.PopFront() == 7.0, "Double: 3.5*2 = 7.0");
        TEST_OK("Different types (double)");
    }

    std::cout << std::endl << "=== Deque TESTS PASSED ===" << std::endl;
    return 0;
}

int main() {
    return main_Deque();
}