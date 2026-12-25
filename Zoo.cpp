#include "Zoo.hpp"

#include <cstddef>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

namespace zoo {

int Zoo::totalZoosCreated_ = 0;

Zoo::Zoo(const std::string& name, 
    int capacity)
    : name_(name), 
    capacity_(capacity) {
    if (capacity <= 0) {
        throw std::invalid_argument("Zoo capacity must be positive");
    }
    animals_.reserve(static_cast<std::size_t>(capacity_));
    ++totalZoosCreated_;
}

Zoo::Zoo(const Zoo& other)
    : name_(other.name_), 
    capacity_(other.capacity_) {
        animals_.reserve(static_cast<std::size_t>(capacity_));
        for (const auto& animal : other.animals_) {
            animals_.push_back(animal->clone());
        }
        ++totalZoosCreated_;
    }

Zoo& Zoo::operator=(const Zoo& other) {
    if (this == &other) {
        return *this;
    }
    std::string newName = other.name_;
    std::vector<std::unique_ptr<Animal>> newAnimals;
    newAnimals.reserve(static_cast<std::size_t>(other.capacity_));
        for (const auto& animal : other.animals_) {
            newAnimals.push_back(animal->clone());
        }
    name_.swap(newName);
    animals_.swap(newAnimals);
    capacity_ = other.capacity_;
    return *this;
}

const std::string& Zoo::getZooName() const { 
    return name_; 
}

int Zoo::getCapacity() const { 
    return capacity_; 
}

int Zoo::getCount() const { 
    return static_cast<int>(animals_.size()); 
}

int Zoo::getTotalZoosCreated() { 
    return totalZoosCreated_; 
}

void Zoo::setZooName(const std::string& name) { 
    name_ = name; 
}

bool Zoo::isEmpty() const { 
    return animals_.empty(); 
}

void Zoo::resize() {
    constexpr int growthFactor = 2;
    if (capacity_ > std::numeric_limits<int>::max() / growthFactor) {
        throw std::length_error("Zoo capacity cannot be doubled");
    }
    const int newCapacity = capacity_ * growthFactor;
    animals_.reserve(static_cast<std::size_t>(newCapacity));
    capacity_ = newCapacity;
}

void Zoo::addAnimal(const Animal& animal) {
    auto copy = animal.clone();
    if (getCount() == capacity_) {
        resize();
    }
    animals_.push_back(std::move(copy));
}

void Zoo::checkIndex(int index) const {
    if (index < 0 || index >= getCount()) {
        throw std::out_of_range("Animal index out of range");
    }
}

void Zoo::removeAnimal(int index) {
    checkIndex(index);
    // Erase destroys the selected animal and shifts later entries left.
    animals_.erase(animals_.begin() + index);
}

Animal& Zoo::getAnimal(int index) {
    checkIndex(index);
    return *animals_.at(static_cast<std::size_t>(index));
}

const Animal& Zoo::getAnimal(int index) const {
    checkIndex(index);
    return *animals_.at(static_cast<std::size_t>(index));
}

Animal* Zoo::findAnimal(const std::string& name) {
    for (const auto& animal : animals_) {
        if (animal->getName() == name) {
            return animal.get();
        }
    }
    return nullptr;
}

const Animal* Zoo::findAnimal(const std::string& name) const {
    for (const auto& animal : animals_) {
        if (animal->getName() == name) {
            return animal.get();
        }
    }
    return nullptr;
}

void Zoo::printAllAnimals() const {
    std::cout << "=== " << name_ << " ===\n";
    int number = 1;
    for (const auto& animal : animals_) {
        std::cout << number << ". " << animal->getDescription() << '\n';
        ++number;
    }
}

void Zoo::makeAllSounds() const {
    for (const auto& animal : animals_) {
        std::cout << animal->getName() << " says: " << animal->makeSound() << '\n';
    }
}

} // namespace zoo
