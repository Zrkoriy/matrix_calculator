Конечно 👍
Вот полностью готовый `README.md`, который можно целиком скопировать и вставить в файл без доработок.

---

```markdown
# 📘 Matrix Calculator (Лабораторная работа №2)

## 📖 Описание
Проект реализует библиотеку для работы с матрицами на языке **C++17**.
Реализованы базовые операции и дополнительное задание:

- Создание и освобождение памяти (`create_matrix`, `free_matrix`)
- Инициализация матрицы из массива (`matrix_from_array`)
- Печать матрицы (`print_matrix`)
- Сложение матриц (`matrix_add`)
- Умножение матриц (`matrix_multiply`)
- Транспонирование (`matrix_transpose`)
- Вычисление определителя (`matrix_determinant`)
- Нахождение обратной матрицы (`matrix_inverse`)
- ➕ **Доп. задание №1:** сумма всех элементов (`matrix_sum`)

Проект снабжён:
- Unit-тестами (`test_app`)
- Документацией (**Doxygen**)
- Проверкой утечек памяти (**valgrind**)
- Поддержкой Docker
- CI на GitHub Actions

---

## 📂 Структура проекта

```

matrix_calculator/
├── src/
│   ├── matrix.h       # Заголовочный файл библиотеки
│   ├── matrix.cpp     # Реализация функций
│   ├── main.cpp       # Демонстрационное приложение
│   └── test.cpp       # Unit-тесты
├── Makefile           # Сборка проекта
├── Dockerfile         # Docker-образ
├── Doxyfile           # Конфигурация Doxygen
├── .github/workflows/ci.yml  # GitHub Actions
└── README.md          # Документация

````

---

## ⚙️ Установка зависимостей

На **Ubuntu/Debian**:

```bash
sudo apt-get update
sudo apt-get install -y g++ make doxygen graphviz valgrind docker.io
````

---

## 🛠️ Сборка и запуск

### Сборка

```bash
make all
```

Будут собраны:

* `matrix_app` — демонстрация
* `test_app` — тесты

### Запуск демо

```bash
./matrix_app
```

### Запуск тестов

```bash
./test_app
```

---

## 🔍 Проверка памяти

```bash
valgrind --leak-check=full ./test_app
```

В конце должно быть:

```
All heap blocks were freed -- no leaks are possible
```

---

## 📚 Документация (Doxygen)

Генерация:

```bash
make doc
```

Результат будет в:

```
docs/html/index.html
```

Открыть:

```bash
xdg-open docs/html/index.html
```

---

## 🐳 Docker

Сборка:

```bash
docker build -t matrix-calculator .
```

Запуск:

```bash
docker run --rm matrix-calculator
```

Интерактивный режим:

```bash
docker run -it --rm matrix-calculator bash
```

---

## 🤖 CI

Workflow `.github/workflows/ci.yml` запускается при `push`/`pull request` и выполняет:

1. Сборку проекта
2. Прогон тестов
3. Генерацию документации

---

## 📌 Пример вывода `matrix_app`

```
Matrix A:
[   1.0000    2.0000    3.0000]
[   4.0000    5.0000    6.0000]

Matrix B:
[   7.0000    8.0000    9.0000]
[  10.0000   11.0000   12.0000]

A + B:
[   8.0000   10.0000   12.0000]
[  14.0000   16.0000   18.0000]

Transpose of A (A^T):
[   1.0000    4.0000]
[   2.0000    5.0000]
[   3.0000    6.0000]

Matrix D:
[   1.0000    2.0000]
[   3.0000    4.0000]
[   5.0000    6.0000]

A * D:
[  22.0000   28.0000]
[  49.0000   64.0000]

Matrix F:
[   4.0000    7.0000]
[   2.0000    6.0000]
det(F) = 10

Inverse of F:
[   0.6000   -0.7000]
[  -0.2000    0.4000]

Sum of elements in A = 21
