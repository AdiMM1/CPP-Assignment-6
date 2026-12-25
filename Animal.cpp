#include "Animal.hpp"

#include <iostream>
#include <stdexcept>

namespace zoo {

int Animal::animalCount_ = 0;

Animal::Animal(const std::string& name, int age, const std::string& species)
    : name_(name), age_(age), species_(species) {
    if (age < 0) {
        throw std::invalid_argument("Age cannot be negative");
    }
    std::cout << species_ << " Animal constructed: " << name_ << '\n';
    ++animalCount_;
}

Animal::Animal(const Animal& other)
    : name_(other.name_), age_(other.age_), species_(other.species_) {
    std::cout << species_ << " Animal copy-constructed: " << name_ << '\n';
    ++animalCount_;
}

Animal::~Animal() {
    --animalCount_;
    std::cout << species_ << " Animal destructed: " << name_ << '\n';
}

const std::string& Animal::getName() const { 
    return name_; 
}

int Animal::getAge() const { 
    return age_; 
}

const std::string& Animal::getSpecies() const {
    return species_; 
}

void Animal::setName(const std::string& name) {                 
    name_ = name; 
}

void Animal::setAge(int age) {
    if (age < 0) {
        throw std::invalid_argument("Age cannot be negative");
    }
    age_ = age;
}

void Animal::setSpecies(const std::string& species) { 
    species_ = species; 
}

std::string Animal::getDescription() const {
    return "[" + getAnimalType() + "] " + name_ + " (" + species_
        + "), Age: " + std::to_string(age_) + ", Sound: " + makeSound()
        + ", Diet: " + getDiet();
}

int Animal::getAnimalCount() { 
    return animalCount_; 
}

} // namespace zoo
