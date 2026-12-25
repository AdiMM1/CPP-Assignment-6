#pragma once

#include <memory>
#include <stdexcept>
#include <string>

namespace zoo {

class Animal {

private:
    std::string name_;
    int age_;
    std::string species_;
    static int animalCount_;

protected:
    Animal(const std::string& name, int age, const std::string& species);

public:
    Animal(const Animal& other);
    Animal& operator=(const Animal& other) = default;
    virtual ~Animal();

    const std::string& getName() const;
    int getAge() const;
    const std::string& getSpecies() const;
    void setName(const std::string& name);
    void setAge(int age);
    void setSpecies(const std::string& species);

    virtual std::string makeSound() const = 0;
    virtual std::string getAnimalType() const = 0;
    virtual std::string getDiet() const = 0;

    virtual std::unique_ptr<Animal> clone() const = 0;
    std::string getDescription() const;
    static int getAnimalCount();

};

} // namespace zoo
