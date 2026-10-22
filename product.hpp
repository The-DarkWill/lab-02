#pragma once

#include <string>
#include <vector>
#include "Enums.hpp"

class Part;

// Изделие — готовая мебель, собираемая из комплекта деталей.
class Product {
private:
    std::string name;           // Название изделия
    ProductType type;          // Тип мебели
    std::vector<Part*> parts;  // Комплект деталей (композиция)

public:
    Product(const std::string& name, ProductType type);
    ~Product();

    // Содержательные методы
    void AddPart(Part* part);
    void Assemble();
    void PrintInfo() const;
};