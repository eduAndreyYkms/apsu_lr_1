# ЛР 1 — вариант 9: детектор 01010

Автомат Мили распознаёт перекрывающиеся вхождения слова `01010`. Дополнительный
автомат считает число единиц по модулю 6. Обе реализации — таблицы переходов ISO C90.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
./build/isaev_detector 0101010
```

См. [отчёт](docs/REPORT.md), [`machine.fsm`](machine.fsm) и исходники `src/`.
Ветвь лабораторной предлагается к слиянию в `main` через Pull Request.
