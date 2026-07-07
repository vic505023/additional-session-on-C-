#include <vector>
#include <algorithm>
using namespace std;

int count = 5;          // конфликтует по имени с std::count
std::vector<int> v;

namespace N {
    // int count = 5;
    using namespace std; // проецирует std на ближайший namespace выше, но это видно только из данного scope
    int count = 5;
}

int main() {
    //count++; // будет 3 кандидата - int из глобального scope, и 2 из std
    //count(v.begin(), v.end(), 1);   // ошибка / неожиданное поведение
    
    { // не на глобальном scope локальная переменная затеняет то что из using-а
        // int count = 5;
        using namespace std; // проецирует std на ближайший namespace
        int count = 5;
        count ++;
    }
}