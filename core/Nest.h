#pragma once
#include <string>

class Nest {
    int id_;
    std::string species_;
    std::string location_;
    int eggs_;

public:
    Nest(int id, std::string species, std::string location, int eggs);

    int id() const { return id_; }
    const std::string& species() const { return species_; }
    const std::string& location() const { return location_; }
    int eggs() const { return eggs_; }

    void setLocation(const std::string& l) { location_ = l; }
    void setEggs(int e) { eggs_ = e; }

    std::string summary() const;
};