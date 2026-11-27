# Лабораторна № 3 — склад автозапчастин, варіант 2
Тітаренко Артем. C++17, CMake 3.16+, GCC/Clang. Для Windows — WSL.

Клас Part: незмінний артикул, назва, ціна в євроцентах, кількість.
Клас Mechanic: незмінний табельний номер, ім'я, оформлені одиниці.
Ціна зберігається цілим числом, щоб не округляти грошові значення.
Учасник оформлює видачу через issue(Part&, int).
Конструктори з одним параметром, у тому числі копіювальні, explicit.
Копії створюються прямою ініціалізацією; окреме журналювання копій
потрібне для правильного підрахунку об'єктів при роботі std::vector.
Через const-поля присвоєння об'єктів не підтримується.

## Зібрати та запустити фінальну програму
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON
cmake --build build -j2
ctest --test-dir build --output-on-failure
./build/lifetime_demo 2> lifetime.log
```
Журнал пишеться в std::clog (stderr), звичайні результати — у stdout.
Фінальний рядок: Part dtor GLOBAL live=0.
На MSVC застосовуються /W4 /utf-8; наведена конфігурація санітайзерів
призначена для GCC/Clang. doctest 2.4.11 включено; мережа не потрібна.

## Навмисний витік — окрема експериментальна ціль
```sh
cmake -S . -B build-exp -DENABLE_SANITIZERS=ON -DBUILD_LEAK_EXPERIMENT=ON
cmake --build build-exp -j2
ASAN_OPTIONS=detect_leaks=1 ./build-exp/lifetime_leak_demo 2> leak.log
```
У цьому режимі DYNAMIC створено через new без delete. Очікується
діагностика витоку; ненульовий код завершення цього експерименту нормальний.
Фінальна lifetime_demo натомість використовує std::make_unique.

## Обмеження перевірки в середовищі підготовки
LeakSanitizer завершився повідомленням про несумісність із ptrace.
Тому автоматичне виявлення витоку не підтверджено. Реальний вивід є
в docs/sanitizer_environment.txt; очікувану діагностику не видаємо за факт.
Для запуску тестів і збору журналів тут використано:
```sh
ASAN_OPTIONS=detect_leaks=0 ctest --test-dir build --output-on-failure
ASAN_OPTIONS=detect_leaks=0 ./build/lifetime_demo 2> lifetime.log
```
Це вимикає лише LeakSanitizer; ASan та UBSan залишаються активними.
На локальному Linux/WSL повторіть експеримент із detect_leaks=1.

## Експеримент із порядком ініціалізації
```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -fsyntax-only experiments/reorder_warning.cpp
```
Файл навмисно викликає -Wreorder і не входить до фінального збирання.
Правильні конструктори мають порядок зі списку оголошення полів.

## Де шукати результати
- src/: part.h/.cpp, mechanic.h/.cpp, lifetime_demo.cpp.
- tests/parts_test.cpp: 20 тестів doctest.
- docs/tests.md: перелік сценаріїв; ctest_output.txt: фактичний результат.
- docs/prediction_*.txt: передбачення, записані до запуску.
- docs/lifetime_before.log: навмисно втрачено один об'єкт (live=1).
- docs/lifetime_after.log: після виправлення (live=0).
- docs/lifetime_explained.md: пояснення кожного рядка.
- docs/reorder_warning.txt: реальна діагностика -Wreorder.
- docs/explicit_check.txt: пряме створення та відхилені перетворення.
- docs/build_output.txt: чисте фінальне збирання.
- docs/commit.txt: повний хеш фінального локального коміту.
- lab03.bundle: локальна гілка lab03 з історією, без віддаленої публікації.

Відновити Git-репозиторій можна командою:
```sh
git clone lab03.bundle lab03_repository
```
Якщо вже є навчальний репозиторій, перенесіть проєкт у його гілку lab03,
повторіть перевірки та опублікуйте власний коміт для здачі.
