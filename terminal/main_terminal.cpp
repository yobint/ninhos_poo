#include "NestRegistry.h"
#include "RefusalReason.h"
#include <iostream>

int main() {
    NestRegistry reg;

    for (int i = 0; i < 5; ++i) {
        auto r = reg.registerNest("Caretta caretta", "Praia " + std::to_string(i + 1), i * 10);
        if (std::holds_alternative<Nest>(r)) {
            std::cout << "OK: " << std::get<Nest>(r).summary() << "\n";
        } else {
            std::cout << "RECUSADO: "
                      << toString(std::get<RefusalReason>(r)) << "\n";
        }
    }

    auto bad = reg.registerNest("Chelonia mydas", "", 20);
    if (std::holds_alternative<RefusalReason>(bad))
        std::cout << "RECUSADO: "
                  << toString(std::get<RefusalReason>(bad)) << "\n";

    return 0;
}