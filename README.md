# tape_sorter
Приложуха для сортировки `int32_t` чисел с входной ленты на выходную.

## Сборка без тестов

```bash
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build
```

Запуск:

```bash
./build/tape_sort input.bin output.bin config.txt
```

## Сборка с тестами

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Ручная проверка

```bash
python3 scripts/generate_binary_input.py input.bin 10000 42
./build/tape_sort input.bin output.bin config.txt
python3 scripts/check_binary_sorted.py input.bin output.bin
```
