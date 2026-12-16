#include "Nest.h"
#include "NestException.h"
#include <utility>

Nest::Nest(int id, std::string species, std::string location, int eggs)
    : id_(id), species_(std::move(species)),
      location_(std::move(location)), eggs_(eggs) {
    if (this->eggs_ < 0)
        throw InvalidNestException("Ovos negativos.", this->eggs_);
    if (this->location_.empty())
        throw NestException("Localizacao vazia.");
}

std::string Nest::summary() const {
    return std::to_string(id_) + " | " + species_ + " | " + location_ +
           " | ovos=" + std::to_string(eggs_);
}