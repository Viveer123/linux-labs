#!/bin/bash
# task02_info.sh — ЛР #22, задание 2: размеры и форматы файлов всех стадий сборки
set -eu
cd "$(dirname "$0")"

REPORT="task02_report.txt"
BINS="task02 task02_newprog task02_execve2 task02_execve3 task02_forkexec"

# если сборки ещё нет — собираем проект по стадиям
if [ ! -f task02.i ]; then
    echo "Файлов сборки нет -> запускаю make"
    make
fi

{
    echo "===== ОТЧЁТ ПО СБОРКЕ Task02 (ЛР #22, задание 2) ====="
    echo "Дата:    $(date)"
    echo "Каталог: $(pwd)"
    echo
    echo "--- 1. Исходные файлы (.c) ---"
    ls -l *.c
    echo
    echo "--- 2. Препроцессор (.i) ---"
    ls -l *.i
    echo
    echo "--- 3. Ассемблер (.s) ---"
    ls -l *.s
    echo
    echo "--- 4. Объектные файлы (.o) ---"
    ls -l *.o
    echo
    echo "--- 5. Исполняемые файлы ---"
    ls -l $BINS
    echo
    echo "--- 6. Форматы файлов (команда file) ---"
    file *.c *.i *.s *.o $BINS
    echo
    echo "--- 7. Количество строк (.c / .i / .s) ---"
    wc -l *.c *.i *.s
    echo
    echo "--- 8. Свой код внутри файлов препроцессора (.i) ---"
    for f in *.i; do
        echo "### $f — где начинается main():"
        grep -n "int main" "$f" || true
        echo "### $f — хвост файла (собственно код программы):"
        tail -n 20 "$f"
        echo
    done
} | tee "$REPORT"

echo
echo "Отчёт сохранён: $(pwd)/$REPORT"
