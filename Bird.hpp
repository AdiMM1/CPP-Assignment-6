#pragma once

#include "Animal.hpp"

namespace zoo {

class Bird : public Animal {

private:
    bool canFly_;
    double wingspanMeters_;

public:
    Bird(const std::string& name, 
        int age, 
        const std::string& species,
        bool canFly, 
        double wingspanMeters);
    
    Bird(const Bird& other);
    
    Bird& operator=(const Bird& other) = default;
    
    ~Bird() override;

    bool getCanFly() const;
    double getWingspanMeters() const;
    
    void setCanFly(bool canFly);
    void setWingspanMeters(double wingspanMeters);

    std::string makeSound() const override;
    std::string getAnimalType() const override;
    std::string getDiet() const override;
    std::unique_ptr<Animal> clone() const override;

};

} // namespace zoo
