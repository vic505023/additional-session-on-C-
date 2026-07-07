// Declarations, definitions and scopes.
#include <iostream>
#include <type_traits>

// любая программа на плюсах по сути последовательность declarationов (объявлений)
// любое определение является и объявлением

//-------------------DECLARATIONS-------------------

int a = 5; // global scope, по умолчанию это и declaration и defenition - для всех переменных и объектов
extern int a; // но с помощью специального слова можно явно указать что это только объявление
int x = 0; // инициализация
class C;
struct S;
void foo(int x);
int b; // по умолчанию инициализируется 0 в global scope
union U; // все члены делят одну и ту же область памяти
enum E : int; // именованный набор констант
enum class E1; // не лезет в глобальную область видимости, не конвертируется неявно в int

// One Definition Rule (ODR)
void f(int x);
void f(int x); // корректно

void f(int x) {
    std::cout << "Hello world";
}
//void f(int x) {} // некорректно - redifinition

// но class/struct можно определелить несколько раз если определения дословно идентичны (в разных cpp)
class Cl{};
//class Cl{}; // это бдует ошибкой, так как в том же файле

// Function overloading

int fn();
int fn(int a); // корректно, это прегрузка
//void fn(); // не корректно, нельзя перегружать только по возвращаемому типу
void fn(double a);

// когда неясно, какую перегрузку выбрать, выбирают ту что расширяют тип данных до того что указан в параметрах а не обрезать
// при вызове fn(0.0f) выберется перегрузка с double
// если же в любом случае будет конверсия и обрезание то ошибка компиляции

//-------------------SCOPES-------------------

// scope - область, ограниченная фигурными скобками
namespace N { // вложенный scope - область видимости
    int a = 6; // новая переменная, не перекрывает исходную
    int b = 7;
}

namespace NN {
    int a = 5;
}

namespace N {
    // int a; уже будет переопределение исходной переменной, объявленной в scope N выше
}

namespace O {
    float pi = 3.14;
}

//внутри функций и тд можно писать {} и внутри код, а в global scope нет - там могут быть только declarations, а скобки это statement - инструкция

int main() {

    //-------------------3 ВИДА USING-ов-------------------
    //  теоретически можно использовать и typedef, но это c-style
    {
        std::cout << "USING\n"; 
        using namespace O; // все имена, объявленные в O выносятся наружу в область, где написан using
        std::cout << pi << "\n";

        std::cout << a << "\n"; // выведет 5
        using N::a; // qualified-id
        // теперь когда пишем x обращаемся к переменной из N, using-и можно делать на любом уровне
        // так же можно и сделать с std::cout и т.д.

        // using ll = long long; // создали новое название для того же самого типа
        typedef long long ll;
        static_assert(std::is_same<ll, long long>::value);
        ll num = 10; // тип переменной num - long long

        std::cout << a << "\n"; // выведет 6
        a = 10; // unqualified-id
        std::cout << a << "\n\n"; // выведет 10
    }

    //-------------------КОНФЛИКТЫ ИМЕН-------------------
    {
        std::cout << "NAME'S CONFLICTS\n";
        int x = 100;
        for (int i = 0; i < 10; i++) {
            int x = i;
            {
                int x; // еще один новый scope
            }
            // int i = 0; // ошибка компиляции - 2 definition в 1 scope
            std::cout << x << " ";   // не будет ошибки, выведется x из этого scope (локальный x перекрыл внешний из main())
            std::cout << ::x << " "; // выведется x из global scope
        }
        std:: cout << "\n\n";
    }

    // бывает что обращение к перменной не однозначно
    {
        std::cout << "AMBIGUOUS CALL\n";
        //using namespace N; // в каком бы порядке не писали using, результат не меняется
        int b = 8; // более приоритетен чем из using-а, это стандарт
        // но в global scope нет так как using namespace проецирует на первый общий предок-namespace а в global scope это global scope
        using namespace N;
        //using N::b; // будет ошибка -  аконфликт declaration-ов



        std::cout << b << "\n\n"; // выведет 8
    }

    // что происходит когда в двух включенных namespase есть пременные с одинаковым идентификатором
    {
        using namespace N;
        using namespace NN;
        //std::cout << a; // reference to a is ambigious - ошибка компиляции
    }

    {
        std::cout << "INT X = X\n";
        int x = x;
        std::cout << x; // выведет мусор, так как имя начинает действовать сразу посде знака "=" то есть это то же самое что и int x;
    }


    return 0;
}