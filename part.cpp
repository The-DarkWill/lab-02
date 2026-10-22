#include "part.hpp"
#include <iostream>

//  онструктор по умолчанию: создаЄт деталь-заглушку
Part::Part()
    : name("unnamed"), material(Material::SolidWood), readyForNextStage(false) {
    std::cout << "[Part] Created (default): " << name << std::endl;
}

//  онструктор с параметрами: создаЄт деталь с заданным именем и материалом
Part::Part(const std::string& name, Material material)
    : name(name), material(material), readyForNextStage(false) {
    std::cout << "[Part] Created: " << name << std::endl;
}

// ƒеструктор: сообщает об уничтожении детали
Part::~Part() {
    std::cout << "[Part] Destroyed: " << name << std::endl;
}

// ѕеревод детали в состо€ние готовности к следующему этапу обработки
void Part::PrepareForNextStage() {
    readyForNextStage = true;
    std::cout << "[Part] " << name << " is ready for the next stage." << std::endl;
}

// ¬ывод текущего состо€ни€ детали в консоль
void Part::printState() const {
    std::cout << "[Part] Name: " << name
        << ", Material: " << static_cast<int>(material)
        << ", Ready: " << (readyForNextStage ? "yes" : "no") << std::endl;
}

// ѕолучение названи€ детали
std::string Part::GetName() const {
    return name;
}

// ѕолучение типа материала детали
Material Part::GetMaterial() const {
    return material;
}