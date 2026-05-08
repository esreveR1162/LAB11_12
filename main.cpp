#include <iostream>
#include <vector>
#include <iterator>

// Простой класс итератора трансформации
// Он принимает любой другой итератор и функцию преобразования
template<typename Iterator, typename Function>
class TransformIterator {
private:
    Iterator it;       // исходный итератор
    Function func;     // функция преобразования

public:
    // Конструктор
    TransformIterator(Iterator iterator, Function function)
        : it(iterator), func(function) {}

    // Разыменование: возвращаем преобразованное значение
    auto operator*() const {
        return func(*it);
    }

    // Переход к следующему элементу
    TransformIterator& operator++() {
        ++it;
        return *this;
    }

    // Сравнение: равны, если равны исходные итераторы
    bool operator!=(const TransformIterator& other) const {
        return it != other.it;
    }
};

// Функция-помощник для удобного создания такого итератора
template<typename Iterator, typename Function>
TransformIterator<Iterator, Function> make_transform_iterator(Iterator it, Function func) {
    return TransformIterator<Iterator, Function>(it, func);
}

int main() {
    // Исходные данные: список цен в долларах
    std::vector<double> pricesUSD = {100.0, 50.5, 200.0, 30.75};

    // Функция конвертации: доллары -> евро (курс 0.92)
    auto usdToEur = [](double usd) {
        return usd * 0.92;
    };

    // Демонстрация: проходим по вектору через наш итератор трансформации
    std::cout << "Цены в евро (через итератор трансформации):" << std::endl;
    
    auto start = make_transform_iterator(pricesUSD.begin(), usdToEur);
    auto end   = make_transform_iterator(pricesUSD.end(), usdToEur);

    for (auto it = start; it != end; ++it) {
        std::cout << *it << " евро" << std::endl;
    }

    // Проверка: исходные данные не изменились
    std::cout << "\nИсходные цены в долларах (не изменились):" << std::endl;
    for (double price : pricesUSD) {
        std::cout << price << " USD" << std::endl;
    }

    return 0;
}