#!/bin/bash

if [ $# -eq 0 ]; then
    echo "Ошибка: не передано ни одного аргумента."
    exit 1
fi

sum=0
count=$#

for num in "$@"
do
    sum=$((sum + num))
done

average=$(echo "scale=2; $sum / $count" | bc)

echo "Количество аргументов: $count"
echo "Среднее арифметическое: $average"
