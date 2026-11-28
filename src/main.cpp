#include "LabCatalog.h"
#include "LabPc.h"
#include "Money.h"

#include <clocale>
#ifdef _WIN32
#include <windows.h>
#endif
#include <algorithm>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <vector>

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    std::setlocale(LC_ALL, ".UTF-8");

    Money a(150, 50);
    Money b(49, 75);
    std::cout << "a + b = " << (a + b) << ", a - b = " << (a - b)
        << ", a * 2 = " << (a * 2) << ", 2 * b = " << (2 * b)
        << ", -b = " << (-b) << '\n';

    // Перевірка відновлення прапорців потоку після виведення Money і LabPc
    const LabPc sample{ "INV-101", "Dell OptiPlex 7090", "Core i7-11700", 32, Money(18450, 0) };
    std::cout << sample << " | raw int after stream: " << 42 << '\n';

    // Вектор, сортування
    LabCatalog catalog;
    catalog.addPc({ "INV-103", "HP Z2 G8", "Xeon W-1370", 64, Money(34200, 50) });
    catalog.addPc({ "INV-101", "Dell OptiPlex 7090", "Core i7-11700", 32, Money(18450, 0) });
    catalog.addPc({ "INV-104", "Acer Veriton X", "Core i5-12400", 16, Money(12900, 25) });
    catalog.addPc({ "INV-102", "Lenovo ThinkCentre M75q", "Ryzen 5 PRO 5650GE", 16, Money(14100, 80) });
    catalog.addPc({ "INV-101", "Dell OptiPlex 7090", "Core i7-11700", 32, Money(18450, 0) });

    std::vector<LabPc> sorted_pcs = catalog.items();
    std::sort(sorted_pcs.begin(), sorted_pcs.end());

    std::cout << "\nВідсортований список ПК:\n";
    for (const auto& pc : sorted_pcs) {
        std::cout << "  " << pc << '\n';
    }

    std::set<LabPc> pc_set(catalog.items().begin(), catalog.items().end());
    std::cout << "Розмір вектора: " << catalog.items().size()
        << ", розмір std::set: " << pc_set.size() << '\n';
    std::cout << "Загальна залишкова балансова вартість: "
        << catalog.totalResidualValue() << '\n';

    // Перевірка operator>> на коректному і зіпсованому рядках
    std::istringstream bad_input("\"INV-999\" \"HP ProDesk\" \"Core i5\" NOT_AN_INT 500.00");
    LabPc target{ "INV-001", "Keep Me", "Ryzen 3", 8, Money(5000, 0) };
    if (!(bad_input >> target)) {
        std::cout << "Помилка формату при читанні LabPc; об'єкт збережено: " << target << '\n';
    }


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
        std::cout << "каталог відновлено без втрат\n";
    }
    else {
        std::cout << "помилка відновлення каталогу\n";
    }

    return 0;
}