#!/bin/bash

echo "Запуск тестов с генерацией HTML отчета..."

if ! command -v llvm-cov &> /dev/null; then
    echo "llvm-cov не найден. Установите Xcode Command Line Tools:"
    echo "   xcode-select --install"
    exit 1
fi

clang++ -std=c++17 -I. -I/opt/homebrew/opt/boost/include \
    -fprofile-instr-generate -fcoverage-mapping \
    tests.cpp array.cpp singlylinkedlist.cpp doublylinkedlist.cpp \
    stack.cpp queue.cpp tree.cpp hashtable.cpp \
    -o tests_coverage \
    -L/opt/homebrew/opt/boost/lib -lboost_unit_test_framework

echo "Запуск тестов..."
./tests_coverage --log_level=test_suite

echo "Генерация отчета..."
llvm-profdata merge -sparse default.profraw -o default.profdata
llvm-cov show ./tests_coverage -instr-profile=default.profdata \
    -format=html -output-dir=coverage_report \
    -show-line-counts-or-regions -show-expansions

echo "Открываю отчет..."
open coverage_report/index.html

echo "Готово! Отчет в coverage_report/"
