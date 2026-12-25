#pragma once

#include "Animal.hpp"

namespace zoo {

class Mammal : public Animal {

private:
    bool domesticated_;
    int numberOfLegs_;

public:
    static constexpr int defaultLegs = 4;
    Mammal(const std::string& name, int age, const std::string& species,
           bool isDomesticated, int numberOfLegs = defaultLegs);
    Mammal(const Mammal& other);
    Mammal& operator=(const Mammal& other) = default;
    ~Mammal() override;

    bool getIsDomesticated() const;
    int getNumberOfLegs() const;
    void setDomesticated(bool domesticated);
    void setNumberOfLegs(int numberOfLegs);

    std::string makeSound() const override;
    std::string getAnimalType() const override;
    std::string getDiet() const override;
    std::unique_ptr<Animal> clone() const override;

};

} // namespace zoo
