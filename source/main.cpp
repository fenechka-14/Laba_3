// source/main.cpp
#include <iostream>
#include <string>
#include <limits>

#include "../headers/Queue.h"
#include "../headers/Stack.h"
#include "../headers/Deque.h"
#include "../headers/Vector.h"

// ========== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ==========

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Функции для Map/Where/Reduce
int multiplyBy2(const int& x) { return x * 2; }
bool isEven(const int& x) { return x % 2 == 0; }
int sumFunc(const int& a, const int& b) { return a + b; }
bool lessThan3(const int& x) { return x < 3; }

// ========== ПЕЧАТЬ КОНТЕЙНЕРОВ ==========

void printQueue(const Queue<int>& q) {
    std::cout << "[";
    Queue<int> temp = q;
    int size = temp.GetSize();
    for (int i = 0; i < size; ++i) {
        std::cout << temp.Peek();
        temp.Dequeue();
        if (i < size - 1) std::cout << ", ";
    }
    std::cout << "]";
}

void printStack(const Stack<int>& s) {
    std::cout << "[";
    Stack<int> temp = s;
    int size = temp.GetSize();
    int* arr = new int[size];
    for (int i = size - 1; i >= 0; --i) {
        arr[i] = temp.Pop();
    }
    for (int i = 0; i < size; ++i) {
        std::cout << arr[i];
        if (i < size - 1) std::cout << ", ";
    }
    delete[] arr;
    std::cout << "]";
}

void printDeque(const Deque<int>& d) {
    std::cout << "[";
    Deque<int> temp = d;
    int size = temp.GetSize();
    for (int i = 0; i < size; ++i) {
        std::cout << temp.PopFront();
        if (i < size - 1) std::cout << ", ";
    }
    std::cout << "]";
}

void printVector(const Vector<int>& v) {
    std::cout << "[";
    int size = v.GetSize();
    for (int i = 0; i < size; ++i) {
        std::cout << v.Get(i);
        if (i < size - 1) std::cout << ", ";
    }
    std::cout << "]";
}

// ========== МЕНЮ ==========

void printMainMenu() {
    std::cout << "\n========================================\n";
    std::cout << "     ЛАБОРАТОРНАЯ РАБОТА №3\n";
    std::cout << "========================================\n";
    std::cout << "  1. Очередь (Queue)\n";
    std::cout << "  2. Стек (Stack)\n";
    std::cout << "  3. Дек (Deque)\n";
    std::cout << "  4. Вектор (Vector)\n";
    std::cout << "  0. Выход\n";
    std::cout << "========================================\n";
    std::cout << "Выберите: ";
}

void printQueueMenu() {
    std::cout << "\n-------------- ОЧЕРЕДЬ --------------\n";
    std::cout << "  1. Enqueue (добавить в конец)\n";
    std::cout << "  2. Dequeue (удалить из начала)\n";
    std::cout << "  3. Peek (посмотреть начало)\n";
    std::cout << "  4. GetSize (размер)\n";
    std::cout << "  5. IsEmpty (проверка)\n";
    std::cout << "  6. Вывести очередь\n";
    std::cout << "  7. Map (умножить на 2)\n";
    std::cout << "  8. Where (оставить чётные)\n";
    std::cout << "  9. Reduce (сумма элементов)\n";
    std::cout << " 10. Concat (сцепить с другой очередью)\n";
    std::cout << " 11. Split (разделить по <3)\n";
    std::cout << " 12. FindSubsequence (найти подпоследовательность)\n";
    std::cout << "  0. Назад\n";
    std::cout << "------------------------------------\n";
    std::cout << "Выберите: ";
}

void printStackMenu() {
    std::cout << "\n--------------- СТЕК ---------------\n";
    std::cout << "  1. Push (добавить на вершину)\n";
    std::cout << "  2. Pop (удалить с вершины)\n";
    std::cout << "  3. Top (посмотреть вершину)\n";
    std::cout << "  4. GetSize (размер)\n";
    std::cout << "  5. IsEmpty (проверка)\n";
    std::cout << "  6. Вывести стек\n";
    std::cout << "  7. Map (умножить на 2)\n";
    std::cout << "  8. Where (оставить чётные)\n";
    std::cout << "  9. Reduce (сумма элементов)\n";
    std::cout << " 10. Concat (сцепить с другим стеком)\n";
    std::cout << " 11. Split (разделить по <3)\n";
    std::cout << " 12. FindSubsequence (найти подпоследовательность)\n";
    std::cout << "  0. Назад\n";
    std::cout << "------------------------------------\n";
    std::cout << "Выберите: ";
}

void printDequeMenu() {
    std::cout << "\n--------------- ДЕК ----------------\n";
    std::cout << "  1. PushFront (добавить в начало)\n";
    std::cout << "  2. PushBack (добавить в конец)\n";
    std::cout << "  3. PopFront (удалить из начала)\n";
    std::cout << "  4. PopBack (удалить из конца)\n";
    std::cout << "  5. Front (посмотреть начало)\n";
    std::cout << "  6. Back (посмотреть конец)\n";
    std::cout << "  7. GetSize (размер)\n";
    std::cout << "  8. IsEmpty (проверка)\n";
    std::cout << "  9. Вывести дек\n";
    std::cout << " 10. Map (умножить на 2)\n";
    std::cout << " 11. Where (оставить чётные)\n";
    std::cout << " 12. Reduce (сумма элементов)\n";
    std::cout << " 13. Concat (сцепить с другим деком)\n";
    std::cout << " 14. Split (разделить по <3)\n";
    std::cout << " 15. FindSubsequence (найти подпоследовательность)\n";
    std::cout << "  0. Назад\n";
    std::cout << "------------------------------------\n";
    std::cout << "Выберите: ";
}

void printVectorMenu() {
    std::cout << "\n-------------- ВЕКТОР --------------\n";
    std::cout << "  1. Get (получить элемент по индексу)\n";
    std::cout << "  2. GetSize (размер)\n";
    std::cout << "  3. Вывести вектор\n";
    std::cout << "  4. Add (сложение с другим вектором)\n";
    std::cout << "  5. Multiply (умножение на скаляр)\n";
    std::cout << "  6. Dot (скалярное произведение)\n";
    std::cout << "  7. Norm (евклидова норма)\n";
    std::cout << "  8. Ввести новый вектор\n";
    std::cout << "  0. Назад\n";
    std::cout << "------------------------------------\n";
    std::cout << "Выберите: ";
}

// ========== UI ОЧЕРЕДИ ==========

void runQueueUI() {
    Queue<int> q;
    int choice, val, n;

    while (true) {
        printQueueMenu();
        std::cin >> choice;

        switch (choice) {
            case 1:
                std::cout << "Введите число: ";
                std::cin >> val;
                q.Enqueue(val);
                std::cout << "Добавлено: " << val << std::endl;
                break;

            case 2:
                try {
                    std::cout << "Удалено: " << q.Dequeue() << std::endl;
                } catch (const EmptyStructerException&) {
                    std::cout << "Ошибка: очередь пуста!" << std::endl;
                }
                break;

            case 3:
                try {
                    std::cout << "Первый элемент: " << q.Peek() << std::endl;
                } catch (const EmptyStructerException&) {
                    std::cout << "Ошибка: очередь пуста!" << std::endl;
                }
                break;

            case 4:
                std::cout << "Размер: " << q.GetSize() << std::endl;
                break;

            case 5:
                std::cout << (q.IsEmpty() ? "Очередь пуста" : "Очередь не пуста") << std::endl;
                break;

            case 6:
                std::cout << "Очередь: ";
                printQueue(q);
                std::cout << std::endl;
                break;

            case 7: {
                Queue<int> result = q.Map(multiplyBy2);
                std::cout << "Map (x*2): ";
                printQueue(result);
                std::cout << std::endl;
                break;
            }

            case 8: {
                Queue<int> result = q.Where(isEven);
                std::cout << "Where (чётные): ";
                printQueue(result);
                std::cout << std::endl;
                break;
            }

            case 9: {
                int sum = q.Reduce(sumFunc, 0);
                std::cout << "Сумма элементов: " << sum << std::endl;
                break;
            }

            case 10: {
                Queue<int> q2;
                std::cout << "Сколько элементов добавить во вторую очередь? ";
                std::cin >> n;
                for (int i = 0; i < n; ++i) {
                    std::cout << "  Элемент " << i + 1 << ": ";
                    std::cin >> val;
                    q2.Enqueue(val);
                }
                Queue<int> result = q.Concat(q2);
                std::cout << "Concat: ";
                printQueue(result);
                std::cout << std::endl;
                break;
            }

            case 11: {
                auto [less, greater] = q.Split(lessThan3);
                std::cout << "Элементы < 3: ";
                printQueue(less);
                std::cout << std::endl;
                std::cout << "Элементы >= 3: ";
                printQueue(greater);
                std::cout << std::endl;
                break;
            }

            case 12: {
                Queue<int> pattern;
                std::cout << "Сколько элементов в подпоследовательности? ";
                std::cin >> n;
                for (int i = 0; i < n; ++i) {
                    std::cout << "  Элемент " << i + 1 << ": ";
                    std::cin >> val;
                    pattern.Enqueue(val);
                }
                int index = q.FindSubsequence(pattern);
                if (index != -1) {
                    std::cout << "Подпоследовательность найдена на индексе: " << index << std::endl;
                } else {
                    std::cout << "Подпоследовательность не найдена" << std::endl;
                }
                break;
            }

            case 0:
                return;

            default:
                std::cout << "Неверный выбор!" << std::endl;
                clearInput();
        }
    }
}

// ========== UI СТЕКА ==========

void runStackUI() {
    Stack<int> s;
    int choice, val, n;

    while (true) {
        printStackMenu();
        std::cin >> choice;

        switch (choice) {
            case 1:
                std::cout << "Введите число: ";
                std::cin >> val;
                s.Push(val);
                std::cout << "Добавлено: " << val << std::endl;
                break;

            case 2:
                try {
                    std::cout << "Удалено: " << s.Pop() << std::endl;
                } catch (const EmptyStructerException&) {
                    std::cout << "Ошибка: стек пуст!" << std::endl;
                }
                break;

            case 3:
                try {
                    std::cout << "Вершина стека: " << s.Top() << std::endl;
                } catch (const EmptyStructerException&) {
                    std::cout << "Ошибка: стек пуст!" << std::endl;
                }
                break;

            case 4:
                std::cout << "Размер: " << s.GetSize() << std::endl;
                break;

            case 5:
                std::cout << (s.IsEmpty() ? "Стек пуст" : "Стек не пуст") << std::endl;
                break;

            case 6:
                std::cout << "Стек: ";
                printStack(s);
                std::cout << std::endl;
                break;

            case 7: {
                Stack<int> result = s.Map(multiplyBy2);
                std::cout << "Map (x*2): ";
                printStack(result);
                std::cout << std::endl;
                break;
            }

            case 8: {
                Stack<int> result = s.Where(isEven);
                std::cout << "Where (чётные): ";
                printStack(result);
                std::cout << std::endl;
                break;
            }

            case 9: {
                int sum = s.Reduce(sumFunc, 0);
                std::cout << "Сумма элементов: " << sum << std::endl;
                break;
            }

            case 10: {
                Stack<int> s2;
                std::cout << "Сколько элементов добавить во второй стек? ";
                std::cin >> n;
                for (int i = 0; i < n; ++i) {
                    std::cout << "  Элемент " << i + 1 << ": ";
                    std::cin >> val;
                    s2.Push(val);
                }
                Stack<int> result = s.Concat(s2);
                std::cout << "Concat: ";
                printStack(result);
                std::cout << std::endl;
                break;
            }

            case 11: {
                auto [less, greater] = s.Split(lessThan3);
                std::cout << "Элементы < 3: ";
                printStack(less);
                std::cout << std::endl;
                std::cout << "Элементы >= 3: ";
                printStack(greater);
                std::cout << std::endl;
                break;
            }

            case 12: {
                Stack<int> pattern;
                std::cout << "Сколько элементов в подпоследовательности? ";
                std::cin >> n;
                for (int i = 0; i < n; ++i) {
                    std::cout << "  Элемент " << i + 1 << ": ";
                    std::cin >> val;
                    pattern.Push(val);
                }
                int index = s.FindSubsequence(pattern);
                if (index != -1) {
                    std::cout << "Подпоследовательность найдена на индексе: " << index << std::endl;
                } else {
                    std::cout << "Подпоследовательность не найдена" << std::endl;
                }
                break;
            }

            case 0:
                return;

            default:
                std::cout << "Неверный выбор!" << std::endl;
                clearInput();
        }
    }
}

// ========== UI ДЕКА ==========

void runDequeUI() {
    Deque<int> d;
    int choice, val, n;

    while (true) {
        printDequeMenu();
        std::cin >> choice;

        switch (choice) {
            case 1:
                std::cout << "Введите число: ";
                std::cin >> val;
                d.PushFront(val);
                std::cout << "Добавлено в начало: " << val << std::endl;
                break;

            case 2:
                std::cout << "Введите число: ";
                std::cin >> val;
                d.PushBack(val);
                std::cout << "Добавлено в конец: " << val << std::endl;
                break;

            case 3:
                try {
                    std::cout << "Удалено из начала: " << d.PopFront() << std::endl;
                } catch (const EmptyStructerException&) {
                    std::cout << "Ошибка: дек пуст!" << std::endl;
                }
                break;

            case 4:
                try {
                    std::cout << "Удалено из конца: " << d.PopBack() << std::endl;
                } catch (const EmptyStructerException&) {
                    std::cout << "Ошибка: дек пуст!" << std::endl;
                }
                break;

            case 5:
                try {
                    std::cout << "Первый элемент: " << d.Front() << std::endl;
                } catch (const EmptyStructerException&) {
                    std::cout << "Ошибка: дек пуст!" << std::endl;
                }
                break;

            case 6:
                try {
                    std::cout << "Последний элемент: " << d.Back() << std::endl;
                } catch (const EmptyStructerException&) {
                    std::cout << "Ошибка: дек пуст!" << std::endl;
                }
                break;

            case 7:
                std::cout << "Размер: " << d.GetSize() << std::endl;
                break;

            case 8:
                std::cout << (d.IsEmpty() ? "Дек пуст" : "Дек не пуст") << std::endl;
                break;

            case 9:
                std::cout << "Дек: ";
                printDeque(d);
                std::cout << std::endl;
                break;

            case 10: {
                Deque<int> result = d.Map(multiplyBy2);
                std::cout << "Map (x*2): ";
                printDeque(result);
                std::cout << std::endl;
                break;
            }

            case 11: {
                Deque<int> result = d.Where(isEven);
                std::cout << "Where (чётные): ";
                printDeque(result);
                std::cout << std::endl;
                break;
            }

            case 12: {
                int sum = d.Reduce(sumFunc, 0);
                std::cout << "Сумма элементов: " << sum << std::endl;
                break;
            }

            case 13: {
                Deque<int> d2;
                std::cout << "Сколько элементов добавить во второй дек? ";
                std::cin >> n;
                for (int i = 0; i < n; ++i) {
                    std::cout << "  Элемент " << i + 1 << ": ";
                    std::cin >> val;
                    d2.PushBack(val);
                }
                Deque<int> result = d.Concat(d2);
                std::cout << "Concat: ";
                printDeque(result);
                std::cout << std::endl;
                break;
            }

            case 14: {
                auto [less, greater] = d.Split(lessThan3);
                std::cout << "Элементы < 3: ";
                printDeque(less);
                std::cout << std::endl;
                std::cout << "Элементы >= 3: ";
                printDeque(greater);
                std::cout << std::endl;
                break;
            }

            case 15: {
                Deque<int> pattern;
                std::cout << "Сколько элементов в подпоследовательности? ";
                std::cin >> n;
                for (int i = 0; i < n; ++i) {
                    std::cout << "  Элемент " << i + 1 << ": ";
                    std::cin >> val;
                    pattern.PushBack(val);
                }
                int index = d.FindSubsequence(pattern);
                if (index != -1) {
                    std::cout << "Подпоследовательность найдена на индексе: " << index << std::endl;
                } else {
                    std::cout << "Подпоследовательность не найдена" << std::endl;
                }
                break;
            }

            case 0:
                return;

            default:
                std::cout << "Неверный выбор!" << std::endl;
                clearInput();
        }
    }
}

// ========== UI ВЕКТОРА ==========

void runVectorUI() {
    int choice, index, scalar, size;

    std::cout << "\n=== СОЗДАНИЕ ВЕКТОРА ===\n";
    std::cout << "Введите размер вектора: ";
    std::cin >> size;

    int* arr = new int[size];
    for (int i = 0; i < size; ++i) {
        std::cout << "  v[" << i << "] = ";
        std::cin >> arr[i];
    }
    Vector<int> v(arr, size);
    delete[] arr;

    std::cout << "\nВектор создан: ";
    printVector(v);
    std::cout << std::endl;

    while (true) {
        printVectorMenu();
        std::cin >> choice;

        switch (choice) {
            case 1:
                std::cout << "Введите индекс: ";
                std::cin >> index;
                try {
                    std::cout << "v[" << index << "] = " << v.Get(index) << std::endl;
                } catch (const IndexOutOfRangeException&) {
                    std::cout << "Ошибка: индекс вне диапазона!" << std::endl;
                }
                break;

            case 2:
                std::cout << "Размер: " << v.GetSize() << std::endl;
                break;

            case 3:
                std::cout << "Вектор: ";
                printVector(v);
                std::cout << std::endl;
                break;

            case 4: {
                int size2;
                std::cout << "Введите размер второго вектора: ";
                std::cin >> size2;

                if (size2 != v.GetSize()) {
                    std::cout << "Ошибка: размеры векторов должны совпадать!" << std::endl;
                    break;
                }

                int* arr2 = new int[size2];
                for (int i = 0; i < size2; ++i) {
                    std::cout << "  w[" << i << "] = ";
                    std::cin >> arr2[i];
                }
                Vector<int> w(arr2, size2);
                delete[] arr2;

                try {
                    Vector<int> result = v.Add(w);
                    std::cout << "v + w = ";
                    printVector(result);
                    std::cout << std::endl;
                } catch (const IndexOutOfRangeException&) {
                    std::cout << "Ошибка: размеры не совпадают!" << std::endl;
                }
                break;
            }

            case 5:
                std::cout << "Введите скаляр: ";
                std::cin >> scalar;
                {
                    Vector<int> result = v.Multiply(scalar);
                    std::cout << "v * " << scalar << " = ";
                    printVector(result);
                    std::cout << std::endl;
                }
                break;

            case 6: {
                int size2;
                std::cout << "Введите размер второго вектора: ";
                std::cin >> size2;

                if (size2 != v.GetSize()) {
                    std::cout << "Ошибка: размеры векторов должны совпадать!" << std::endl;
                    break;
                }

                int* arr2 = new int[size2];
                for (int i = 0; i < size2; ++i) {
                    std::cout << "  w[" << i << "] = ";
                    std::cin >> arr2[i];
                }
                Vector<int> w(arr2, size2);
                delete[] arr2;

                try {
                    int dot = v.Dot(w);
                    std::cout << "Скалярное произведение v·w = " << dot << std::endl;
                } catch (const IndexOutOfRangeException&) {
                    std::cout << "Ошибка: размеры не совпадают!" << std::endl;
                }
                break;
            }

            case 7: {
                double norm = v.Norm();
                std::cout << "Евклидова норма: " << norm << std::endl;
                break;
            }

            case 8: {
                std::cout << "Введите новый размер вектора: ";
                std::cin >> size;
                int* newArr = new int[size];
                for (int i = 0; i < size; ++i) {
                    std::cout << "  v[" << i << "] = ";
                    std::cin >> newArr[i];
                }
                v = Vector<int>(newArr, size);
                delete[] newArr;
                std::cout << "Вектор обновлён: ";
                printVector(v);
                std::cout << std::endl;
                break;
            }

            case 0:
                return;

            default:
                std::cout << "Неверный выбор!" << std::endl;
                clearInput();
        }
    }
}

// ========== MAIN ==========

int main() {
    int choice;

    std::cout << "========================================\n";
    std::cout << "     ЛАБОРАТОРНАЯ РАБОТА №3\n";
    std::cout << "========================================\n";

    while (true) {
        printMainMenu();
        std::cin >> choice;

        switch (choice) {
            case 1:
                runQueueUI();
                break;
            case 2:
                runStackUI();
                break;
            case 3:
                runDequeUI();
                break;
            case 4:
                runVectorUI();
                break;
            case 0:
                std::cout << "До свидания!\n";
                return 0;
            default:
                std::cout << "Неверный выбор!\n";
                clearInput();
        }
    }
}