# Языки программирования
## Лабораторная работа 12

**Первые шесть заданий требуется выполнить на языке С++.**
### Задание 1 **(2)**

*Запишите класс* **box** *с тремя скрытыми полями типа с плавающей
точкой:* **length**, **widht**, **height**. *Добавьте в класс инициализирующий
конструктор. Найдите размер одного объекта этого класса с
использованием* **sizeof**.

**Решение:**

`box.cpp`:
```cpp
class box {
private:
    double length;
    double width;
    double height;
public:
    box(double l, double w, double h) : length(l), width(w), height(h) {}
};
```

`main.cpp`:
```cpp
#include <iostream>
#include "box.cpp"

int main() {
    box a(10, 8, 5);
    std::cout << "object size =" << sizeof(a) << std::endl;
}
```

Размер одного объекта равен 24 байтам, так как внутри хранятся три поля типа `double` по 8 байт каждое. Объект в памяти хранится как совокупность данных.

![Скриншот](01/Снимок.PNG)

### Задание 2 **(2)**

*Добавьте в класс методы для вычисления объема коробки и
площади поверхности всех граней. Напишите программу, тестирующую
работу методов. Проверьте, изменился ли размер одного объекта этого
класса. Объясните результат*

**Решение:**

`box.cpp`:
```cpp
class box {
private:
    double length;
    double width;
    double height;
public:
    box(double l, double w, double h) : length(l), width(w), height(h) {}
    double volume();
    double surface();
};

double box::volume() {
    return length * width * height;
}

double box::surface() {
    return 2 * (length * width + length * height + width * height);
}
```

`main.cpp`:
```cpp
#include <iostream>
#include "box.cpp"

int main() {
    box a(10, 8, 5);
    std::cout << "object size =" << sizeof(a) << std::endl;
    std::cout << "box volume =" << a.volume() << std::endl;
    std::cout << "box surface area =" << a.surface() << std::endl;
}
```

Оператор `::` показывает пространство имён, например `box::volume` означает метод `volume` из класса `box`. Размер объекта не изменился и остался равен 24 байтам, поэтому методы хранятся отдельно от объекта и его данных.

![Скриншот](02/Снимок.PNG)

### Задание 3 **(2)**

*Создайте два объекта* **x** *и* **y** *класса* **box** *в куче. Напишите
программу, для проверки работы методов, которая будет использовать
оба объекта. Не забывайте, что объекты созданные в куче следует
освобождать.*

*В отчет запишите отличия программы на С++ от аналогичной программы на Java.*

**Решение:**

`box.cpp`:
```cpp
class box {
private:
    double length;
    double width;
    double height;
public:
    box(double l, double w, double h) : length(l), width(w), height(h) {}
    double volume();
    double surface();
};

double box::volume() {
    return length * width * height;
}

double box::surface() {
    return 2 * (length * width + length * height + width * height);
}
```

`main.cpp`:
```cpp
#include <iostream>
#include "box.cpp"

int main() {
    box *x = new box(10, 8, 5);
    box *y = new box(4, 3, 2);

    std::cout << "box x volume = " << x->volume() << std::endl;
    std::cout << "box x surface area = " << x->surface() << std::endl;

    std::cout << "box y volume = " << y->volume() << std::endl;
    std::cout << "box y surface area = " << y->surface() << std::endl;

    delete x;
    delete y;
    return 0;
}
```

Отличия от аналогичной программы на Java:
* По синтаксису программа на C++ похожа на Java, но отличается работой с памятью.
* В C++ объекты можно создавать и на стеке, и в куче через `new`. Когда объект создаётся в куче, переменная хранит указатель, поэтому обращение к методам идёт через `->`. В Java объекты классов создаются только в куче через `new`, а доступ к методам всегда идёт через точку `.`.
* В C++ память под объекты в куче нужно освобождать вручную с помощью `delete`, иначе возникнет утечка памяти. В Java этим занимается сборщик мусора и вручную удалять объекты не нужно.

![Скриншот](03/Снимок.PNG)

### Задание 4 **(2)**

*Добавьте в класс одно статическое поле и метод для вывода
адресов всех четырех полей. Создайте три объекта этого класса в
куче, в статической памяти и на стеке. Выведите адреса полей.
Объясните результат.*

**Решение:**

`box.cpp`:
```cpp
#include <iostream>

class box {
private:
    double length;
    double width;
    double height;
    static int count;
public:
    box(double l, double w, double h) : length(l), width(w), height(h) {
        count++;
    }
    double volume();
    double surface();
    void addr();
};

int box::count = 0;

double box::volume() {
    return length * width * height;
}

double box::surface() {
    return 2 * (length * width + length * height + width * height);
}

void box::addr() {
    std::cout << "object: " << this << " --- " << this + 1 << std::endl;
    std::cout << "length: " << &length << " --- " << std::endl;
    std::cout << "width:  " << &width << " --- " << std::endl;
    std::cout << "height: " << &height << " --- " << std::endl;
    std::cout << "count:  " << &count << " --- " << std::endl;
}
```

`main.cpp`:
```cpp
#include <iostream>
#include "box.cpp"

int main() {
    box a(10, 8, 5);
    std::cout << "stack object:" << std::endl;
    a.addr();

    static box b(6, 4, 2);
    std::cout << "static object:" << std::endl;
    b.addr();

    box *c = new box(15, 5, 3);
    std::cout << "heap object:" << std::endl;
    c->addr();

    delete c;
    return 0;
}
```

Обычные поля `length`, `width` и `height` находятся внутри каждого объекта подряд с шагом 8 байт, причём сами объекты на стеке, в статической памяти и в куче лежат в разных областях памяти. Статическое поле `count` одно на весь класс и хранится отдельно в статической памяти, поэтому его адрес у всех трёх объектов совпадает.

Отличие расположения в C++ и Java: в C++ объекты можно размещать и на стеке, и в статической памяти, и в куче, а в Java всё реализовано только в куче.

![Скриншот](04/Снимок.PNG)

### Задание 5 **(2)**

*Напишите программу, которая продемонстрирует разницу между
присваиванием* ```x=y``` *и* ```*x=*y```.

**Решение:**

```cpp
#include <iostream>

int main() {
    int *x = new int(10);
    int *y = new int(20);

    *x = *y;
    *x = 30;
    std::cout << "*x = *y: *x = " << *x << ", *y = " << *y << std::endl;

    delete x;
    x = y;
    *x = 40;
    std::cout << "x = y:   *x = " << *x << ", *y = " << *y << std::endl;

    delete y;
    return 0;
}
```

При `*x = *y` копируется само значение из одной ячейки памяти в другую, а указатели по-прежнему ведут на разные области, поэтому изменение `*x` не меняет `*y`. При `x = y` копируется сам адрес, и оба указателя начинают смотреть на одно и то же место в памяти, из-за чего изменение `*x` сразу меняет и `*y`.

![Скриншот](05/Снимок.PNG)

### Задание 6 **(3)**

*Запишите класс* **rational** *(рациональное число, представленное в
виде дроби).*
```
class rational {
private :
    long long nom;
    unsigned long long denom;
};
```
*Добавьте в класс конструкторы так, чтобы:*

* *по умолчанию дробь инициализировалась как* ```0/1```;
* *работала инициализация* ```rational r = 3;```
* *работала инициализация* ```rational r(-2, 3);```
* *работала инициализация* ```rational t = r;```

**Решение:**

```cpp
#include <iostream>

class rational {
private:
    long long nom;
    unsigned long long denom;
public:
    rational() : nom(0), denom(1) {}
    rational(long long n) : nom(n), denom(1) {}
    rational(long long n, unsigned long long d) : nom(n), denom(d) {}
    rational(const rational &r) : nom(r.nom), denom(r.denom) {}
    void print() { std::cout << nom << "/" << denom << std::endl; }
};

int main() {
    rational a;
    rational b = 3;
    rational r(-2, 3);
    rational t = r;
    a.print();
    b.print();
    r.print();
    t.print();
    return 0;
}
```

В класс добавлены четыре конструктора: конструктор по умолчанию ставит дробь `0/1`, конструктор от одного числа задаёт знаменатель `1` для записи `rational b = 3`, конструктор от двух чисел задаёт числитель и знаменатель, а конструктор копирования позволяет создавать копию через `rational t = r`.

![Скриншот](06/Снимок.PNG)

### Задание 7 **(2)**

*Напишите программу на Python в которой будет определяться
класс* **Point** *с двумя полями* **x** *и* **y**. *Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
точки.*

*Напишите программу для проверки работы методов.*

*Выведите словарь полей объекта и ссылку на класс объекта, используя*
**__dict__** *и* **__class__**.

*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

**Решение:**

```python
class Point:
    count = 0
    def __init__(self, x, y):
        Point.count += 1
        self.num = Point.count
        self.x = x
        self.y = y
    def __str__(self):
        return 'P' + str(self.num) + '(' + str(self.x) + ',' + str(self.y) + ')'


a = Point(10, 0)
b = Point(-5, 5)
c = Point(0, 10)
print(a, b, c)
print(a.__dict__, a.__class__)
print(Point.__dict__)
print(Point.__class__)
```

Особенности объектной модели Python, видимые из примера:
* Поля конкретного объекта `a` хранятся в его личном словаре `a.__dict__`.
* Методы класса и общие атрибуты вроде `count` хранятся в словаре самого класса `Point.__dict__`, а не копируются в каждый объект.
* У каждого объекта есть ссылка `__class__` на его класс, при этом сам класс `Point` тоже является объектом и его классом выступает `type`.

![Скриншот](07/Снимок.PNG)

### Задание 8 **(2)**

*Напишите программу на Python в которой будет определяться класс*
**Rectangle** *с двумя полями типа* **Point**. *Точки задают левый верхний
и правый нижний угол прямоугольника. Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
прямоугольника.* 

*Напишите программу для проверки работы методов.*

**Решение:**

```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y
    def __str__(self):
        return f"({self.x}, {self.y})"

class Rectangle:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2
    def __str__(self):
        return f"Rectangle: {self.p1} - {self.p2}"

r = Rectangle(Point(1, 5), Point(6, 2))
print(r)
```

Класс `Rectangle` хранит две точки типа `Point` в полях `p1` и `p2`, которые задают углы прямоугольника. Метод `__str__` возвращает строку с координатами этих точек при передаче объекта в `print()`.

![Скриншот](08/Снимок.PNG)

### Задание 9 **(2)**

*Добавьте в класс функцию для вычисления площади
прямоугольника. Функцию следует добавить не в момент
определения класса, а в процессе работы программы.*

*Проверьте работоспособность функции.*

*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

**Решение:**

```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y
    def __str__(self):
        return f"({self.x}, {self.y})"

class Rectangle:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2
    def __str__(self):
        return f"Rectangle: {self.p1} - {self.p2}"

def area(self):
    return abs(self.p2.x - self.p1.x) * abs(self.p1.y - self.p2.y)

r = Rectangle(Point(1, 5), Point(6, 2))
Rectangle.area = area
print(r)
print("Area =", r.area())
```

В Python классы можно изменять прямо во время выполнения программы. Если добавить новую функцию в атрибут класса `Rectangle.area = area` уже после создания объекта `r`, этот объект всё равно сможет её вызывать, потому что Python ищет методы не внутри самого объекта, а через его ссылку `__class__` в словаре класса.

![Скриншот](09/Снимок.PNG)

### Задание 10 **(2)**

*Добавьте в программу класс* **Segment** *с двумя полями типа*
**Point**. *Точки задают концы отрезка. Класс должен содержать
конструктор, метод* **__str__** *для создания текстового представления
отрезка и метод* **length** *для нахождения длины отрезка.*

*Напишите программу для проверки работы методов.*

*Измените тип ранее созданного объекта класса* **Rectangle** *на* **Segment**.
*Объект должен создаваться с типом* **Rectangle**, *а после изменить тип
на* **Segment**.

*Проверьте работу методов до и после изменения типа.*

**Решение:**

```python
from math import sqrt

class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y
    def __str__(self):
        return f"({self.x}, {self.y})"

class Rectangle:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2
    def __str__(self):
        return f"Rectangle: {self.p1} - {self.p2}"

class Segment:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2
    def __str__(self):
        return f"Segment: {self.p1} - {self.p2}"
    def length(self):
        dx = self.p2.x - self.p1.x
        dy = self.p2.y - self.p1.y
        return sqrt(dx * dx + dy * dy)

obj = Rectangle(Point(1, 5), Point(4, 1))
print(obj)

obj.__class__ = Segment
print(obj, obj.length())
```

В Python тип уже существующего объекта можно поменять прямо во время работы программы, присвоив новый класс в `obj.__class__ = Segment`. После этого объект сохраняет свои поля `p1` и `p2`, но начинает вызывать методы класса `Segment`.

![Скриншот](10/Снимок.PNG)
