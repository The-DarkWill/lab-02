#include "machine.hpp"
#include "part.hpp"
#include <iostream>

// Конструктор станка с заданным именем и типом
Machine::Machine(const std::string& name, MachineType type)
    : name(name), type(type), state(MachineState::Working), currentPart(nullptr) {
    std::cout << "[Machine] Created: " << name << std::endl;
}

// Деструктор станка. Деталь не уничтожается
Machine::~Machine() {
    std::cout << "[Machine] Destroyed: " << name << std::endl;
}

// Назначение детали для последующей обработки
void Machine::AssignPart(Part* part) {
    currentPart = part;
    std::cout << "[Machine] " << name << ": part assigned for processing." << std::endl;
}

// Запуск обработки детали с проверкой технологических правил
void Machine::StartProcessing() {
    // ПРАВИЛО 4: Работоспособность станка
    if (state != MachineState::Working) {
        std::cerr << "[Error] Machine " << name
            << " cannot operate (state: " << static_cast<int>(state)
            << "). Maintenance or repair required." << std::endl;
        return;
    }

    // Проверка наличия назначенной детали
    if (currentPart == nullptr) {
        std::cerr << "[Error] Machine " << name << ": no part assigned." << std::endl;
        return;
    }

    // ПРАВИЛО 2: Запрет шлифовки МДФ — разрушает защитный слой плиты
    if (type == MachineType::Sanding && currentPart->GetMaterial() == Material::MDF) {
        std::cerr << "[Error] Machine " << name
            << ": sanding MDF is forbidden (destroys protective layer). Part scrapped." << std::endl;
        return;
    }

    // Успешная обработка: деталь переходит в готовность к следующему этапу
    std::cout << "[Machine] " << name << ": part processed successfully." << std::endl;
    currentPart->PrepareForNextStage();
}

// Аварийная поломка станка
void Machine::BreakDown() {
    state = MachineState::Broken;
    std::cout << "[Machine] " << name << " has broken down!" << std::endl;
}

// Вывод текущего состояния станка
void Machine::PrintState() const {
    std::cout << "[Machine] " << name
        << ", Type: " << static_cast<int>(type)
        << ", State: " << static_cast<int>(state) << std::endl;
}