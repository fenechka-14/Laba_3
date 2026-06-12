#include "../headers/Stack.h"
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

// Вспомогательные функции для тестов
int square(const int& x) { return x * x; }
int addOne(const int& x) { return x + 1; }
bool isEven(const int& x) { return x % 2 == 0; }
bool isPositive(const int& x) { return x > 0; }
bool lessThan3(const int& x) { return x < 3; }
int sum(const int& a, const int& b) { return a + b; }
int multiply(const int& a, const int& b) { return a * b; }
int maxValue(const int& a, const int& b) { return (a > b) ? a : b; }

std::string concatStrings(const std::string& a, const std::string& b) { return a + b; }
std::string addExclamation(const std::string& s) { return s + "!"; }
bool lengthGreaterThan3(const std::string& s) { return s.length() > 3; }

int main_Stack() {
    // ----------------------------------------------------------------------
    // Тест 1: Конструктор по умолчанию
    // ----------------------------------------------------------------------
    {
        Stack<int> s;
        CHECK(s.GetSize() == 0, "Default constructor: size should be 0");
        CHECK(s.IsEmpty() == true, "Default constructor: stack should be empty");
        TEST_OK("Default constructor");
    }

    // ----------------------------------------------------------------------
    // Тест 2: Push и GetSize
    // ----------------------------------------------------------------------
    {
        Stack<int> s;
        s.Push(10);
        CHECK(s.GetSize() == 1, "Push: size should be 1");
        CHECK(s.IsEmpty() == false, "Push: stack should not be empty");

        s.Push(20);
        s.Push(30);
        CHECK(s.GetSize() == 3, "Push: size should be 3");
        TEST_OK("Push");
    }

    // ----------------------------------------------------------------------
    // Тест 3: Pop (LIFO порядок)
    // ----------------------------------------------------------------------
    {
        Stack<int> s;
        s.Push(10);
        s.Push(20);
        s.Push(30);

        int first = s.Pop();
        CHECK(first == 30, "Pop: first should be 30 (last pushed)");
        CHECK(s.GetSize() == 2, "Pop: size should be 2");

        int second = s.Pop();
        CHECK(second == 20, "Pop: second should be 20");
        CHECK(s.GetSize() == 1, "Pop: size should be 1");

        int third = s.Pop();
        CHECK(third == 10, "Pop: third should be 10");
        CHECK(s.IsEmpty() == true, "Pop: stack should be empty");
        TEST_OK("Pop (LIFO order)");
    }

    // ----------------------------------------------------------------------
    // Тест 4: Pop на пустом стеке
    // ----------------------------------------------------------------------
    {
        Stack<int> s;
        CHECK_THROWS(s.Pop(), "Pop on empty stack");
        TEST_OK("Pop on empty stack throws exception");
    }

    // ----------------------------------------------------------------------
    // Тест 5: Top
    // ----------------------------------------------------------------------
    {
        Stack<int> s;
        s.Push(42);
        s.Push(100);

        CHECK(s.Top() == 100, "Top: should return last pushed element");
        CHECK(s.GetSize() == 2, "Top: should not remove element");

        s.Top() = 99;
        CHECK(s.Top() == 99, "Top: should allow modification");
        CHECK(s.GetSize() == 2, "Top: modification should not change size");
        TEST_OK("Top");
    }

    // ----------------------------------------------------------------------
    // Тест 6: Top на пустом стеке
    // ----------------------------------------------------------------------
    {
        Stack<int> s;
        CHECK_THROWS(s.Top(), "Top on empty stack");
        TEST_OK("Top on empty stack throws exception");
    }

    // ----------------------------------------------------------------------
    // Тест 7: Конструктор копирования
    // ----------------------------------------------------------------------
    {
        Stack<int> s1;
        s1.Push(1);
        s1.Push(2);
        s1.Push(3);

        Stack<int> s2(s1);

        CHECK(s2.GetSize() == 3, "Copy constructor: size should match");
        CHECK(s2.Pop() == 3, "Copy constructor: first pop should be 3");
        CHECK(s2.Pop() == 2, "Copy constructor: second pop should be 2");
        CHECK(s2.Pop() == 1, "Copy constructor: third pop should be 1");
        CHECK(s1.GetSize() == 3, "Copy constructor: original unchanged");
        TEST_OK("Copy constructor");
    }

    // ----------------------------------------------------------------------
    // Тест 8: Оператор присваивания
    // ----------------------------------------------------------------------
    {
        Stack<int> s1;
        s1.Push(1);
        s1.Push(2);

        Stack<int> s2;
        s2.Push(99);

        s2 = s1;

        CHECK(s2.GetSize() == 2, "Assignment: size should match");
        CHECK(s2.Pop() == 2, "Assignment: first pop should be 2");
        CHECK(s2.Pop() == 1, "Assignment: second pop should be 1");
        CHECK(s1.GetSize() == 2, "Assignment: original unchanged");
        TEST_OK("Assignment operator");
    }

    // ----------------------------------------------------------------------
    // Тест 9: Map
    // ----------------------------------------------------------------------
    {
        Stack<int> s;
        s.Push(1);
        s.Push(2);
        s.Push(3);

        Stack<int> squared = s.Map(square);

        CHECK(squared.GetSize() == 3, "Map: size should match");
        CHECK(squared.Pop() == 9, "Map: 3^2 = 9");
        CHECK(squared.Pop() == 4, "Map: 2^2 = 4");
        CHECK(squared.Pop() == 1, "Map: 1^2 = 1");
        CHECK(s.GetSize() == 3, "Map: original unchanged");
        TEST_OK("Map");
    }

    // ----------------------------------------------------------------------
    // Тест 10: Map со строками
    // ----------------------------------------------------------------------
    {
        Stack<std::string> s;
        s.Push("hello");
        s.Push("world");

        Stack<std::string> excited = s.Map(addExclamation);

        CHECK(excited.Pop() == "world!", "Map strings: world!");
        CHECK(excited.Pop() == "hello!", "Map strings: hello!");
        TEST_OK("Map with strings");
    }

    // ----------------------------------------------------------------------
    // Тест 11: Where
    // ----------------------------------------------------------------------
    {
        Stack<int> s;
        for (int i = 1; i <= 5; ++i) s.Push(i);

        Stack<int> evens = s.Where(isEven);

        CHECK(evens.GetSize() == 2, "Where: should filter to 2 elements");
        CHECK(evens.Pop() == 4, "Where: even 4");
        CHECK(evens.Pop() == 2, "Where: even 2");
        CHECK(s.GetSize() == 5, "Where: original unchanged");
        TEST_OK("Where");
    }

    // ----------------------------------------------------------------------
    // Тест 12: Where с пустым результатом
    // ----------------------------------------------------------------------
    {
        Stack<int> s;
        s.Push(-1);
        s.Push(-2);
        s.Push(-3);

        Stack<int> positives = s.Where(isPositive);

        CHECK(positives.IsEmpty() == true, "Where empty: result should be empty");
        TEST_OK("Where with empty result");
    }

    // ----------------------------------------------------------------------
    // Тест 13: Where со строками
    // ----------------------------------------------------------------------
    {
        Stack<std::string> s;
        s.Push("hi");
        s.Push("hello");
        s.Push("hey");
        s.Push("greetings");

        Stack<std::string> longStrings = s.Where(lengthGreaterThan3);

        CHECK(longStrings.GetSize() == 2, "Where strings: size should be 2");
        CHECK(longStrings.Pop() == "greetings", "Where strings: greetings");
        CHECK(longStrings.Pop() == "hello", "Where strings: hello");
        TEST_OK("Where with strings");
    }

    // ----------------------------------------------------------------------
    // Тест 14: Reduce
    // ----------------------------------------------------------------------
    {
        Stack<int> s;
        s.Push(1);
        s.Push(2);
        s.Push(3);
        s.Push(4);

        int result = s.Reduce(sum, 0);
        CHECK(result == 10, "Reduce sum: 1+2+3+4 = 10");

        result = s.Reduce(multiply, 1);
        CHECK(result == 24, "Reduce multiply: 1*2*3*4 = 24");

        result = s.Reduce(maxValue, -100);
        CHECK(result == 4, "Reduce max: max = 4");
        TEST_OK("Reduce");
    }

    // ----------------------------------------------------------------------
    // Тест 15: Reduce со строками
    // ----------------------------------------------------------------------
    {
        Stack<std::string> s;
        s.Push("Hello");
        s.Push(" ");
        s.Push("World");

        std::string result = s.Reduce(concatStrings, std::string(""));
        CHECK(result == "Hello World", "Reduce strings: concatenation");
        TEST_OK("Reduce with strings");
    }

    // ----------------------------------------------------------------------
    // Тест 16: Concat
    // ----------------------------------------------------------------------
    {
        Stack<int> s1;
        s1.Push(1);
        s1.Push(2);

        Stack<int> s2;
        s2.Push(3);
        s2.Push(4);

        Stack<int> result = s1.Concat(s2);

        CHECK(result.GetSize() == 4, "Concat: size should be 4");
        CHECK(result.Pop() == 4, "Concat: 4");
        CHECK(result.Pop() == 3, "Concat: 3");
        CHECK(result.Pop() == 2, "Concat: 2");
        CHECK(result.Pop() == 1, "Concat: 1");
        CHECK(s1.GetSize() == 2, "Concat: s1 unchanged");
        CHECK(s2.GetSize() == 2, "Concat: s2 unchanged");
        TEST_OK("Concat");
    }

    // ----------------------------------------------------------------------
    // Тест 17: GetSubContainer
    // ----------------------------------------------------------------------
    {
        Stack<int> s;
        for (int i = 0; i < 10; ++i) s.Push(i);

        Stack<int> sub = s.GetSubContainer(3, 7);

        CHECK(sub.GetSize() == 5, "GetSubContainer: size should be 5");
        CHECK(sub.Pop() == 7, "GetSubContainer: 7");
        CHECK(sub.Pop() == 6, "GetSubContainer: 6");
        CHECK(sub.Pop() == 5, "GetSubContainer: 5");
        CHECK(sub.Pop() == 4, "GetSubContainer: 4");
        CHECK(sub.Pop() == 3, "GetSubContainer: 3");
        CHECK(s.GetSize() == 10, "GetSubContainer: original unchanged");
        TEST_OK("GetSubContainer");
    }

    // ----------------------------------------------------------------------
    // Тест 18: GetSubContainer с неверными индексами
    // ----------------------------------------------------------------------
    {
        Stack<int> s;
        s.Push(1);
        s.Push(2);
        s.Push(3);

        bool caught = false;
        try {
            s.GetSubContainer(-1, 2);
        } catch (const IndexOutOfRangeException&) {
            caught = true;
        }
        CHECK(caught == true, "GetSubContainer: negative start");

        caught = false;
        try {
            s.GetSubContainer(0, 5);
        } catch (const IndexOutOfRangeException&) {
            caught = true;
        }
        CHECK(caught == true, "GetSubContainer: end out of bounds");

        caught = false;
        try {
            s.GetSubContainer(3, 1);
        } catch (const IndexOutOfRangeException&) {
            caught = true;
        }
        CHECK(caught == true, "GetSubContainer: start > end");
        TEST_OK("GetSubContainer error handling");
    }

    // ----------------------------------------------------------------------
    // Тест 19: FindSubsequence
    // ----------------------------------------------------------------------
    {
        Stack<int> s;
        for (int i = 1; i <= 5; ++i) s.Push(i);

        Stack<int> pattern;
        pattern.Push(2);
        pattern.Push(3);
        pattern.Push(4);

        int index = s.FindSubsequence(pattern);
        CHECK(index == 1, "FindSubsequence: [2,3,4] at index 1");

        pattern = Stack<int>();
        pattern.Push(1);
        pattern.Push(2);
        index = s.FindSubsequence(pattern);
        CHECK(index == 0, "FindSubsequence: [1,2] at index 0");

        pattern = Stack<int>();
        pattern.Push(5);
        index = s.FindSubsequence(pattern);
        CHECK(index == 4, "FindSubsequence: [5] at index 4");

        pattern = Stack<int>();
        pattern.Push(6);
        index = s.FindSubsequence(pattern);
        CHECK(index == -1, "FindSubsequence: [6] not found");

        pattern = Stack<int>();
        index = s.FindSubsequence(pattern);
        CHECK(index == 0, "FindSubsequence: empty pattern");
        TEST_OK("FindSubsequence");
    }

    // ----------------------------------------------------------------------
    // Тест 20: Split
    // ----------------------------------------------------------------------
    {
        Stack<int> s;
        s.Push(1);
        s.Push(2);
        s.Push(3);
        s.Push(4);
        s.Push(5);

        std::pair<Stack<int>, Stack<int>> result = s.Split(lessThan3);
        Stack<int> less = result.first;
        Stack<int> greaterOrEqual = result.second;

        CHECK(less.GetSize() == 2, "Split: first stack size = 2");
        CHECK(less.Pop() == 2, "Split: first stack 2");
        CHECK(less.Pop() == 1, "Split: first stack 1");

        CHECK(greaterOrEqual.GetSize() == 3, "Split: second stack size = 3");
        CHECK(greaterOrEqual.Pop() == 5, "Split: second stack 5");
        CHECK(greaterOrEqual.Pop() == 4, "Split: second stack 4");
        CHECK(greaterOrEqual.Pop() == 3, "Split: second stack 3");

        CHECK(s.GetSize() == 5, "Split: original unchanged");
        TEST_OK("Split");
    }

    // ----------------------------------------------------------------------
    // Тест 21: Split с пустым стеком
    // ----------------------------------------------------------------------
    {
        Stack<int> s;

        std::pair<Stack<int>, Stack<int>> result = s.Split(lessThan3);
        Stack<int> trueStack = result.first;
        Stack<int> falseStack = result.second;

        CHECK(trueStack.IsEmpty() == true, "Split empty: first stack empty");
        CHECK(falseStack.IsEmpty() == true, "Split empty: second stack empty");
        TEST_OK("Split on empty stack");
    }

    // ----------------------------------------------------------------------
    // Тест 22: LIFO порядок (интеграционный)
    // ----------------------------------------------------------------------
    {
        Stack<int> s;
        s.Push(1);
        s.Push(2);
        s.Push(3);

        CHECK(s.Pop() == 3, "LIFO: first pop = 3");
        CHECK(s.Pop() == 2, "LIFO: second pop = 2");
        CHECK(s.Pop() == 1, "LIFO: third pop = 1");

        s.Push(4);
        s.Push(5);
        CHECK(s.Pop() == 5, "LIFO: after new pushes = 5");
        CHECK(s.Pop() == 4, "LIFO: after new pushes = 4");
        TEST_OK("LIFO order");
    }

    // ----------------------------------------------------------------------
    // Тест 23: Цепочка вызовов
    // ----------------------------------------------------------------------
    {
        Stack<int> s;
        for (int i = 1; i <= 10; ++i) s.Push(i);

        Stack<int> result = s.Where(isEven).Map(square);

        CHECK(result.GetSize() == 5, "Chain: size = 5");
        CHECK(result.Pop() == 100, "Chain: 10^2 = 100");
        CHECK(result.Pop() == 64, "Chain: 8^2 = 64");
        CHECK(result.Pop() == 36, "Chain: 6^2 = 36");
        CHECK(result.Pop() == 16, "Chain: 4^2 = 16");
        CHECK(result.Pop() == 4, "Chain: 2^2 = 4");
        CHECK(s.GetSize() == 10, "Chain: original unchanged");
        TEST_OK("Method chaining");
    }

    // ----------------------------------------------------------------------
    // Тест 24: Разные типы (double)
    // ----------------------------------------------------------------------
    {
        Stack<double> s;
        s.Push(1.5);
        s.Push(2.5);
        s.Push(3.5);

        Stack<double> doubled = s.Map([](const double& x) { return x * 2; });

        CHECK(doubled.Pop() == 7.0, "Double: 3.5*2 = 7.0");
        CHECK(doubled.Pop() == 5.0, "Double: 2.5*2 = 5.0");
        CHECK(doubled.Pop() == 3.0, "Double: 1.5*2 = 3.0");
        TEST_OK("Different types (double)");
    }

    std::cout << std::endl << "=== Stack TESTS PASSED ===" << std::endl;
    return 0;
}

int main() {
    return main_Stack();
}