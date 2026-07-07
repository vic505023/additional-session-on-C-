#include <iostream>
#include <vector> // тащит внутри <iterator>, он за собой std и там определена функция distance
// НО! это не гарантируется стандартом

// будет выбран шаблон с std::distance так как он навязывает больше ограничений (там type a = type b, а тут необязательно)
int distance(auto a, auto b) {
    return 1;
};

//template <typename it>
//int distance(it a, it b); - будет ошибка Ambiguous call - тут специализация такая же строгая как и в std::distance

int main() {
    std::vector<int> arr = {1, 2};
    std::cout << distance(arr.begin(), arr.end()) << "\n"; // выведет 2
    std::cout << ::distance(arr.begin(), arr.end()) << "\n"; // выведет 1
    return 0;
}

//-------------------ADL-------------------
// Argument-Dependent Lookup. Когда ты вызываешь функцию без квалификатора
// (distance(...) вместо std::distance(...)), компилятор ищет её не только в текущем scope,
// но и в namespace-ах аргументов.