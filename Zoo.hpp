#pragma once

#include "Animal.hpp"

#include <memory>
#include <string>
#include <vector>

namespace zoo {

class Zoo {

private:
    std::string name_;
    int capacity_;
    std::vector<std::unique_ptr<Animal>> animals_;
    static int totalZoosCreated_;

public:
    static constexpr int defaultCapacity = 4;
    explicit Zoo(const std::string& name = "Unnamed Zoo", int capacity = defaultCapacity);
    Zoo(const Zoo& other);
    Zoo& operator=(const Zoo& other);
    ~Zoo() = default;

    const std::string& getZooName() const;
    int getCapacity() const;
    int getCount() const;
    static int getTotalZoosCreated();

    void setZooName(const std::string& name);
    bool isEmpty() const;
    void addAnimal(const Animal& animal);
    void removeAnimal(int index);
    
    Animal& getAnimal(int index);
    const Animal& getAnimal(int index) const;
    
    Animal* findAnimal(const std::string& name);
    const Animal* findAnimal(const std::string& name) const;

    void printAllAnimals() const;
    void makeAllSounds() const;
    void resize();
    void checkIndex(int index) const;
};

} // namespace zoo
