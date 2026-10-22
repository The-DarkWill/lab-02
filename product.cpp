#include "product.hpp"
#include "part.hpp"
#include <iostream>

// Конструктор изделия
Product::Product(const std::string& name, ProductType type)
    : name(name), type(type) {
    std::cout << "[Product] Created: " << name << std::endl;
}

// Деструктор изделия: уничтожает все свои детали, композиция
Product::~Product() {
    std::cout << "[Product] Destroying '" << name << "'. Disposing of parts..." << std::endl;
    for (Part* part : parts) {
        delete part;  // Целое отвечает за время жизни частей
    }
    std::cout << "[Product] '" << name << "' fully destroyed." << std::endl;
}

// Добавление детали в комплект изделия
void Product::AddPart(Part* part) {
    parts.push_back(part);
    std::cout << "[Product] Part '" << part->GetName()
        << "' added to '" << name << "'." << std::endl;
}

// Сборка изделия с проверкой комплектности
void Product::Assemble() {
    // ПРАВИЛО 6: Комплектность при сборке
    int requiredCount = 0;
    if (type == ProductType::Table) requiredCount = 5;
    else if (type == ProductType::Chair) requiredCount = 6;
    else if (type == ProductType::Wardrobe) requiredCount = 10;

    // Проверка: все необходимые детали должны присутствовать одновременно
    if (static_cast<int>(parts.size()) < requiredCount) {
        std::cerr << "[Error] Assembly impossible! Incomplete set for '" << name
            << "'. Required: " << requiredCount
            << ", available: " << parts.size() << std::endl;
        return;
    }

    std::cout << "[Product] '" << name << "' successfully assembled from "
        << parts.size() << " parts!" << std::endl;
}

// Вывод состояния изделия
void Product::PrintState() const {
    std::cout << "[Product] " << name
        << ", Type: " << static_cast<int>(type)
        << ", Parts count: " << parts.size() << std::endl;
}