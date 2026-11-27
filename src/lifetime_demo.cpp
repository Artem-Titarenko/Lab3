#include "mechanic.h"
#include "part.h"

#include <iostream>
#include <memory>
#include <vector>

namespace {
Part globalPart{"GLOBAL", "Глобальна деталь", 100, 1};

void touchStatic() {
    static Part localStatic{"STATIC", "Локальна статична", 200, 1};
    std::clog << "--- touch static ---\n";
}
}

int main() {
    std::clog << "--- begin main ---\n";
    Part automatic{"AUTO", "Автоматична деталь", 1500, 3};
    touchStatic();
    touchStatic();
    {
        Part inner{"INNER", "Деталь у блоці", 500, 2};
        Mechanic mechanic{7, "Артем"};
        const bool issued = mechanic.issue(inner, 1);
        std::cout << "Видачу оформлено: " << std::boolalpha << issued
                  << "; залишок: " << inner.quantity() << '\n';
    }
#ifdef DEMONSTRATE_LEAK
    // Лише експериментальна ціль: навмисно немає delete.
    Part* leaked = new Part{"DYNAMIC", "Динамічна деталь", 700, 1};
    std::cout << "Артикул: " << leaked->sku() << '\n';
#else
    auto fixed = std::make_unique<Part>(
        "DYNAMIC", "Динамічна деталь", 700, 1);
#endif
    auto owned = std::make_unique<Part>("OWNED", "Керована", 900, 1);
    std::vector<Part> stock;
    // Не перевищуємо місткість: зайвих копій у журналі немає.
    stock.reserve(2);
    stock.emplace_back("VECTOR", "Деталь у векторі", 1200, 1);
    std::cout << "Тимчасовий об'єкт коректний: "
              << Part{"TEMP"}.isValid() << '\n';
    std::clog << "--- end main ---\n";
    return 0;
}
