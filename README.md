# Лабораторные работы по системам реального времени

Студент: Ишков Вадим

ОС: Windows 11\
IDE: Visual Studio 2022\
Язык: C++20\
Система сборки: CMake

## Список работ

- [] ЛР1 — Разминка с потоками: [проект](lab1/) · [отчёт](lab1/Отчёт_ЛР1.docx)
- [] ЛР2 — What's going on?: [проект](lab2/) · [отчёт](lab2/Отчёт_ЛР2.docx)


## Структура

- `labN/` — проект лабораторной работы (CMake)
- `labN/Отчёт_ЛРN.docx` — отчёт рядом с проектом
- `labN/screenshots/` — скриншоты запусков для отчёта

## Сборка

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

Для отладки используйте `-DCMAKE_BUILD_TYPE=Debug`.
