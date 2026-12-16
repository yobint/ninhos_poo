#include "NestRegistry.h"
#include "RefusalReason.h"
#include "NestPresenter.h"
#include <iostream>
#include <variant>

class TerminalPresenter : public NestPresenter {
public:
    void present(const std::string& line) override {
        std::cout << line << "\n";
    }
};

int main() {
    NestRegistry reg;
    TerminalPresenter out;

    for (int i = 0; i < 5; ++i) {
        auto r = reg.registerNest("Caretta caretta",
                                  "Praia " + std::to_string(i + 1),
                                  i * 10);
        if (std::holds_alternative<Nest>(r))
            out.present("OK: " + std::get<Nest>(r).summary());
        else
            out.present("RECUSADO: " + toString(std::get<RefusalReason>(r)));
    }

    auto bad = reg.registerNest("Chelonia mydas", "", 20);
    if (std::holds_alternative<RefusalReason>(bad))
        out.present("RECUSADO: " + toString(std::get<RefusalReason>(bad)));

    return 0;
}