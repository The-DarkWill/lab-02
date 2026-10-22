#pragma once

#include <string>
#include "Enums.hpp"

class Part;  // Предварительное объявление для указателя

// Станок выполняет одну технологическую операцию над деталью.
class Machine {
private:
    std::string name;   // Название станка
    MachineType type;   // Тип технологической операции
    MachineState state; // Текущее состояние работоспособности
    Part* currentPart;  // Указатель на обрабатываемую деталь (агрегация)

public:
    Machine(const std::string& name, MachineType type);
    ~Machine();

    // Содержательные методы
    void AssignPart(Part* part);  // Назначить деталь для обработки
    void StartProcessing();       // Запустить обработку детали
    void BreakDown();             // Перевести станок в состояние поломки
    void PrintState() const;      // Печать состояния станка
};