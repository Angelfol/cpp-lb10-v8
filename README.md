# Вариант 8: шаблонный Tuple

Header-only библиотека `tuple_lib` реализует упрощенный аналог `std::tuple` на variadic templates. Непустой `Tuple<Head, Tail...>` хранит первый элемент и рекурсивно наследуется от `Tuple<Tail...>`, а `Tuple<>` является отдельной специализацией для пустого кортежа.

## Возможности

- `Tuple<Types...>` для хранения набора значений разных типов.
- Специализация `Tuple<>` для пустого tuple.
- `get<Index>(tuple)` для доступа к элементу по индексу.
- `make_tuple(args...)` для создания tuple с выводом и decay типов.
- `print_tuple(tuple)` для вывода всех элементов через fold expression.
- `tuple_size_v` и `tuple_element_t` для compile-time информации о типах.

## Пример использования

```cpp
#include "tuple_lib/tuple.h"

#include <iostream>
#include <string>

int main()
{
    tuple_lib::Tuple<int, double, std::string> data(1, 2.5, "text");

    std::cout << tuple_lib::get<0>(data) << '\n';
    tuple_lib::get<2>(data) = "changed";

    auto generated = tuple_lib::make_tuple('A', true, 2026);
    tuple_lib::print_tuple(generated); // (A, 1, 2026)

    tuple_lib::Tuple<> empty;
    tuple_lib::print_tuple(empty); // ()
}
```

Некорректный индекс в `get<Index>` обрабатывается на этапе компиляции через `static_assert`.

## Структура проекта

- `include/tuple_lib/tuple.h` - header-only библиотека.
- `demo/main.cpp` - консольное демонстрационное приложение.
- `tests/tuple_tests.cpp` - набор Google Test тестов.
- `CMakeLists.txt` - цели `demo` и `tests`, подключение Google Test через FetchContent.

## Сборка и запуск

```bash
cmake -S . -B build-codex -DCMAKE_BUILD_TYPE=Debug
cmake --build build-codex
ctest --test-dir build-codex --output-on-failure
```

Запуск демонстрации:

```bash
./build-codex/demo
```

На Windows исполняемый файл может называться `demo.exe`.

## Результаты тестирования

Добавлено 12 unit-тестов. Они проверяют:

- создание пустого, одиночного и многотипного tuple;
- доступ через `head`, `tail` и `get`;
- const-доступ и изменение через ссылку;
- `make_tuple`, печать через fold expression;
- пустые данные;
- default construction;
- move-only типы;
- compile-time traits.

Ожидаемый результат:

```text
100% tests passed
```
