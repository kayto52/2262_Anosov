# Языки программирования
## Лабораторная работа 13

**Основные задания этой работы требуется выполнить на языке С++.**
### Задание 1 **(2)**

*Запишите класс* **box** *с тремя защищенными полями типа с плавающей
точкой:* **length**, **widht**, **height**. *Защищенные поля задаются с использованием ключевого
слова* **protected:**.

*В первой строке файла с определением класса запишите директиву для запрета повторного включения*
```
#pragma once
```

*Добавьте в класс инициализирующий
конструктор и метод* **volume** *для вычисления объема коробки.*

*Добавьте в класс метод* **addr** *для вывода адреса объекта и адресов всех его полей.*

*Добавьте в класс метод* **print** для вывода размеров коробки.

*Проверьте работу методов. Вызовите методы базового класса у объекта.*

*Выведите размер объекта в байтах.*

**Решение:**

`box.cpp`:
```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double len, double wid, double hei) : length(len), width(wid), height(hei) {}

    double volume();
    void addr();
    void print();
};

double box::volume() {
    return length * width * height;
}

void box::addr() {
    std::cout << "length: " << &length << std::endl;
    std::cout << "width:  " << &width << std::endl;
    std::cout << "height: " << &height << std::endl;
}

void box::print() {
    std::cout << "length: " << length << std::endl;
    std::cout << "width:  " << width << std::endl;
    std::cout << "height: " << height << std::endl;
}
```

`main.cpp`:
```cpp
#include <iostream>
#include "box.cpp"

int main() {
    box a(10, 8, 5);
    a.print();
    a.addr();
    std::cout << "volume = " << a.volume() << std::endl;
    std::cout << "size = " << sizeof(a) << std::endl;
    return 0;
}
```

`protected` означает, что поля видны внутри самого класса и в его наследниках, но закрыты снаружи. Размер объекта равен 24 байтам, так как в нём лежат три поля типа `double`.

![Скриншот](01/Снимок.PNG)

### Задание 2 **(2)**

*Запишите класс* **extbox**, *наследующий класс* **box**. *Добавьте в новый класс еще одно поле*
**thickness**. *Добавьте в класс инициализирующий конструктор. Переопределите метод* **volume**,
*чтобы объем коробки считался с учетом толщины.*

*Переопределите методы* **addr** и **print** *так, чтобы они работали со всеми полями класса наследника, но при этом
использовали методы класса предка.*

*Проверьте работу методов.*

**Решение:**

`extbox.cpp`:
```cpp
#pragma once
#include <iostream>
#include "box.cpp"

class extbox : public box {
protected:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick)
        : box(len, wid, hei), thickness(thick) {}

    double volume();
    void addr();
    void print();
};

double extbox::volume() {
    return (length - 2 * thickness) * (width - 2 * thickness) * (height - 2 * thickness);
}

void extbox::addr() {
    box::addr();
    std::cout << "thick = " << &thickness << std::endl;
}

void extbox::print() {
    box::print();
    std::cout << "thick = " << thickness << std::endl;
}
```

`main.cpp`:
```cpp
#include <iostream>
#include "extbox.cpp"

int main() {
    extbox a(10, 8, 5, 2);
    a.print();
    a.addr();
    std::cout << " volume = " << a.volume() << std::endl;

    std::cout << " box method = " << a.volume() << std::endl;
    a.box::print();
    a.box::addr();
    std::cout << " volume = " << a.box::volume() << std::endl;

    return 0;
}
```

При обращении к `a.volume()` вызывается метод наследника `extbox`, а через `a.box::volume()` можно явно вызвать метод базового класса `box`.

![Скриншот](02/Снимок.PNG)

### Задание 3 **(2)**

*Создайте по два объекта классов* **box** и **extbox** *на стеке и в куче. Выведите адреса 
самих объектов и адреса их полей. Проверьте работу метода* **volume**.
*Найдите размер объектов. Нарисуйте расположение полей объектов в памяти.*

*В отчет запишите выводы.*

**Решение:**

`main.cpp`:
```cpp
#include <iostream>
#include "extbox.cpp"

int main() {
    box a(10, 8, 5);
    extbox b(10, 8, 5, 2);

    box *x = new box(10, 8, 5);
    extbox *y = new extbox(10, 8, 5, 2);

    std::cout << "&a: " << &a << " size = " << sizeof(a) << std::endl;
    a.addr();

    std::cout << "&b: " << &b << " size = " << sizeof(b) << std::endl;
    b.addr();

    std::cout << "&x: " << x << " size = " << sizeof(*x) << std::endl;
    x->addr();

    std::cout << "&y: " << y << " size = " << sizeof(*y) << std::endl;
    y->addr();

    std::cout << "a.volume = " << a.volume() << std::endl;
    std::cout << "b.volume = " << b.volume() << std::endl;
    std::cout << "x->volume = " << x->volume() << std::endl;
    std::cout << "y->volume = " << y->volume() << std::endl;

    delete x;
    delete y;

    return 0;
}
```

Расположение полей в памяти:

![Расположение полей в памяти](03/memory.jpg)

Выводы:
* Объект `extbox` начинается ровно с полей базового класса `box`, а его собственное поле `thickness` дописывается следом в конец.
* Адрес самого объекта совпадает с адресом его первого поля `length`.
* Объекты `a` и `b` лежат на стеке рядом друг с другом, а `x` и `y` выделены в куче по другим адресам.

![Скриншот](03/Снимо.PNG)

### Задание 4 **(2)**

*Измените создание одного из объектов* **extbox** *так, чтобы он создавался в куче в куче через указатель на* **box**.
```
box *y = new extbox(10, 6, 3, 1);
```
*Найдите объемы коробок, используя метод* **volume**. *Проверьте, какие из методов были вызваны.*

*Как компилятор определяет из какого класса следует вызвать метод?*

*В отчет запишите выводы.*

**Решение:**

`main.cpp`:
```cpp
#include <iostream>
#include "extbox.cpp"

int main() {

    box *x = new box(10, 8, 5);
    box *y = new extbox(10, 8, 5, 2);

    std::cout << "&x: " << x << " size = " << sizeof(*x) << std::endl;
    x->addr();

    std::cout << "&y: " << y << " size = " << sizeof(*y) << std::endl;
    y->addr();
    std::cout << "x->volume = " << x->volume() << std::endl;
    std::cout << "y->volume = " << y->volume() << std::endl;

    delete x;
    delete y;

    return 0;
}
```

Выводы:
* Оба указателя `x` и `y` имеют тип `box*`, поэтому для обоих вызвался метод `box::volume`, и оба раза вывелось `400`, а не `24`.
* Для обычных невиртуальных методов компилятор выбирает нужную функцию ещё на этапе компиляции по типу самого указателя `box*`, а не по реальному объекту в памяти.
* Оператор `sizeof(*y)` тоже смотрит на тип указателя и показывает 24 байта вместо 32.

![Скриншот](04/Снимок.PNG)

### Задание 5 **(2)**

*Измените класс* **box** *из предыдущего задания, сделав метод* **volume** *виртуальным.*

* *Проверьте, как изменились адреса объектов* **box** и **extbox** *и адреса их полей. 
Изменился ли размер объектов?*

* *Нарисуйте расположение полей объектов в памяти.*

* *Проверьте изменился ли вызываемый метод* **volume**.

*В отчет запишите выводы.*

**Решение:**

`box.cpp`:
```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double len, double wid, double hei) : length(len), width(wid), height(hei) {}

    virtual double volume();
    virtual void addr();
    virtual void print();
};
```

`main.cpp`:
```cpp
#include <iostream>
#include "extbox.cpp"

int main() {
    box *x = new box(10, 8, 5);
    box *y = new extbox(10, 8, 5, 2);

    std::cout << "&x: " << x << " size = " << sizeof(*x) << std::endl;
    x->addr();

    std::cout << "&y: " << y << " size = " << sizeof(*y) << std::endl;
    y->addr();
    std::cout << "x->volume = " << x->volume() << std::endl;
    std::cout << "y->volume = " << y->volume() << std::endl;

    delete x;
    delete y;

    return 0;
}
```

Расположение полей в памяти:

![Расположение полей в памяти](05/memory.jpg)

Выводы:
* Размер каждого объекта увеличился на 8 байт, потому что в начало объекта добавился скрытый указатель на таблицу виртуальных методов `vptr`. Из-за этого первое поле `length` теперь смещено на +8 байт от адреса самого объекта.
* Вызываемый метод `volume` изменился: в классе `box` метод теперь виртуальный, поэтому даже при вызове через указатель `box *y` определяется реальный тип `extbox` и вызывается `extbox::volume`, результат стал `24`, а размер объекта `extbox` вырос с 32 до 40 байт.

![Скриншот](05/Снимок.PNG)

### Задание 6 **(3)**

*Напишите программу, в которой будет создаваться вектор из 8 объектов классов* **box** и **extbox**. 
*В векторе должны храниться указатели на объекты различных классов. Далее требуется упорядочить коробки
в векторе по возрастанию их объема.* *После сортировки программа должна выводить размеры коробок.*

**Решение:**

`main.cpp`:
```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include "extbox.cpp"

int main() {
    std::vector<box*> boxes = {
        new box(10, 8, 5),
        new extbox(10, 8, 5, 2),
        new box(3, 4, 5),
        new extbox(8, 6, 4, 1),
        new box(12, 10, 4),
        new extbox(12, 10, 6, 1),
        new box(2, 3, 4),
        new extbox(7, 7, 7, 1)
    };

    std::sort(boxes.begin(), boxes.end(), [](box* a, box* b) {
        return a->volume() < b->volume();
    });

    for (box* b : boxes) {
        b->print();
        std::cout << " | volume = " << b->volume() << std::endl;
    }

    for (box* b : boxes) {
        delete b;
    }
    return 0;
}
```

Благодаря виртуальным методам `volume()` и `print()` вектор `std::vector<box*>` может хранить указатели на оба класса и сортировать коробки по их реальному объёму.

![Скриншот](06/Снимок.PNG)

### Задание 7 **(4)**

*Запишите класс* **contents** *с полями* **price** и
**fragility**. *Добавьте в класс инициализирующий конструктор и виртуальный метод* **delivery_price**. *Реализация 
метода может быть произвольной, но при этом она должна разумно следовать из названия.*
*Добавьте метод* **addr**, *работающий как в предыдущих заданиях*.

* *Создайте класс* **package**, *унаследовав его от классов* **extbox** и **contents**.
*Добавьте в класс инициализирующий конструктор.*
*Переопределите метод* **delivery_price**, *чтобы учесть размеры коробки.*
*Переопределите метод* **addr**, *чтобы он выводил все адреса полей посылки.*

* *Создайте объект класса* **package** *в куче и на стеке. Выведите адреса полей.
Найдите размер объекта. Нарисуйте расположение полей объекта в памяти.*

* *Создайте три указателя типа* **box**, **extbox**, **contents** *и присвойте им
указатель на созданный объект типа* **package**. *Выведите адреса, хранящиеся в указателях.*

* *Поясните, какие сложности могут возникнуть с реализацией множественного наследования в эффективном компилируемом языке, таком как С++*

*В отчет запишите выводы.*

**Решение:**

`contents.cpp`:
```cpp
#pragma once
#include <iostream>

class contents {
protected:
    double price;
    double fragility;
public:
    contents(double p, double f) : price(p), fragility(f) {}
    virtual ~contents() {}

    virtual double delivery_price() {
        return price * 0.05 + fragility * 100;
    }
    virtual void addr() {
        std::cout << "price:  " << &price << std::endl;
        std::cout << "fragil: " << &fragility << std::endl;
    }
};
```

`package.cpp`:
```cpp
#pragma once
#include <iostream>
#include "extbox.cpp"
#include "contents.cpp"

class package : public extbox, public contents {
public:
    package(double len, double wid, double hei, double thick, double p, double f)
        : extbox(len, wid, hei, thick), contents(p, f) {}

    double delivery_price() override {
        return contents::delivery_price() + box::volume() * 0.5;
    }
    void addr() override {
        extbox::addr();
        contents::addr();
    }
};
```

`main.cpp`:
```cpp
#include <iostream>
#include "package.cpp"

int main() {
    package p1(10, 8, 5, 1, 1000, 2);
    std::cout << "Stack &p1 = " << &p1 << ", sizeof = " << sizeof(p1) << std::endl;
    p1.addr();
    std::cout << "delivery_price = " << p1.delivery_price() << std::endl;

    package *p2 = new package(12, 6, 4, 1, 2000, 1);
    std::cout << std::endl;
    std::cout << "Heap p2 = " << p2 << ", sizeof = " << sizeof(*p2) << std::endl;
    p2->addr();

    box *pb = p2;
    extbox *pe = p2;
    contents *pc = p2;
    std::cout << std::endl;
    std::cout << "Pointers:" << std::endl;
    std::cout << "box*:      " << pb << std::endl;
    std::cout << "extbox*:   " << pe << std::endl;
    std::cout << "contents*: " << pc << std::endl;

    delete p2;
    return 0;
}
```

Расположение полей в памяти:

![Расположение полей в памяти](07/memory.jpg)

Выводы:
* Указатели `box*` и `extbox*` хранят адрес начала объекта `package`, а указатель `contents*` автоматически сдвигается на +40 байт, прямо на начало подобъекта `contents`.
* При множественном наследовании в C++ у объекта появляется несколько таблиц виртуальных методов, при приведении типов компилятору приходится сдвигать адрес указателя, а также возможен конфликт имён и проблема ромба, если у предков есть общий базовый класс.

![Скриншот](07/Снимок.PNG)

### Задание 8 **(3)**

*Напишите программу, в которой объявите вектор из указателей типа* **box**. *Создайте несколько объектов разных типов*
**box**, **extbox**, **package** *и занесите указатели на них в вектор.
Напишите программу, которая найдет количество объектов каждого из типов в векторе.*

*В отчет запишите пояснения к работе программы.*

**Решение:**

`main.cpp`:
```cpp
#include <iostream>
#include <vector>
#include "package.cpp"

int main() {
    std::vector<box*> items = {
        new box(10, 8, 5),
        new extbox(10, 8, 5, 1),
        new package(10, 8, 5, 1, 500, 2),
        new box(4, 3, 2),
        new package(6, 5, 4, 1, 300, 1),
        new extbox(8, 6, 4, 1)
    };

    int box_cnt = 0, ext_cnt = 0, pkg_cnt = 0;
    for (box* item : items) {
        if (dynamic_cast<package*>(item)) {
            pkg_cnt++;
        } else if (dynamic_cast<extbox*>(item)) {
            ext_cnt++;
        } else {
            box_cnt++;
        }
    }

    std::cout << "box:     " << box_cnt << std::endl;
    std::cout << "extbox:  " << ext_cnt << std::endl;
    std::cout << "package: " << pkg_cnt << std::endl;

    for (box* item : items) {
        delete item;
    }
    return 0;
}
```

Для определения реального типа объекта по указателю `box*` используется оператор `dynamic_cast`. Важно сначала проверять самый младший класс `package`, затем `extbox`, и только потом считать оставшиеся объекты классом `box`, так как `package` является наследником `extbox` и тоже прошёл бы проверку `dynamic_cast<extbox*>`.

![Скриншот](08/Снимок.PNG)

## Дополнительные задания

### Задание 1 **(2)**

*Напишите программу  в которой будет объявляться объект класса* **string**
*стандартной библиотеки. Выведите адрес самого объекта и первого символа этой строки.
Сравните адреса. Дайте объяснение полученным результатам.*

**Решение:**

`main.cpp`:
```cpp
#include <iostream>
#include <string>

int main() {
    std::string s1 = "привет";
    std::string s2 = "языки программирования";

    std::cout << "Short string:" << std::endl;
    std::cout << "&s1:    " << &s1 << std::endl;
    std::cout << "&s1[0]: " << (void*)&s1[0] << std::endl;

    std::cout << std::endl;
    std::cout << "Long string:" << std::endl;
    std::cout << "&s2:    " << &s2 << std::endl;
    std::cout << "&s2[0]: " << (void*)&s2[0] << std::endl;

    return 0;
}
```

Для короткой строки `s1` адрес первого символа `&s1[0]` отличается от адреса самого объекта `&s1` всего на 16 байт, потому что короткие строки до 15 байт хранятся прямо внутри объекта на стеке без выделения памяти в куче. А длинная строка `s2` внутрь объекта не помещается, поэтому её символы выделяются отдельно в куче и адрес первого символа совсем другой.

![Скриншот](dop01/Снимок.PNG)
