FROM gcc:12

# Устанавливаем зависимости для документации
RUN apt-get update && apt-get install -y doxygen graphviz make && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Копируем исходники
COPY . .

# Сборка внутри контейнера
RUN make clean && make all

# Генерация документации
RUN doxygen Doxyfile || true

# Запуск тестов и матрицы по умолчанию
CMD ["./matrix_app"]
