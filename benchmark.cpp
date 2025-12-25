#include <iostream>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <string>
#include <iomanip>

#include "array.h"
#include "singlylinkedlist.h"
#include "doublylinkedlist.h"
#include "stack.h"
#include "queue.h"
#include "tree.h"
#include "hashtable.h"

using namespace std;
using namespace chrono;

// Количество операций для тестирования
const int ARRAY_OPS = 2500;
const int LIST_OPS = 1500;
const int STACK_OPS = 7500;
const int QUEUE_OPS = 7500;
const int TREE_OPS = 1500;
const int HASH_OPS = 2000;

// Шаблон для измерения времени
template<typename Func>
long long measureTime(Func func, const string& operationName = "") {
    auto start = high_resolution_clock::now();
    func();
    auto end = high_resolution_clock::now();
    return duration_cast<microseconds>(end - start).count();
}

// Бенчмарк для массива
void benchmarkArray() {
    DynamicArray arr(ARRAY_OPS);
    arr.setName("bench_array");
    
    auto insertFunc = [&]() {
        for (int i = 0; i < ARRAY_OPS; i++) {
            arr.addToEnd("value" + to_string(i));
        }
    };
    
    auto accessFunc = [&]() {
        for (int i = 0; i < ARRAY_OPS / 2; i++) {
            if (i < arr.getLength()) {
                arr.getElement(i % arr.getLength());
            }
        }
    };
    
    long long insertTime = measureTime(insertFunc, "Array Insert");
    long long accessTime = measureTime(accessFunc, "Array Access");
    
    cout << "| ARRAY    | " << setw(10) << (insertTime + accessTime)
         << " | " << setw(9) << ARRAY_OPS << " |" << endl;
}

// Бенчмарк для односвязного списка
void benchmarkForwardList() {
    ForwardList list;
    list.setName("bench_fnode");
    
    auto insertFunc = [&]() {
        for (int i = 0; i < LIST_OPS; i++) {
            if (i == 0) {
                list.create("value0");
            } else {
                list.addToEnd("value" + to_string(i));
            }
        }
    };
    
    auto findFunc = [&]() {
        for (int i = 0; i < LIST_OPS / 10; i++) {
            list.findNodeByValue("value" + to_string(i % LIST_OPS));
        }
    };
    
    long long insertTime = measureTime(insertFunc, "ForwardList Insert");
    long long findTime = measureTime(findFunc, "ForwardList Find");
    
    cout << "| FNODE    | " << setw(10) << (insertTime + findTime)
         << " | " << setw(9) << LIST_OPS << " |" << endl;
}

// Бенчмарк для двусвязного списка
void benchmarkDoubleList() {
    DoubleList list;
    list.setName("bench_dnode");
    
    auto insertFunc = [&]() {
        for (int i = 0; i < LIST_OPS; i++) {
            if (i == 0) {
                list.create("value0");
            } else {
                list.addToEnd("value" + to_string(i));
            }
        }
    };
    
    auto findFunc = [&]() {
        for (int i = 0; i < LIST_OPS / 10; i++) {
            list.findNodeByValue("value" + to_string(i % LIST_OPS));
        }
    };
    
    long long insertTime = measureTime(insertFunc, "DoubleList Insert");
    long long findTime = measureTime(findFunc, "DoubleList Find");
    
    cout << "| DNODE    | " << setw(10) << (insertTime + findTime)
         << " | " << setw(9) << LIST_OPS << " |" << endl;
}

// Бенчмарк для стека
void benchmarkStack() {
    Stack stack;
    stack.setName("bench_stack");
    
    auto pushFunc = [&]() {
        for (int i = 0; i < STACK_OPS; i++) {
            stack.push("value" + to_string(i));
        }
    };
    
    auto popFunc = [&]() {
        for (int i = 0; i < STACK_OPS / 2; i++) {
            try {
                stack.pop();
            } catch (...) {
                // Игнорируем ошибки при пустом стеке
            }
        }
    };
    
    long long pushTime = measureTime(pushFunc, "Stack Push");
    long long popTime = measureTime(popFunc, "Stack Pop");
    
    cout << "| STACK    | " << setw(10) << (pushTime + popTime)
         << " | " << setw(9) << STACK_OPS << " |" << endl;
}

// Бенчмарк для очереди
void benchmarkQueue() {
    Queue queue;
    queue.setName("bench_queue");

    auto enqueueFunc = [&]() {
        for (int i = 0; i < QUEUE_OPS; i++) {
            string val = "value" + to_string(i);
            queue.enqueue(val);
        }
    };

    auto dequeueFunc = [&]() {
        for (int i = 0; i < QUEUE_OPS / 2; i++) {
            try {
                queue.dequeue();
            } catch (...) {
                // Игнорируем ошибки при пустой очереди
            }
        }
    };

    long long enqueueTime = measureTime(enqueueFunc, "Queue Enqueue");
    long long dequeueTime = measureTime(dequeueFunc, "Queue Dequeue");

    cout << "| QUEUE    | " << setw(10) << (enqueueTime + dequeueTime)
         << " | " << setw(9) << QUEUE_OPS << " |" << endl;
}

// Бенчмарк для бинарного дерева поиска
void benchmarkTree() {
    BinarySearchTree tree;
    tree.setName("bench_tree");

    auto insertFunc = [&]() {
        for (int i = 0; i < TREE_OPS; i++) {
            tree.insert(i);
        }
    };

    auto searchFunc = [&]() {
        for (int i = 0; i < TREE_OPS / 10; i++) {
            tree.search(i % TREE_OPS);
        }
    };

    long long insertTime = measureTime(insertFunc, "Tree Insert");
    long long searchTime = measureTime(searchFunc, "Tree Search");

    cout << "| TREE     | " << setw(10) << (insertTime + searchTime)
         << " | " << setw(9) << TREE_OPS << " |" << endl;
}

// Бенчмарк для хэш-таблицы (метод цепочек)
void benchmarkChainHashTable() {
    ChainHashTable table(100);
    table.setName("bench_chain_hash");

    auto insertFunc = [&]() {
        for (int i = 0; i < HASH_OPS; i++) {
            table.insert(("key" + to_string(i)).c_str());
        }
    };

    auto containsFunc = [&]() {
        for (int i = 0; i < HASH_OPS / 10; i++) {
            table.contains(("key" + to_string(i % HASH_OPS)).c_str());
        }
    };

    long long insertTime = measureTime(insertFunc, "ChainHash Insert");
    long long containsTime = measureTime(containsFunc, "ChainHash Contains");

    cout << "| CHAIN HASH| " << setw(9) << (insertTime + containsTime)
         << " | " << setw(9) << HASH_OPS << " |" << endl;
}

// Бенчмарк для хэш-таблицы (открытая адресация)
void benchmarkOpenHashTable() {
    OpenHashTable table(200);
    table.setName("bench_open_hash");

    auto insertFunc = [&]() {
        for (int i = 0; i < HASH_OPS; i++) {
            table.insert(("key" + to_string(i)).c_str());
        }
    };

    auto containsFunc = [&]() {
        for (int i = 0; i < HASH_OPS / 10; i++) {
            table.contains(("key" + to_string(i % HASH_OPS)).c_str());
        }
    };

    long long insertTime = measureTime(insertFunc, "OpenHash Insert");
    long long containsTime = measureTime(containsFunc, "OpenHash Contains");

    cout << "| OPEN HASH | " << setw(9) << (insertTime + containsTime)
         << " | " << setw(9) << HASH_OPS << " |" << endl;
}

int main() {
    cout << "Запуск бенчмарков структур данных..." << endl;
    cout << endl;
    cout << "| Структура  | Время (µs) | Операции  |" << endl;
    cout << "|------------|------------|-----------|" << endl;

    srand(time(nullptr));

    // Запуск всех бенчмарков
    benchmarkForwardList();
    benchmarkDoubleList();
    benchmarkStack();
    benchmarkQueue();
    benchmarkTree();
    benchmarkArray();
    benchmarkChainHashTable();
    benchmarkOpenHashTable();

    cout << endl;


    return 0;
}
