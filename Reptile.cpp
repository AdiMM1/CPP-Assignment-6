#include "Reptile.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

namespace zoo {
namespace {

void validateLength(double bodyLengthCm) {
    if (!std::isfinite(bodyLengthCm) || bodyLengthCm <= 0.0) {
        throw std::invalid_argument("Body length must be finite and positive");
    }
}

} // namespace

Reptile::Reptile(const std::string& name, 
    int age, 
    const std::string& species,
    bool isVenomous, 
    double bodyLengthCm)
    
    : Animal(name, age, species), 
    venomous_(isVenomous), 
    bodyLengthCm_(bodyLengthCm) {
    validateLength(bodyLengthCm);
    std::cout << "Reptile constructed: " << getName() << '\n';
}

Reptile::Reptile(const Reptile& other)
    : Animal(other), 
    venomous_(other.venomous_), 
    bodyLengthCm_(other.bodyLengthCm_) {
    std::cout << "Reptile copy-constructed: " << getName() << '\n';
}

Reptile::~Reptile() {
    std::cout << "Reptile destructed: " << getName() << '\n';
}

bool Reptile::getIsVenomous() const { 
    return venomous_; 
}

double Reptile::getBodyLengthCm() const { 
    return bodyLengthCm_; 
}

void Reptile::setVenomous(bool venomous) { 
    venomous_ = venomous; 
}

void Reptile::setBodyLengthCm(double bodyLengthCm) {
    validateLength(bodyLengthCm);
    bodyLengthCm_ = bodyLengthCm;
}

std::string Reptile::makeSound() const {
    if (venomous_) {
        return "Hisss!";
    } 
return "..."; 
}

std::string Reptile::getAnimalType() const { 
    return "Reptile"; 
}

std::string Reptile::getDiet() const {
    if (venomous_ ) {
        return "Rodents and eggs"; 
    } 
return "Insects and plants"; 
}

std::unique_ptr<Animal> Reptile::clone() const { 
    return std::make_unique<Reptile>(*this); 
}

} // namespace zoo
