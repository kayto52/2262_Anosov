# Языки программирования
## Лабораторная работа 14


### Задание 1 **(2)**

*Напишите шаблонные функции для нахождения модуля числа*
```T abs(T x)```, *минимума из двух чисел* ```T min(T x,T y)```, *знака числа*
```int sign(T x)```. 

*Напишите программу для проверки работы каждой из
функций со значениями типов* **int** и **double**
*Ответьте на вопросы по написанным программам.*
* *Сколько функций abs будет в исполняемом коде? Обоснуйте ответ.*
* *Какие требования к типам предъявляет каждая из написанных вами функций?*

решение:
```cpp
#include <iostream>
#include <string>
#include <complex>

template <typename T>
T _abs(const T x) {
    if (x <T()) {
        return -x;
    } else {
        return x;
    }
}

template <typename T>
T _min(const T x, const T y) {
    return std::min(x,y);
}

template <typename T>
int _sign(const T x) {
    if (x < T()) {
        return -1;
    } else if (T() < x) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
int x=-3;
double y = -2.8;
std::complex<double> z{-3.0,0.5};
std::string s = "hello world";
std::cout<< _abs(x) << std::endl;
std::cout<< _abs(y) << std::endl;
//std::cout<< _abs(z) << std::endl;
//Ошибка, комплексные числа не сравниваются через оператор <.
//std::cout<< _abs(s) << std::endl;
//Ошибка, для строк не определен унарный минус.
std::cout<< _min(x,10) << std::endl;
std::cout<< _min(s,std::string("goodbye world")) << std::endl;
std::cout<< _min(y,10.0) << std::endl;
std::cout<< _sign(x) << std::endl;
std::cout<< _sign(y) << std::endl;
//_min(2.3.5)
//Ошибка, типы должны совпадать.
return 0;
}

```

![Скриншот](01/Снимок.PNG)

Ответы на вопросы:

* В исполняемом коде будут две функции `_abs`: одна для типа `int` и одна для `double`. Компилятор создает отдельные функции из шаблона только для тех типов, с которыми он реально вызывается в программе. Вызовы для `std::complex` и `std::string` закомментированы, поэтому для них код не создается.
* Требования к типам:
  * `_abs` требует наличия конструктора по умолчанию `T()` для получения нуля, оператора `<`, унарного минуса `-x` и возможности возвращать значение из функции.
  * `_min` внутри использует `std::min`, поэтому типу нужен оператор `<` и возможность возвращать значение.
  * `_sign` требует конструктора по умолчанию `T()` для получения нуля и оператора `<`.


### Задание 2 **(2)**

*Напишите шаблонную функцию*
```std:vector<T> filter(const std::vector<T> &V, P pred)``` 
*для создания нового вектора из значений, для которых выполняется некоторое условие. 
Условие задается* **callable** *объектом* **pred**.

*Проверьте работу функции на нескольких примерах с различными типами и предикатами.*

решение:
```cpp
#include <vector>
#include <iostream>
#include <string>


template <typename T, typename P>
std::vector<T> filter(const std::vector<T>& v, P pred) {
    std::vector<T> ans;
    for (auto& x:v) {
        if (pred(x)) {
            ans.push_back(x);
        }
    }
    return ans;
}
bool odd(int x) {
    return x%2==1;
}

int main() {
    auto v = filter(std::vector<int>({-1, 4, 0, 9, 13, -8, -5, 7, 6, 11}),
                    [](int x) {return x>0;});
    for (auto x:v) {
        std::cout<<x<<" ";
    }
    std::cout << std::endl;
    auto w = filter(v,odd);
    for (auto x:w) {
        std:: cout << x << " ";
    }
    std::cout << std::endl;
    auto t = filter(std::vector<std::string>({"hello","world","goodbye","home"}),
                    [](std::string x) {return x.size()<=5;});
    for (auto x:t) {
        std:: cout << x << " ";
    }
}
```

Шаблонная функция `filter` принимает вектор с элементами типа `T` и условие `pred`, проходит по всем элементам и добавляет в новый вектор только те, для которых условие выполняется.

![Скриншот](02/Снимок.PNG)


### Задание 3 **(2)**

*В чем ошибка следующей программы? Можно ли ее исправить?*
```
#include <iostream>
#include <tuple>
int main () {
    std::tuple<int, int, double, double> t = {1, 2, 3.5, 4.5};
    for (int i = 0; i < 4; i++) {
        std::cout << std::get<i>(t);
    }
    return 0;
}
```
решение:

Ошибка в том, что индекс в `std::get<i>(t)` передается как параметр шаблона, а его значение компилятор должен знать заранее на этапе компиляции. Переменная цикла `i` меняется уже во время работы программы, поэтому подставить ее сюда нельзя, к тому же от номера элемента зависит его тип.

Исправить такую программу с циклом по переменной `i` нельзя. Поскольку размер кортежа известен заранее, элементы можно вывести по очереди через `std::get<0>(t)`, `std::get<1>(t)`, `std::get<2>(t)` и `std::get<3>(t)`.

```cpp
#include <iostream>
#include <tuple>

int main() {
    std::tuple<int, int, double, double> t = {1, 2, 3.5, 4.5};
    std::cout << std::get<0>(t) << " "
              << std::get<1>(t) << " "
              << std::get<2>(t) << " "
              << std::get<3>(t) << std::endl;
    return 0;
}
```

![Скриншот](03/Снимок.PNG)

### Задание 4 **(2)**

*В примере приведены четыре различных объявления вектора.*
*Три из них допустимы в С++, начиная со стандарта 2017 года. Два из
них допустимы, начиная со стандарта 2011 года. Объясните, чем
отличаются допустимые объявления от недопустимых.*
```
std::vector <int> v(100);
std::vector v(100);
std::vector <int> v(100, 0);
std::vector v(100, 0);
```

решение:

* `std::vector<int> v(100);` и `std::vector<int> v(100, 0);` допустимы начиная со стандарта C++11 и в более ранних версиях, потому что тип элементов `int` указан явно в угловых скобках.
* `std::vector v(100, 0);` стало допустимо в C++17, где появилось автоматическое выведение шаблонных параметров класса по аргументам конструктора. По второму аргументу `0` компилятор понимает, что тип элементов это `int`.
* `std::vector v(100);` недопустимо ни в одном стандарте, так как здесь передан только размер вектора, а значений элементов нет, поэтому компилятор не может определить, элементы какого типа нужно хранить.

```cpp
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v1(100);
    //std::vector v2(100); Ошибка, компилятор не может определить тип элементов
    std::vector<int> v3(100, 0);
    std::vector v4(100, 0);

    std::cout << v1.size() << std::endl;
    std::cout << v3.size() << " " << v3[0] << std::endl;
    std::cout << v4.size() << " " << v4[0] << std::endl;
    return 0;
}
```

![Скриншот](04/Снимок.PNG)


### Задание 5 **(3)**

*Напишите программу с использованием кортежей С++.*

*В файле input.txt в первой строке записано число* **n**, *и далее в* **2n**
*строках информационные записи о* **n** автомобилях. Каждая запись
состоит из двух строк: в первой строке записана марка автомобиля, во
второй строке через пробел три целых числа: год выпуска, пробег,
цена.*

*Требуется вывести в файл output.txt ту же информацию в таком же
формате, но все записи должны быть отсортированы по возрастанию
цены.*

*В ходе решения необходимо создать вектор из кортежей, упорядочить
его в нужном порядке и вывести ответ в файл. Для ввода и вывода
можно использовать потоки.*

*Ниже приведен пример использования потоков для ввода и вывода в файлы.*
```
#include <fstream>
#include <string>
int main () {
    std::ifstream in("input.txt");
    std::ofstream out("output.txt");
    std::string s;
    getline(in, s);
    out << s;  
    return 0;
}
```

решение:

По условию задачи программа читает записи о машинах из файла `input.txt` в вектор кортежей, сортирует их по четвертому полю с ценой и сохраняет в таком же формате в файл `output.txt`.

```cpp
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <tuple>
#include <algorithm>

int main() {
    std::ifstream in("input.txt");
    std::ofstream out("output.txt");

    int n;
    in >> n;

    std::vector<std::tuple<std::string, int, int, int>> cars;
    for (int i = 0; i < n; i++) {
        std::string brand;
        int year, mileage, price;
        std::getline(in >> std::ws, brand);
        in >> year >> mileage >> price;
        cars.push_back({brand, year, mileage, price});
    }

    std::sort(cars.begin(), cars.end(), [](const auto& a, const auto& b) {
        return std::get<3>(a) < std::get<3>(b);
    });

    out << n << "\n";
    for (const auto& c : cars) {
        out << std::get<0>(c) << "\n"
            << std::get<1>(c) << " "
            << std::get<2>(c) << " "
            << std::get<3>(c) << "\n";
    }

    return 0;
}
```

Содержимое `input.txt`:
```
4
Toyota Camry
2018 85000 1800000
Lada Vesta
2021 40000 1100000
Kia Rio
2019 65000 1350000
BMW X5
2016 120000 2900000
```

Содержимое `output.txt`:
```
4
Lada Vesta
2021 40000 1100000
Kia Rio
2019 65000 1350000
Toyota Camry
2018 85000 1800000
BMW X5
2016 120000 2900000
```

![Скриншот](05/Снимок.PNG)

### Задание 6 **(3)**

*Напишите шаблонную функцию*
```auto range(const T &container)``` *для нахождения размаха ряда
чисел в произвольном контейнере.* 

*Размахом называется разность
между максимальным и минимальным значением.*

*Проверьте ее
работу с контейнерами* **list**, **vector**, **set** *и типами* **int** *и* **double**.
```
#include <iostream>
#include <vector>
#include <set>
#include <list>
int main () {
    std::vector v1 ={1, 2, 3, 4, 5};
    std::vector v2 ={1.1, 2.2, 3.3, 4.4, 5.5};
    std::cout << range(v1) << ' ' << range(v2) << std::endl;
    std::set s1 ={1 , 2, 3 , 4, 5};
    std::set s2 ={1.1 , 2.2 , 3.3 , 4.4 , 5.5};
    std::cout << range (s1) << ' ' << range(s2) << std::endl;
    std::list l1 = {1, 2, 3, 4, 5};
    std::list l2 = {1.1, 2.2, 3.3, 4.4, 5.5};
    std::cout << range (l1) << ' ' << range(l2) << std::endl;
    return 0;
}
```
решение:

```cpp
#include <iostream>
#include <vector>
#include <set>
#include <list>

template <typename T>
auto range(const T& container) {
    auto p = container.begin();
    typename T::value_type emin = *p;
    typename T::value_type emax = *p;
    for (++p; p != container.end(); ++p) {
        if (*p < emin) {
            emin = *p;
        }
        if (*p > emax) {
            emax = *p;
        }
    }
    return emax - emin;
}

int main () {
    std::vector v1 ={1, 2, 3, 4, 5};
    std::vector v2 ={1.1, 2.2, 3.3, 4.4, 5.5};
    std::cout << range(v1) << ' ' << range(v2) << std::endl;
    std::set s1 ={1 , 2, 3 , 4, 5};
    std::set s2 ={1.1 , 2.2 , 3.3 , 4.4 , 5.5};
    std::cout << range (s1) << ' ' << range(s2) << std::endl;
    std::list l1 = {1, 2, 3, 4, 5};
    std::list l2 = {1.1, 2.2, 3.3, 4.4, 5.5};
    std::cout << range (l1) << ' ' << range(l2) << std::endl;
    return 0;
}
```

Шаблонная функция `range` работает с любым контейнером через его итераторы `begin` и `end`, а тип элементов получает через `T::value_type`. За один проход она находит минимальный и максимальный элементы и возвращает их разность.

![Скриншот](06/Снимок.PNG)

### Задание 7 **(3)**

*Рассмотрите две следующие шаблонные функции.*

* *Есть ли различия в результатах их работы?*
* *Есть ли различия в способе выполнения?*
* *Чем вторая функция лучше первой?*
* *Чем первая функция лучше второй?*
* *Являются ли эти функции рекурсивными?*

*Напишите пример программы, использующий эти функции.
Обратите внимание, что* ```__attribute__((always_inline))``` *является
специфическим атрибутом компилятора gcc. Если вы используете
другой компилятор, то можно заменить этот атрибут на ключевое
слово* **inline**.
```
constexpr __attribute__(( always_inline )) T ipow(T x){
    if constexpr (N == 1)
        return x;
    else if constexpr (N % 2 == 0)
        return ipow<N/2>(x*x);
    else
        return ipow<N/2>(x*x) * x ;
}
```
```
template < typename T>
constexpr inline T ipow (int N, T x){
    if (N == 1)
        return x;
     else if (N % 2 == 0)
        return ipow(N/2, x*x);
     else
        return ipow (N/2 , x*x) * x;
}
```

решение:

* При положительном целом `N` обе функции вычисляют одну и ту же степень числа `x`.
* В первой функции `N` задается в шаблоне. Компилятор сразу выбирает нужную ветку `if constexpr`. Во второй функции `N` передается как обычный аргумент.
* Во вторую функцию можно передать степень, которую ввели с клавиатуры.
* В первой функции не нужно проверять четность `N` во время работы программы. Это может ускорить вычисления.
* В первой функции рекурсия идет по шаблону. Например, для `ipow<5>` компилятор создает еще `ipow<2>` и `ipow<1>`. Во второй функции идет обычная рекурсия, она вызывает сама себя с меньшей степенью.

```cpp
#include <iostream>

template <int N, typename T>
constexpr __attribute__((always_inline)) T ipow(T x) {
    if constexpr (N == 1)
        return x;
    else if constexpr (N % 2 == 0)
        return ipow<N / 2>(x * x);
    else
        return ipow<N / 2>(x * x) * x;
}

template <typename T>
constexpr inline T ipow(int N, T x) {
    if (N == 1)
        return x;
    else if (N % 2 == 0)
        return ipow(N / 2, x * x);
    else
        return ipow(N / 2, x * x) * x;
}

int main() {
    std::cout << ipow<5>(2) << " " << ipow(5, 2) << std::endl;
    std::cout << ipow<4>(1.5) << " " << ipow(4, 1.5) << std::endl;
    return 0;
}
```

![Скриншот](07/Снимок.PNG)
### Задание 8 **(3)**

*Запишите шаблонный класс* **numerator** *с одним шаблонным
параметром* **T**. 

*В классе должно быть одно открытое статическое поле*
```int count``` *и два скрытых поля* ```int id``` *и* ```T␣value``. 

*Поле* **id** *должно
хранить порядковый номер объекта. Первый созданный объект должен
получить номер 0, следующий — номер 1 и так далее.*

*Запишите методы для доступа к полям объекта и инициализирующий
конструктор с одним параметром типа* **T**. *В частности должен работать
следующий код.*
```
numerator x = 10 , y = 20;
std::cout << "x " << x.getid () << " " << x.getval() << std::endl;
std::cout << "y " << y.getid () << " " << y.getval() << std::endl;
std::vector<numerator<int>> x = {5, 4, 3, 2, 1};
```
*Для инициализации статического поля count после объявления класса
можно записать следующий код.*
```
template < typename T >
int numerator<T>::count = 0;
```
*В функции main создайте по нескольку объектов с несколькими
шаблонными параметрами. Проверьте, как работает нумерация. В
частности, является ли нумерация объектов с разными типами сквозной. Объясните результаты.*

решение:

```cpp
#include <iostream>
#include <vector>

template <typename T>
class numerator {
private:
    int id;
    T value;
public:
    static int count;

    numerator(T val) : id(count++), value(val) {}

    int getid() const { return id; }
    T getval() const { return value; }
};

template <typename T>
int numerator<T>::count = 0;

int main() {
    numerator x = 10, y = 20;
    std::cout << "x " << x.getid() << " " << x.getval() << std::endl;
    std::cout << "y " << y.getid() << " " << y.getval() << std::endl;

    std::vector<numerator<int>> v = {5, 4, 3, 2, 1};
    for (const auto& item : v) {
        std::cout << item.getid() << " " << item.getval() << std::endl;
    }

    numerator<double> a = 1.5, b = 2.5;
    std::cout << "a " << a.getid() << " " << a.getval() << std::endl;
    std::cout << "b " << b.getid() << " " << b.getval() << std::endl;

    return 0;
}
```

Нумерация объектов с разными типами не является сквозной. Объекты типа `numerator<int>` получают номера от 0 до 6, а объекты типа `numerator<double>` начинают нумерацию заново с 0. Это происходит потому, что для каждого нового типа `T` компилятор создает отдельный класс по шаблону, и у каждого такого класса появляется своя собственная статическая переменная `count`.

![Скриншот](08/Снимок.PNG)


## Дополнительные задания

### Задание 1 **(5)**

*Запишите шаблонную структуру* ```comparator<T>``` 
*со статическим методом* ```bool is_equal(const T& a, const T& b)```.

*Эта структура предназначена для проверки объектов на равенство.* 
*При этом для указателей она должна безопасно сравнивать значения на которые указывает указатель.*

*Требуется учитывать случай, когда один или оба указателя равны* **nullptr**.

*Задачу необходимо выполнить с использованием частичной специализации.*

### Задание 2 **(5)**

*Запишите шаблонный класс* ```triplex``` *(тройка) по аналогии с классом* ```std::pair``` *стандартной библиотеки.*

решение:

```cpp
#include <iostream>
#include <string>

template <typename T1, typename T2, typename T3>
struct triplex {
    T1 first;
    T2 second;
    T3 third;

    triplex(const T1& a, const T2& b, const T3& c) : first(a), second(b), third(c) {}
};

int main() {
    triplex<int, double, std::string> t(10, 3.5, "ok");
    std::cout << t.first << " " << t.second << " " << t.third << std::endl;
    return 0;
}
```

Класс `triplex` принимает три шаблонных параметра типа `T1`, `T2`, `T3` и хранит три открытых поля `first`, `second`, `third` по аналогии с `std::pair`.

![Скриншот](dop02/Снимок.PNG)

### Задание 3 **(10)**

*Запишите шаблонный класс* ```dictionary<Tkey, Tvalue>``` *(словарь), который в общем случае хранит пары в* ```std::vector<std::pair<key, value>>```.

* *Класс должен содержать методы* ```add(k, v)``` и ```find(k)```.

* *Добавьте специализацию* ```dictionary<int, Tvalue>``` *(фиксируем первый параметр как int, оставляя Tvalue шаблонным), где для быстрого доступа используется обычный массив или std::vector<Tvalue>> по индексу ключа.*


