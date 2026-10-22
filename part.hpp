#pragma once

#include <string>
#include "Enums.hpp"

class Part {
private:
    std::string name;            // Название детали
    Material material;           // Тип материала
    bool readyForNextStage;      // Готова ли к следующему этапу

public:
    Part();                                                 // Конструктор по умолчанию
    Part(const std::string& name, Material material);       // Основной конструктор с параметрами
    ~Part();                                                // Деструктор с сообщением об уничтожении

    // Содержательные методы предметной области
    void PrepareForNextStage();
    void printState() const;

    // Геттеры
    std::string GetName() const;
    Material GetMaterial() const;
};