#include "LabPc.h"
#include "Money.h"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <sstream>
#include <vector>

int main() {
    // 1. Комутативність додавання сум
    const Money m1(120, 35);
    const Money m2(80, 65);
    assert((m1 + m2) == (m2 + m1));

    // 2. Узгодженість + та +=
    Money acc = m1;
    acc += m2;
    assert(acc == (m1 + m2));

    // 3. Симетрія множення на ціле та унарний мінус
    assert((m1 * 3) == (3 * m1));
    assert((-m1) == Money(-120, -35));

    // 4. Рефлексивність та симетричність == і !=
    assert(m1 == m1);
    assert((m1 == m2) == (m2 == m1));
    assert((m1 != m2) == !(m1 == m2));

    // 5. Антисиметричність <
    assert(m2 < m1);
    assert(!(m1 < m2));
    assert(!(m1 < m1));

    // 6. Коректність сортування вектора LabPc
    std::vector<LabPc> pcs{
        {"INV-2", "Model B", "CPU 2", 16, Money(1000, 0)},
        {"INV-1", "Model A", "CPU 1", 8,  Money(500, 0)}
    };
    std::sort(pcs.begin(), pcs.end());
    assert(pcs[0].invNumber() == "INV-1");
    assert(pcs[1].invNumber() == "INV-2");

    // 7. Збіг результату operator<< з очікуваним рядком
    std::ostringstream oss;
    oss << Money(123, 45);
    assert(oss.str() == "123.45");

    // 8. Успішне читання коректного рядка і failbit на зіпсованому
    std::istringstream good_iss("\"INV-77\" \"ThinkPad\" \"i7\" 16 999.50");
    LabPc read_pc;
    assert(static_cast<bool>(good_iss >> read_pc));
    assert(read_pc.invNumber() == "INV-77");
    assert(read_pc.residualValue() == Money(999, 50));

    std::istringstream bad_iss("\"INV-77\" \"ThinkPad\" \"i7\" bad_ram 999.50");
    LabPc untouched{ "INV-0", "Init", "CPU", 4, Money(10, 0) };
    assert(!(bad_iss >> untouched));
    assert(bad_iss.fail());
    assert(untouched.invNumber() == "INV-0");

    std::cout << "All 8+ operator checks passed!\n";
    return 0;
}