# Лабораторная работа №4: Полиморфизм и наследование

- **Вариант:** 7
- **Мир:** G. Транспорт (`Car`, `Train`, `Plane`)
- **Индивидуальное задание:** базовый вариант
- **Стандарт языка:** C++20

---

## Структура проекта

```text
lab4/
├── CMakeLists.txt                  # Сборка библиотеки, приложения и тестов
├── README.md                       # Описание контракта и инструкция по сборке
├── include/
│   ├── Transport.h                 # Абстрактный базовый класс и операторы <<, >>, ==, !=
│   ├── Car.h                       # Класс автомобиля
│   ├── Train.h                     # Класс поезда
│   ├── Plane.h                     # Класс самолёта
│   └── TransportCollection.h       # Полиморфная коллекция
├── src/
│   ├── Transport.cpp               # Реализация свободных операторов базового класса
│   ├── Car.cpp                     # Реализация класса Car
│   ├── Train.cpp                   # Реализация класса Train
│   ├── Plane.cpp                   # Реализация класса Plane
│   ├── TransportCollection.cpp     # Реализация коллекции TransportCollection
│   └── main.cpp                    # Демонстрационная программа
└── tests/
    └── tests.cpp                   # 12 тестов Google Test
```

---

## Контракт классов

### Иерархия транспорта

| Класс | Поля | Допустимые значения (инварианты) | Формула `metric()` | Тип-специфичный метод |
| :--- | :--- | :--- | :--- | :--- |
| `Transport` *(абстрактный)* | — | — | Чисто виртуальный (`= 0`) | — |
| `Car` | `seats_`, `range_`, `fuel_`, `electric_` | `seats >= 0`, `range >= 0`, `fuel > 0` | `seats * range / fuel` | `bool isElectric() const` |
| `Train` | `seats_`, `range_`, `energy_`, `speed_` | `seats >= 0`, `range >= 0`, `energy > 0`, `speed >= 0` | `seats * range / energy` | `bool isHighSpeed() const` (`speed > 200`) |
| `Plane` | `seats_`, `range_`, `fuel_`, `jet_` | `seats >= 0`, `range >= 0`, `fuel > 0` | `seats * range / fuel` | `bool isJet() const` |

### Интерфейс базового класса и коллекции

| Компонент | Основные методы и операторы |
| :--- | :--- |
| `Transport` | `virtual ~Transport()`, `metric() = 0`, `print(os) = 0`, `read(is) = 0`, `clone() = 0`, `virtual name()`, `explicit operator double()` |
| Свободные операторы | `operator<<(os, const Transport&)`, `operator>>(is, Transport&)`, `operator==`, `operator!=` (точность `kEps = 1e-6`) |
| `TransportCollection` | Правило пяти, `add(Transport*)`, `removeAt(index)`, `clear()`, `size()`, `empty()`, `operator[](index)`, `totalMetric()` |

---

## Обоснование решений

1. **Виртуальность методов и выбор сигнатур**:
   - **Виртуальный деструктор `virtual ~Transport() = default`** — гарантирует корректный вызов деструктора производного класса при удалении объекта через указатель `Transport*`.
   - **Чисто виртуальные методы (`= 0`)**: `metric()`, `print()`, `read()`, `clone()` — не имеют осмысленной реализации в абстрактном транспорте и обязаны определяться в каждом наследнике.
   - **Виртуальные методы с реализацией**: `virtual ~Transport()` и `virtual const char* name() const` (по умолчанию возвращает `"Transport"`, в наследниках переопределяется через `override` на `"Car"`, `"Train"`, `"Plane"`).
   - **Невиртуальные методы и операторы**: `explicit operator double() const` вызывает виртуальный `metric()`; свободные `operator<<` и `operator>>` делегируют виртуальным `print()` и `read()`; `operator==` и `operator!=` сравнивают метрики с точностью `kEps = 1e-6`.
   - Копирование и перемещение в `Transport` сделаны `protected`, чтобы запретить срезку объектов через ссылки на базовый класс.

2. **Const-корректность**:
   - Методы, не изменяющие состояние объекта (`metric()`, `name()`, `print()`, `clone()`, `operator double()`, геттеры, `isElectric()`, `isHighSpeed()`, `isJet()`, `size()`, `empty()`, `totalMetric()`), помечены `const`.
   - Методы `read()`, `add()`, `removeAt()`, `clear()` меняют состояние объекта или коллекции и не помечены `const`.

3. **Владение памятью**:
   - `TransportCollection` единолично владеет всеми добавленными объектами `Transport*` в собственном динамическом массиве `Transport** data_`.
   - Реализовано полное **правило пяти**: деструктор удаляет каждый объект (`delete data_[i]`) и массив (`delete[] data_`), конструктор копирования создаёт глубокие копии через `clone()`, копирующее присваивание использует `swap`, перемещающие операции передают указатель на буфер без копирования.

---

## Формат ввода и вывода

- **Ввод (`read` / `operator>>`)**: значения полей через пробел в порядке таблицы варианта (логические поля `electric` и `jet` вводятся как `0`/`1` и нормализуются к `bool`):
  - `Car`: `seats range fuel electric` (пример: `5 600 40 1`)
  - `Train`: `seats range energy speed` (пример: `400 1000 500 250`)
  - `Plane`: `seats range fuel jet` (пример: `180 5000 15000 1`)
- **Вывод (`print` / `operator<<`)**: имя класса, поля в том же порядке и значение `metric()`:
  - `Car: seats=5 range=600 fuel=40 electric=1 metric=75`
  - `Train: seats=400 range=1000 energy=500 speed=250 metric=800`
  - `Plane: seats=180 range=5000 fuel=15000 jet=1 metric=60`

---

## Чек-лист контракта

- [x] базовый класс абстрактный (есть хотя бы одна чисто виртуальная функция);
- [x] у базового класса виртуальный деструктор;
- [x] общие методы объявлены `virtual`, переопределения помечены `override`;
- [x] методы, не меняющие объект, помечены `const`;
- [x] `operator<<` и `operator>>` — свободные функции, делегируют виртуальным методам;
- [x] `operator double` возвращает `metric()`;
- [x] `operator==` сравнивает метрику с точностью `eps`;
- [x] у каждого наследника есть тип-специфичный метод;
- [x] коллекция хранит указатели на базовый класс и корректно удаляет объекты;
- [x] описано, кто владеет объектами и почему;
- [x] при выборе собственного массива реализованы конструктор копирования, оператор присваивания и деструктор;
- [x] нет срезки объектов: полиморфные объекты передаются по ссылке или указателю;
- [x] формат `print` и `read` согласован.

---

## Сборка и запуск

```bash
# Обычная сборка
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/lab_04

# Сборка с санитайзерами (ASan + UBSan)
cmake -B build-asan -DENABLE_SANITIZERS=ON
cmake --build build-asan
ctest --test-dir build-asan --output-on-failure
./build-asan/lab_04
```
