#include "LabCatalog.h"
#include "LabPc.h"
#include "Money.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <vector>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Money a(150, 50);
    Money b(49, 75);
    std::cout << "[1] Арифметика Money:\n"
        << "    a = " << a << ", b = " << b << '\n'
        << "    a + b = " << (a + b) << ", a - b = " << (a - b)
        << ", a * 2 = " << (a * 2) << ", 2 * b = " << (2 * b)
        << ", -b = " << (-b) << "\n\n";

    const LabPc sample{ "INV-101", "Dell OptiPlex 7090", "Core i7-11700", 32, Money(18450, 0) };
    std::cout << "[2] Потокове виведення (operator<<) та відновлення прапорців:\n"
        << "    " << sample << " | число після потоку: " << 42 << "\n\n";

    LabCatalog catalog;
    catalog.addPc({ "INV-103", "HP Z2 G8", "Xeon W-1370", 64, Money(34200, 50) });
    catalog.addPc({ "INV-101", "Dell OptiPlex 7090", "Core i7-11700", 32, Money(18450, 0) });
    catalog.addPc({ "INV-104", "Acer Veriton X", "Core i5-12400", 16, Money(12900, 25) });
    catalog.addPc({ "INV-102", "Lenovo ThinkCentre M75q", "Ryzen 5 PRO 5650GE", 16, Money(14100, 80) });
    catalog.addPc({ "INV-101", "Dell OptiPlex 7090", "Core i7-11700", 32, Money(18450, 0) });

    std::vector<LabPc> sorted_pcs = catalog.items();
    std::sort(sorted_pcs.begin(), sorted_pcs.end());

    std::cout << "[3] Відсортований каталог ПК (std::sort):\n";
    for (const auto& pc : sorted_pcs) {
        std::cout << "    " << pc << '\n';
    }

    std::set<LabPc> pc_set(catalog.items().begin(), catalog.items().end());
    std::cout << "\n[4] Перевірка унікальності та загальної вартості:\n"
        << "    Елементів у std::vector: " << catalog.items().size()
        << ", унікальних у std::set: " << pc_set.size() << '\n'
        << "    Загальна залишкова балансова вартість (std::accumulate): "
        << catalog.totalResidualValue() << "\n\n";

    std::cout << "[5] Перевірка захисту від некоректного вводу (operator>>):\n";
    std::istringstream bad_input("\"INV-999\" \"HP ProDesk\" \"Core i5\" NOT_AN_INT 500.00");
    LabPc target{ "INV-001", "Keep Me", "Ryzen 3", 8, Money(5000, 0) };
    if (!(bad_input >> target)) {
        std::cout << "    Помилка формату при читанні; попередній об'єкт збережено: "
            << target << "\n\n";
    }

    std::cout << "[6] Цикл запису та відновлення каталогу з файлу catalog.txt:\n";
    const char* filename = "catalog.txt";
    {
        std::ofstream out(filename);
        catalog.save(out);
    }

    LabCatalog restored;
    {
        std::ifstream in(filename);
        restored.load(in);
    }

    const bool equal_items = std::equal(
        catalog.items().begin(), catalog.items().end(),
        restored.items().begin(), restored.items().end()
    );

    if (equal_items && catalog.items().size() == restored.items().size()) {
        std::cout << "    Результат: каталог відновлено без втрат\n";
    }
    else {
        std::cout << "    Результат: помилка відновлення каталогу\n";
    }

    return 0;
}