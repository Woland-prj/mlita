#!/usr/bin/env bash

TEST_DIR="tests"
EXEC="./build/lab1"

# Existing check
if [[ ! -x "$EXEC" ]]; then
    echo "Исполняемый файл $EXEC не найден!"
    exit 1
fi

# Creates out
OUTPUT_DIR="outputs"
mkdir -p "$OUTPUT_DIR"

for input_file in "$TEST_DIR"/input*.txt; do
    test_name=$(basename "$input_file" .txt)
    output_file="$OUTPUT_DIR/${test_name}_output.txt"

    # Копируем вход в INPUT.TXT
    cp "$input_file" INPUT.TXT

    echo "===== Тест: $test_name ====="
    # Измеряем время выполнения
    /usr/bin/time $EXEC

    # Копируем результат в отдельный файл
    cp OUTPUT.TXT "$output_file"

    echo "Вывод сохранён в: $output_file"
    echo
done