#include "Bird.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

namespace zoo {
namespace {

void validateWingspan(double wingspanMeters) {
    if (!std::isfinite(wingspanMeters) || wingspanMeters <= 0.0) {
        throw std::invalid_argument("Wingspan must be finite and positive");
    }
}

} // namespace

Bird::Bird(const std::string& name, 
    int age, 
    const std::string& species,
    bool canFly, 
    double wingspanMeters)
    
    : Animal(name, age, species), 
    canFly_(canFly), 
    wingspanMeters_(wingspanMeters) {
    validateWingspan(wingspanMeters);
    std::cout << "Bird constructed: " << getName() << '\n';
}

Bird::Bird(const Bird& other)
    : Animal(other), canFly_(other.canFly_), wingspanMeters_(other.wingspanMeters_) {
    std::cout << "Bird copy-constructed: " << getName() << '\n';
}

Bird::~Bird() {
    std::cout << "Bird destructed: " << getName() << '\n';
}

bool Bird::getCanFly() const { 
    return canFly_; 
}

double Bird::getWingspanMeters() const { 
    return wingspanMeters_; 
}

void Bird::setCanFly(bool canFly) { 
    canFly_ = canFly; 
}

void Bird::setWingspanMeters(double wingspanMeters) {
    validateWingspan(wingspanMeters);
    wingspanMeters_ = wingspanMeters;
}

std::string Bird::makeSound() const {
    if (canFly_) {
        return "Tweet tweet!";
    } 
return "Squawk!"; 
}

std::string Bird::getAnimalType() const { 
    return "Bird"; 
}

std::string Bird::getDiet() const { 
    return "Seeds and insects"; 
}

std::unique_ptr<Animal> Bird::clone() const { 
    return std::make_unique<Bird>(*this); 
}

} // namespace zoo
