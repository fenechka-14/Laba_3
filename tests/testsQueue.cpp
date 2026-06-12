#include "Queue.h"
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

// Вспомогательные функции с const T&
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

int main_Queue() {
    // ----------------------------------------------------------------------
    // Тест 1: Конструктор по умолчанию
    // ----------------------------------------------------------------------
    {
        Queue<int> q;
        CHECK(q.GetSize() == 0, "Default constructor: size should be 0");
        CHECK(q.IsEmpty() == true, "Default constructor: queue should be empty");
        TEST_OK("Default constructor");
    }

    // ----------------------------------------------------------------------
    // Тест 2: Enqueue и GetSize
    // ----------------------------------------------------------------------
    {
        Queue<int> q;
        q.Enqueue(10);
        CHECK(q.GetSize() == 1, "Enqueue: size should be 1");
        CHECK(q.IsEmpty() == false, "Enqueue: queue should not be empty");

        q.Enqueue(20);
        q.Enqueue(30);
        CHECK(q.GetSize() == 3, "Enqueue: size should be 3");
        TEST_OK("Enqueue");
    }

    // ----------------------------------------------------------------------
    // Тест 3: Dequeue
    // ----------------------------------------------------------------------
    {
        Queue<int> q;
        q.Enqueue(10);
        q.Enqueue(20);
        q.Enqueue(30);

        int first = q.Dequeue();
        CHECK(first == 10, "Dequeue: first element should be 10");
        CHECK(q.GetSize() == 2, "Dequeue: size should be 2");

        int second = q.Dequeue();
        CHECK(second == 20, "Dequeue: second element should be 20");
        CHECK(q.GetSize() == 1, "Dequeue: size should be 1");

        int third = q.Dequeue();
        CHECK(third == 30, "Dequeue: third element should be 30");
        CHECK(q.IsEmpty() == true, "Dequeue: queue should be empty");
        TEST_OK("Dequeue");
    }

    // ----------------------------------------------------------------------
    // Тест 4: Dequeue на пустой очереди
    // ----------------------------------------------------------------------
    {
        Queue<int> q;
        CHECK_THROWS(q.Dequeue(), "Dequeue on empty queue");
        TEST_OK("Dequeue on empty queue throws exception");
    }

    // ----------------------------------------------------------------------
    // Тест 5: Peek
    // ----------------------------------------------------------------------
    {
        Queue<int> q;
        q.Enqueue(42);
        q.Enqueue(100);

        CHECK(q.Peek() == 42, "Peek: should return first element");
        CHECK(q.GetSize() == 2, "Peek: should not remove element");
        TEST_OK("Peek");
    }

    // ----------------------------------------------------------------------
    // Тест 6: Peek на пустой очереди
    // ----------------------------------------------------------------------
    {
        Queue<int> q;
        CHECK_THROWS(q.Peek(), "Peek on empty queue");
        TEST_OK("Peek on empty queue throws exception");
    }

    // ----------------------------------------------------------------------
    // Тест 7: Конструктор копирования
    // ----------------------------------------------------------------------
    {
        Queue<int> q1;
        q1.Enqueue(1);
        q1.Enqueue(2);
        q1.Enqueue(3);

        Queue<int> q2(q1);

        CHECK(q2.GetSize() == 3, "Copy constructor: size should match");
        CHECK(q2.Dequeue() == 1, "Copy constructor: first element");
        CHECK(q2.Dequeue() == 2, "Copy constructor: second element");
        CHECK(q2.Dequeue() == 3, "Copy constructor: third element");
        CHECK(q1.GetSize() == 3, "Copy constructor: original unchanged");
        TEST_OK("Copy constructor");
    }

    // ----------------------------------------------------------------------
    // Тест 8: Оператор присваивания
    // ----------------------------------------------------------------------
    {
        Queue<int> q1;
        q1.Enqueue(1);
        q1.Enqueue(2);

        Queue<int> q2;
        q2.Enqueue(99);

        q2 = q1;

        CHECK(q2.GetSize() == 2, "Assignment: size should match");
        CHECK(q2.Dequeue() == 1, "Assignment: first element");
        CHECK(q2.Dequeue() == 2, "Assignment: second element");
        CHECK(q1.GetSize() == 2, "Assignment: original unchanged");
        TEST_OK("Assignment operator");
    }

    // ----------------------------------------------------------------------
    // Тест 9: Map
    // ----------------------------------------------------------------------
    {
        Queue<int> q;
        q.Enqueue(1);
        q.Enqueue(2);
        q.Enqueue(3);

        Queue<int> squared = q.Map(square);

        CHECK(squared.GetSize() == 3, "Map: size should match");
        CHECK(squared.Dequeue() == 1, "Map: 1^2 = 1");
        CHECK(squared.Dequeue() == 4, "Map: 2^2 = 4");
        CHECK(squared.Dequeue() == 9, "Map: 3^2 = 9");
        CHECK(q.GetSize() == 3, "Map: original unchanged");
        TEST_OK("Map");
    }

    // ----------------------------------------------------------------------
    // Тест 10: Map со строками
    // ----------------------------------------------------------------------
    {
        Queue<std::string> q;
        q.Enqueue("hello");
        q.Enqueue("world");

        Queue<std::string> excited = q.Map(addExclamation);

        CHECK(excited.Dequeue() == "hello!", "Map strings: hello!");
        CHECK(excited.Dequeue() == "world!", "Map strings: world!");
        TEST_OK("Map with strings");
    }

    // ----------------------------------------------------------------------
    // Тест 11: Where
    // ----------------------------------------------------------------------
    {
        Queue<int> q;
        for (int i = 1; i <= 5; ++i) q.Enqueue(i);

        Queue<int> evens = q.Where(isEven);

        CHECK(evens.GetSize() == 2, "Where: should filter to 2 elements");
        CHECK(evens.Dequeue() == 2, "Where: first even is 2");
        CHECK(evens.Dequeue() == 4, "Where: second even is 4");
        CHECK(q.GetSize() == 5, "Where: original unchanged");
        TEST_OK("Where");
    }

    // ----------------------------------------------------------------------
    // Тест 12: Where с пустым результатом
    // ----------------------------------------------------------------------
    {
        Queue<int> q;
        q.Enqueue(-1);
        q.Enqueue(-2);
        q.Enqueue(-3);

        Queue<int> positives = q.Where(isPositive);

        CHECK(positives.IsEmpty() == true, "Where empty: result should be empty");
        TEST_OK("Where with empty result");
    }

    // ----------------------------------------------------------------------
    // Тест 13: Where со строками
    // ----------------------------------------------------------------------
    {
        Queue<std::string> q;
        q.Enqueue("hi");
        q.Enqueue("hello");
        q.Enqueue("hey");
        q.Enqueue("greetings");

        Queue<std::string> longStrings = q.Where(lengthGreaterThan3);

        CHECK(longStrings.GetSize() == 2, "Where strings: size should be 2");
        CHECK(longStrings.Dequeue() == "hello", "Where strings: first");
        CHECK(longStrings.Dequeue() == "greetings", "Where strings: second");
        TEST_OK("Where with strings");
    }

    // ----------------------------------------------------------------------
    // Тест 14: Reduce
    // ----------------------------------------------------------------------
    {
        Queue<int> q;
        q.Enqueue(1);
        q.Enqueue(2);
        q.Enqueue(3);
        q.Enqueue(4);

        int result = q.Reduce(sum, 0);
        CHECK(result == 10, "Reduce sum: 1+2+3+4 = 10");

        result = q.Reduce(multiply, 1);
        CHECK(result == 24, "Reduce multiply: 1*2*3*4 = 24");

        result = q.Reduce(maxValue, -100);
        CHECK(result == 4, "Reduce max: max = 4");
        TEST_OK("Reduce");
    }

    // ----------------------------------------------------------------------
    // Тест 15: Reduce со строками
    // ----------------------------------------------------------------------
    {
        Queue<std::string> q;
        q.Enqueue("Hello");
        q.Enqueue(" ");
        q.Enqueue("World");

        std::string result = q.Reduce(concatStrings, std::string(""));
        CHECK(result == "Hello World", "Reduce strings: concatenation");
        TEST_OK("Reduce with strings");
    }

    // ----------------------------------------------------------------------
    // Тест 16: Concat
    // ----------------------------------------------------------------------
    {
        Queue<int> q1;
        q1.Enqueue(1);
        q1.Enqueue(2);

        Queue<int> q2;
        q2.Enqueue(3);
        q2.Enqueue(4);

        Queue<int> result = q1.Concat(q2);

        CHECK(result.GetSize() == 4, "Concat: size should be 4");
        CHECK(result.Dequeue() == 1, "Concat: first");
        CHECK(result.Dequeue() == 2, "Concat: second");
        CHECK(result.Dequeue() == 3, "Concat: third");
        CHECK(result.Dequeue() == 4, "Concat: fourth");
        CHECK(q1.GetSize() == 2, "Concat: q1 unchanged");
        CHECK(q2.GetSize() == 2, "Concat: q2 unchanged");
        TEST_OK("Concat");
    }

    // ----------------------------------------------------------------------
    // Тест 17: GetSubContainer
    // ----------------------------------------------------------------------
    {
        Queue<int> q;
        for (int i = 0; i < 10; ++i) q.Enqueue(i);

        Queue<int> sub = q.GetSubContainer(3, 7);

        CHECK(sub.GetSize() == 5, "GetSubContainer: size should be 5");
        CHECK(sub.Dequeue() == 3, "GetSubContainer: first");
        CHECK(sub.Dequeue() == 4, "GetSubContainer: second");
        CHECK(sub.Dequeue() == 5, "GetSubContainer: third");
        CHECK(sub.Dequeue() == 6, "GetSubContainer: fourth");
        CHECK(sub.Dequeue() == 7, "GetSubContainer: fifth");
        CHECK(q.GetSize() == 10, "GetSubContainer: original unchanged");
        TEST_OK("GetSubContainer");
    }

    // ----------------------------------------------------------------------
    // Тест 18: GetSubContainer с неверными индексами
    // ----------------------------------------------------------------------
    {
        Queue<int> q;
        q.Enqueue(1);
        q.Enqueue(2);
        q.Enqueue(3);

        bool caught = false;
        try {
            q.GetSubContainer(-1, 2);
        } catch (const IndexOutOfRangeException&) {
            caught = true;
        }
        CHECK(caught == true, "GetSubContainer: negative start");

        caught = false;
        try {
            q.GetSubContainer(0, 5);
        } catch (const IndexOutOfRangeException&) {
            caught = true;
        }
        CHECK(caught == true, "GetSubContainer: end out of bounds");

        caught = false;
        try {
            q.GetSubContainer(3, 1);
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
        Queue<int> q;
        for (int i = 1; i <= 5; ++i) q.Enqueue(i);

        Queue<int> pattern;
        pattern.Enqueue(2);
        pattern.Enqueue(3);
        pattern.Enqueue(4);

        int index = q.FindSubsequence(pattern);
        CHECK(index == 1, "FindSubsequence: [2,3,4] at index 1");

        pattern = Queue<int>();
        pattern.Enqueue(1);
        pattern.Enqueue(2);
        index = q.FindSubsequence(pattern);
        CHECK(index == 0, "FindSubsequence: [1,2] at index 0");

        pattern = Queue<int>();
        pattern.Enqueue(5);
        index = q.FindSubsequence(pattern);
        CHECK(index == 4, "FindSubsequence: [5] at index 4");

        pattern = Queue<int>();
        pattern.Enqueue(6);
        index = q.FindSubsequence(pattern);
        CHECK(index == -1, "FindSubsequence: [6] not found");

        pattern = Queue<int>();
        index = q.FindSubsequence(pattern);
        CHECK(index == 0, "FindSubsequence: empty pattern");
        TEST_OK("FindSubsequence");
    }

    // ----------------------------------------------------------------------
    // Тест 20: Split
    // ----------------------------------------------------------------------
    {
        Queue<int> q;
        q.Enqueue(1);
        q.Enqueue(2);
        q.Enqueue(3);
        q.Enqueue(4);
        q.Enqueue(5);

        std::pair<Queue<int>, Queue<int>> result = q.Split(lessThan3);
        Queue<int> less = result.first;
        Queue<int> greaterOrEqual = result.second;

        CHECK(less.GetSize() == 2, "Split: first queue size = 2");
        CHECK(less.Dequeue() == 1, "Split: first queue element 1");
        CHECK(less.Dequeue() == 2, "Split: first queue element 2");

        CHECK(greaterOrEqual.GetSize() == 3, "Split: second queue size = 3");
        CHECK(greaterOrEqual.Dequeue() == 3, "Split: second queue element 3");
        CHECK(greaterOrEqual.Dequeue() == 4, "Split: second queue element 4");
        CHECK(greaterOrEqual.Dequeue() == 5, "Split: second queue element 5");

        CHECK(q.GetSize() == 5, "Split: original unchanged");
        TEST_OK("Split");
    }

    // ----------------------------------------------------------------------
    // Тест 21: Split с пустой очередью
    // ----------------------------------------------------------------------
    {
        Queue<int> q;

        std::pair<Queue<int>, Queue<int>> result = q.Split(lessThan3);
        Queue<int> trueQueue = result.first;
        Queue<int> falseQueue = result.second;

        CHECK(trueQueue.IsEmpty() == true, "Split empty: first queue empty");
        CHECK(falseQueue.IsEmpty() == true, "Split empty: second queue empty");
        TEST_OK("Split on empty queue");
    }

    // ----------------------------------------------------------------------
    // Тест 22: FIFO порядок
    // ----------------------------------------------------------------------
    {
        Queue<int> q;
        q.Enqueue(1);
        q.Enqueue(2);
        q.Enqueue(3);

        CHECK(q.Dequeue() == 1, "FIFO: first");
        CHECK(q.Dequeue() == 2, "FIFO: second");
        CHECK(q.Dequeue() == 3, "FIFO: third");

        q.Enqueue(4);
        q.Enqueue(5);
        CHECK(q.Dequeue() == 4, "FIFO: after new enqueues");
        CHECK(q.Dequeue() == 5, "FIFO: after new enqueues 2");
        TEST_OK("FIFO order");
    }

    // ----------------------------------------------------------------------
    // Тест 23: Цепочка вызовов
    // ----------------------------------------------------------------------
    {
        Queue<int> q;
        for (int i = 1; i <= 10; ++i) q.Enqueue(i);

        Queue<int> result = q.Where(isEven).Map(square);

        CHECK(result.GetSize() == 5, "Chain: size = 5");
        CHECK(result.Dequeue() == 4, "Chain: 2^2 = 4");
        CHECK(result.Dequeue() == 16, "Chain: 4^2 = 16");
        CHECK(result.Dequeue() == 36, "Chain: 6^2 = 36");
        CHECK(result.Dequeue() == 64, "Chain: 8^2 = 64");
        CHECK(result.Dequeue() == 100, "Chain: 10^2 = 100");
        CHECK(q.GetSize() == 10, "Chain: original unchanged");
        TEST_OK("Method chaining");
    }

    // ----------------------------------------------------------------------
    // Тест 24: Разные типы (double)
    // ----------------------------------------------------------------------
    {
        Queue<double> q;
        q.Enqueue(1.5);
        q.Enqueue(2.5);
        q.Enqueue(3.5);

        Queue<double> doubled = q.Map([](const double& x) { return x * 2; });

        CHECK(doubled.Dequeue() == 3.0, "Double: 1.5*2 = 3.0");
        CHECK(doubled.Dequeue() == 5.0, "Double: 2.5*2 = 5.0");
        CHECK(doubled.Dequeue() == 7.0, "Double: 3.5*2 = 7.0");
        TEST_OK("Different types (double)");
    }

    std::cout << std::endl << "=== Queue TESTS PASSED ===" << std::endl;
    return 0;
}

int main() {
    return main_Queue();
}