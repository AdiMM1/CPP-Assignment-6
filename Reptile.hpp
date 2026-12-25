#pragma once

#include "Animal.hpp"

namespace zoo {

class Reptile : public Animal {

private:
    bool venomous_;
    double bodyLengthCm_;

public:
    Reptile(const std::string& name, 
        int age, 
        const std::string& species,
        bool isVenomous, 
        double bodyLengthCm);
    
    Reptile(const Reptile& other);
    
    Reptile& operator=(const Reptile& other) = default;
    
    ~Reptile() override;

    bool getIsVenomous() const;
    double getBodyLengthCm() const;
    
    void setVenomous(bool venomous);
    void setBodyLengthCm(double bodyLengthCm);

    std::string makeSound() const override;
    std::string getAnimalType() const override;
    std::string getDiet() const override;
    std::unique_ptr<Animal> clone() const override;

};

} // namespace zoo
