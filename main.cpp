#include <iostream>
#include <vector>
#include <deque>
#include <algorithm> // для copy

int main() {
    // 1. Создаём вектор с целыми числами
    std::vector<int> vec = {10, 20, 30, 40, 50};

    // 2. Создаём пустую двухстороннюю очередь
    std::deque<int> deq;

    // 3. Копируем данные из вектора в deque с помощью итераторов
    //    используем back_inserter для добавления в конец deque
    std::copy(vec.begin(), vec.end(), std::back_inserter(deq));

    // Выводим содержимое deque
    std::cout << "Deque после копирования из вектора: ";
    for (int x : deq) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    // 4. Меняем некоторые элементы в deque (просто для наглядности)
    deq.push_front(5);   // добавляем в начало
    deq.push_back(60);   // добавляем в конец

    std::cout << "Deque после изменений: ";
    for (int x : deq) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    // 5. Копируем данные обратно из deque в вектор
    //    Вектор должен быть достаточно большим, либо используем back_inserter
    std::vector<int> newVec;
    std::copy(deq.begin(), deq.end(), std::back_inserter(newVec));

    // Выводим новый вектор
    std::cout << "Новый вектор после копирования из deque: ";
    for (int x : newVec) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    return 0;
}