#include "Mammal.hpp"

#include <iostream>
#include <stdexcept>

namespace zoo {

Mammal::Mammal(
    const std::string& name, 
    int age, 
    const std::string& species,
    bool isDomesticated, 
    int numberOfLegs
)
    : Animal(name, age, species),
    domesticated_(isDomesticated), 
    numberOfLegs_(numberOfLegs) {
    if (numberOfLegs < 0) {
        throw std::invalid_argument("Number of legs cannot be negative");
    }
    std::cout << "Mammal constructed: " << getName() << '\n';
}

Mammal::Mammal(const Mammal& other)
    : Animal(other), 
    domesticated_(other.domesticated_),
    numberOfLegs_(other.numberOfLegs_) {
    std::cout << "Mammal copy-constructed: " << getName() << '\n';
}

Mammal::~Mammal() {
    std::cout << "Mammal destructed: " << getName() << '\n';
}

bool Mammal::getIsDomesticated() const { 
    return domesticated_; 
}

int Mammal::getNumberOfLegs() const { 
    return numberOfLegs_; 
}

void Mammal::setDomesticated(bool domesticated) { 
    domesticated_ = domesticated; 
}

void Mammal::setNumberOfLegs(int numberOfLegs) {
    if (numberOfLegs < 0) {
        throw std::invalid_argument("Number of legs cannot be negative");
    }
    numberOfLegs_ = numberOfLegs;
}

std::string Mammal::makeSound() const {     
    if (domesticated_) {
    return "Purr...";
}
return "Roar!"; 
}

std::string Mammal::getAnimalType() const { 
    return "Mammal"; 
}

std::string Mammal::getDiet() const {
    if (domesticated_){
        return "Meat and plants";
    } 
return "Meat"; 
}

std::unique_ptr<Animal> Mammal::clone() const { 
    return std::make_unique<Mammal>(*this); 
}

} // namespace zoo
