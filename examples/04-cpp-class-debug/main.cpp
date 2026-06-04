#include <iostream>
#include <vector>
#include <string>

class Animal {
protected:
    std::string name;
    int age;

public:
    Animal(const std::string& n, int a) : name(n), age(a) {}
    virtual ~Animal() {}

    virtual void speak() const {
        std::cout << name << " speaks" << std::endl;
    }

    void printInfo() const {
        std::cout << "Name: " << name << ", Age: " << age << std::endl;
    }
};

class Dog : public Animal {
private:
    std::string breed;

public:
    Dog(const std::string& n, int a, const std::string& b)
        : Animal(n, a), breed(b) {}

    void speak() const override {
        std::cout << name << " says: Woof!" << std::endl;
    }

    void printInfo() const {
        Animal::printInfo();
        std::cout << "Breed: " << breed << std::endl;
    }
};

int main() {
    std::vector<Animal*> animals;

    animals.push_back(new Dog("Buddy", 3, "Golden Retriever"));
    animals.push_back(new Animal("Cat", 2));
    animals.push_back(new Dog("Max", 5, "German Shepherd"));

    for (const auto& animal : animals) {
        animal->speak();
        animal->printInfo();
        std::cout << "---" << std::endl;
    }

    for (auto& animal : animals) {
        delete animal;
    }

    return 0;
}
