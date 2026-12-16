#pragma once
#include "Nest.h"
#include "Repository.h"
#include "RefusalReason.h"
#include <variant>

class NestRegistry {
    Repository<Nest> repo_;
    static int nextId_;

public:
    NestRegistry();

    std::variant<Nest, RefusalReason>
    registerNest(const std::string& species,
                 const std::string& location,
                 int eggs);

    const Repository<Nest>& repository() const { return repo_; }
    static int nextId() { return nextId_; }
};