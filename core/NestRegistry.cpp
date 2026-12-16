#include "NestRegistry.h"

int NestRegistry::nextId_ = 1;

NestRegistry::NestRegistry() = default;

std::variant<Nest, RefusalReason>
NestRegistry::registerNest(const std::string& species,
                           const std::string& location,
                           int eggs) {
    if (location.empty())
        return RefusalReason::EmptyLocation;

    for (const auto& existing : repo_.all())
        if (existing.location() == location)
            return RefusalReason::DuplicateLocation;

    int id = nextId_++;
    Nest n(id, species, location, eggs);   // lança InvalidNestException se eggs < 0
    repo_.add(n);
    return n;
}