CXX = g++
CXXFLAGS = -std=c++17 -Wall
INCLUDES = -I./headers -I/Users/maria_user/CLionProjects/Laba_2_sv/headers

# ========== ОСНОВНАЯ ПРОГРАММА (UI) ==========
all: lab3_ui

lab3_ui: source/main.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) source/main.cpp -o lab3_ui

run: lab3_ui
	./lab3_ui

# ========== ТЕСТЫ ==========
test_queue: tests/testsQueue.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) tests/testsQueue.cpp -o test_queue
	./test_queue

test_stack: tests/testsStack.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) tests/testsStack.cpp -o test_stack
	./test_stack

test_deque: tests/testsDeque.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) tests/testsDeque.cpp -o test_deque
	./test_deque

test_vector: tests/testsVector.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) tests/testsVector.cpp -o test_vector
	./test_vector

test_all: test_queue test_stack test_deque test_vector

# ========== ОЧИСТКА ==========
clean:
	rm -f lab3_ui test_queue test_stack test_deque test_vector

.PHONY: all run clean test_queue test_stack test_deque test_vector test_all