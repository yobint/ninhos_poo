#pragma once
#include <string>

enum class RefusalReason {
    EmptyLocation,
    DuplicateLocation
};

inline std::string toString(RefusalReason r) {
    switch (r) {
    case RefusalReason::EmptyLocation:     return "Localizacao vazia.";
    case RefusalReason::DuplicateLocation: return "Localizacao ja registrada.";
    }
    return "Motivo desconhecido.";
}