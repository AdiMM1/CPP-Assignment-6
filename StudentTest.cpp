
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Animal.hpp"
#include "Mammal.hpp"
#include "Bird.hpp"
#include "Reptile.hpp"
#include "Zoo.hpp"

#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace zoo;

TEST_CASE("Student - Newborn mammal can have age zero and no legs") {
    Mammal whale("Baby", 0, "Whale", false, 0);
    CHECK(whale.getAge() == 0);
    CHECK(whale.getNumberOfLegs() == 0);
}

TEST_CASE("Student - Updating species and name updates description") {
    Mammal pet("Before", 0, "Unknown", true);
    pet.setName("After");
    pet.setSpecies("Cat");
    CHECK(pet.getDescription() == "[Mammal] After (Cat), Age: 0, Sound: Purr..., Diet: Meat and plants");
}

TEST_CASE("Student - Failed age setter preserves previous age") {
    Bird bird("Chick", 4, "Owl", true, 0.8);
    CHECK_THROWS_AS(bird.setAge(-12), std::invalid_argument);
    CHECK(bird.getAge() == 4);
}

TEST_CASE("Student - Failed legs setter preserves previous legs") {
    Mammal mammal("Bat", 4, "Bat", false, 2);
    CHECK_THROWS_AS(mammal.setNumberOfLegs(-1), std::invalid_argument);
    CHECK(mammal.getNumberOfLegs() == 2);
}

TEST_CASE("Student - Domestication changes sound and diet together") {
    Mammal mammal("Dog", 2, "Dog", false);
    mammal.setDomesticated(true);
    CHECK(mammal.makeSound() == "Purr...");
    CHECK(mammal.getDiet() == "Meat and plants");
    mammal.setDomesticated(false);
    CHECK(mammal.makeSound() == "Roar!");
    CHECK(mammal.getDiet() == "Meat");
}

TEST_CASE("Student - Flight changes sound but not diet") {
    Bird bird("Pip", 0, "Sparrow", false, 0.1);
    const auto diet = bird.getDiet();
    bird.setCanFly(true);
    CHECK(bird.makeSound() == "Tweet tweet!");
    CHECK(bird.getDiet() == diet);
}

TEST_CASE("Student - Venom changes both sound and diet") {
    Reptile reptile("Rex", 1, "Snake", false, 2.0);
    reptile.setVenomous(true);
    CHECK(reptile.makeSound() == "Hisss!");
    CHECK(reptile.getDiet() == "Rodents and eggs");
}

TEST_CASE("Student - Wing measurement rejects infinity and NaN") {
    Bird bird("Owl", 2, "Owl", true, 1.5);
    CHECK_THROWS_AS(bird.setWingspanMeters(std::numeric_limits<double>::infinity()), std::invalid_argument);
    CHECK_THROWS_AS(bird.setWingspanMeters(std::numeric_limits<double>::quiet_NaN()), std::invalid_argument);
    CHECK(bird.getWingspanMeters() == doctest::Approx(1.5));
}

TEST_CASE("Student - Body length rejects infinity and NaN") {
    Reptile reptile("Lizard", 3, "Lizard", false, 2.5);
    CHECK_THROWS_AS(reptile.setBodyLengthCm(std::numeric_limits<double>::infinity()), std::invalid_argument);
    CHECK_THROWS_AS(reptile.setBodyLengthCm(std::numeric_limits<double>::quiet_NaN()), std::invalid_argument);
    CHECK(reptile.getBodyLengthCm() == doctest::Approx(2.5));
}

TEST_CASE("Student - Failed derived construction restores live count") {
    const int before = Animal::getAnimalCount();
    CHECK_THROWS_AS(Mammal("Bad", 1, "Cat", true, -1), std::invalid_argument);
    CHECK_THROWS_AS(Bird("Bad", 1, "Owl", true, -1.0), std::invalid_argument);
    CHECK_THROWS_AS(Reptile("Bad", 1, "Snake", true, -1.0), std::invalid_argument);
    CHECK(Animal::getAnimalCount() == before);
}

TEST_CASE("Student - Copy assignment updates fields without new live object") {
    Mammal source("A", 9, "Lion", false, 4);
    Mammal target("B", 2, "Bat", true, 2);
    const int before = Animal::getAnimalCount();
    target = source;
    CHECK(target.getDescription() == source.getDescription());
    CHECK(target.getNumberOfLegs() == 4);
    CHECK(Animal::getAnimalCount() == before);
}

TEST_CASE("Student - Clone preserves derived fields and independent state") {
    const Bird original("Bird", 2, "Eagle", true, 2.3);
    auto copy = original.clone();
    auto* bird = dynamic_cast<Bird*>(copy.get());
    REQUIRE(bird != nullptr);
    CHECK(bird->getWingspanMeters() == doctest::Approx(2.3));
    bird->setCanFly(false);
    CHECK(original.getCanFly());
}

TEST_CASE("Student - Empty zoo index operations and lookup") {
    Zoo empty;
    CHECK(empty.findAnimal("Missing") == nullptr);
    CHECK_THROWS_AS(empty.removeAnimal(0), std::out_of_range);
    CHECK_THROWS_AS(empty.getAnimal(0), std::out_of_range);
    CHECK(empty.getCount() == 0);
}

TEST_CASE("Student - Invalid zoo construction does not affect total") {
    const int before = Zoo::getTotalZoosCreated();
    CHECK_THROWS_AS(Zoo("Invalid", -1), std::invalid_argument);
    CHECK(Zoo::getTotalZoosCreated() == before);
}

TEST_CASE("Student - Zoo owns copies independent of original animals") {
    Zoo zoo("Copy test");
    Mammal original("Original", 4, "Cat", true);
    zoo.addAnimal(original);
    original.setName("Changed");
    original.setDomesticated(false);
    CHECK(zoo.getAnimal(0).getName() == "Original");
    CHECK(zoo.getAnimal(0).makeSound() == "Purr...");
}

TEST_CASE("Student - Zoo owns valid animals after source scope ends") {
    Zoo zoo;
    {
        Reptile original("Source", 3, "Turtle", false, 15.0);
        zoo.addAnimal(original);
    }
    CHECK(zoo.getAnimal(0).getDescription() ==
          "[Reptile] Source (Turtle), Age: 3, Sound: ..., Diet: Insects and plants");
}

TEST_CASE("Student - Multiple resizes preserve insertion order and addresses") {
    Zoo zoo("Growing", 1);
    Mammal original("A", 2, "Cat", true);
    zoo.addAnimal(original);
    const Animal* address = &zoo.getAnimal(0);
    for (int i = 1; i < 9; ++i) {
        original.setName(std::to_string(i));
        zoo.addAnimal(original);
    }
    CHECK(zoo.getCount() == 9);
    CHECK(zoo.getCapacity() == 16);
    CHECK(&zoo.getAnimal(0) == address);
    CHECK(zoo.getAnimal(8).getName() == "8");
}

TEST_CASE("Student - Resize does not create extra copies of existing animals") {
    Zoo zoo("Growing", 1);
    Bird bird("B", 1, "Owl", true, 1.0);
    zoo.addAnimal(bird);
    const int before = Animal::getAnimalCount();
    zoo.addAnimal(bird);
    CHECK(Animal::getAnimalCount() == before + 1);
}

TEST_CASE("Student - Adding an animal already owned by same zoo at capacity") {
    Zoo zoo("Alias", 1);
    Bird bird("B", 1, "Owl", true, 1.0);
    zoo.addAnimal(bird);
    zoo.addAnimal(zoo.getAnimal(0));
    CHECK(zoo.getCount() == 2);
    CHECK(zoo.getAnimal(0).getDescription() == zoo.getAnimal(1).getDescription());
    CHECK(&zoo.getAnimal(0) != &zoo.getAnimal(1));
}

TEST_CASE("Student - Removal decreases live count without shrinking capacity") {
    Zoo zoo("Removal", 2);
    Mammal animal("A", 2, "Cat", true);
    zoo.addAnimal(animal);
    zoo.addAnimal(animal);
    const int before = Animal::getAnimalCount();
    zoo.removeAnimal(0);
    CHECK(Animal::getAnimalCount() == before - 1);
    CHECK(zoo.getCapacity() == 2);
}

TEST_CASE("Student - Duplicate lookup returns first matching animal") {
    Zoo zoo;
    Mammal first("Same", 2, "Cat", true);
    Bird second("Same", 3, "Owl", true, 1.0);
    zoo.addAnimal(first);
    zoo.addAnimal(second);
    REQUIRE(zoo.findAnimal("Same") != nullptr);
    CHECK(zoo.findAnimal("Same")->getAnimalType() == "Mammal");
    zoo.removeAnimal(0);
    REQUIRE(zoo.findAnimal("Same") != nullptr);
    CHECK(zoo.findAnimal("Same")->getAnimalType() == "Bird");
}

TEST_CASE("Student - Zoo copy constructor deep copies reptile and metadata") {
    Zoo source("Source", 2);
    Reptile animal("R", 2, "Snake", true, 10.0);
    source.addAnimal(animal);
    const int before = Animal::getAnimalCount();
    Zoo copy(source);
    CHECK(Animal::getAnimalCount() == before + 1);
    CHECK(copy.getCapacity() == source.getCapacity());
    CHECK(copy.getZooName() == source.getZooName());
    copy.getAnimal(0).setName("Changed");
    CHECK(source.getAnimal(0).getName() == "R");
}

TEST_CASE("Student - Zoo assignment replaces prior contents without aliasing") {
    Zoo source("Source", 7);
    Zoo target("Target", 1);
    Mammal mammal("M", 2, "Dog", true);
    Bird bird("B", 3, "Owl", true, 1.0);
    source.addAnimal(mammal);
    target.addAnimal(bird);
    const int before = Animal::getAnimalCount();
    const int zoosBefore = Zoo::getTotalZoosCreated();
    target = source;
    CHECK(target.getZooName() == "Source");
    CHECK(target.getCapacity() == 7);
    CHECK(target.getAnimal(0).getName() == "M");
    CHECK(Animal::getAnimalCount() == before);
    CHECK(Zoo::getTotalZoosCreated() == zoosBefore);
    target.removeAnimal(0);
    CHECK(source.getCount() == 1);
}

TEST_CASE("Student - Zoo self assignment preserves animals") {
    Zoo zoo;
    Mammal mammal("M", 1, "Cat", true);
    zoo.addAnimal(mammal);
    const Animal* before = &zoo.getAnimal(0);
    const Zoo& alias = zoo;
    zoo = alias;
    CHECK(zoo.getCount() == 1);
    CHECK(&zoo.getAnimal(0) == before);
}

TEST_CASE("Student - Destroying zoo releases every owned animal") {
    Mammal mammal("M", 1, "Dog", true);
    Bird bird("B", 2, "Owl", true, 1.0);
    const int before = Animal::getAnimalCount();
    {
        Zoo zoo;
        zoo.addAnimal(mammal);
        zoo.addAnimal(bird);
        CHECK(Animal::getAnimalCount() == before + 2);
    }
    CHECK(Animal::getAnimalCount() == before);
}
