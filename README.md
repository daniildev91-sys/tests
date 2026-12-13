# gtest-containers-demo

Юнит-тесты (GoogleTest) для классов Queue, Heap, BinaryTree.

## Сборка и запуск

```bash
cmake -B build -S .
cmake --build build
ctest --test-dir build --output-on-failure