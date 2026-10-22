#include <iostream>
#include "product.hpp"
#include "part.hpp"
#include "machine.hpp"

// Функция демонстрирует работу с объектами по ссылке и по указателю
void ProcessOnMachine(Part& part, Machine* machine) {
    std::cout << "\n--- Passing part to machine via reference and pointer ---" << std::endl;
    machine->AssignPart(&part);
    machine->StartProcessing();
}

int main() {
    setlocale(LC_ALL, "Russian");

    std::cout << "=== MEMORY & LIFETIME DEMONSTRATION ===" << std::endl;

    // 1. Статическая инициализация объекта (в стеке)
    Machine staticMachine("Sanding_Shop1", MachineType::Sanding);

    // 2. Динамическая инициализация через new/delete
    Part* dynamicPart = new Part("Oak_Tabletop", Material::SolidWood);

    // 3. Динамический массив объектов (требуется конструктор по умолчанию)
    std::cout << "\n--- Creating dynamic array of objects ---" << std::endl;
    Part* partsArray = new Part[3];
    delete[] partsArray;

    // 4. Массив указателей на динамические объекты
    std::cout << "\n--- Creating array of pointers to dynamic objects ---" << std::endl;
    Part** pointersArray = new Part * [2];
    pointersArray[0] = new Part("Leg_1", Material::SolidWood);
    pointersArray[1] = new Part("Leg_2", Material::SolidWood);

    delete pointersArray[0];
    delete pointersArray[1];
    delete[] pointersArray;

    // === КОМПОЗИЦИЯ ===
    std::cout << "\n=== COMPOSITION (Product -> Part) ===" << std::endl;
    std::cout << "Entering nested block. Creating Product and adding parts..." << std::endl;
    {
        Product table("Dining Table", ProductType::Table);
        table.AddPart(new Part("Tabletop", Material::SolidWood));
        table.AddPart(new Part("Leg 1", Material::SolidWood));

        // Попытка нарушения правила: сборка с некомплектом (сработает Правило 6)
        std::cout << "\n[Attempt to violate rule: assembly with incomplete set]" << std::endl;
        table.Assemble();

        table.PrintState();
    }
    // При выходе из блока деструктор Product автоматически удалит все детали
    std::cout << "Left the block. Product and its parts (composition) were destroyed automatically.\n" << std::endl;

    // === АГРЕГАЦИЯ ===
    std::cout << "=== AGGREGATION (Machine -> Part) ===" << std::endl;
    Part* independentPart = new Part("Test_MDF_Panel", Material::MDF);

    {
        std::cout << "Entering block. Creating machine and assigning external part..." << std::endl;
        Machine sander("Sanding_Shop2", MachineType::Sanding);
        sander.AssignPart(independentPart);

        // Попытка нарушения: шлифовка МДФ (сработает Правило 2)
        std::cout << "\n[Attempt to violate rule: sanding MDF]" << std::endl;
        sander.StartProcessing();

        // Попытка нарушения: обработка на сломанном станке (сработает Правило 4)
        std::cout << "\n[Attempt to violate rule: processing on broken machine]" << std::endl;
        sander.Break();
        sander.StartProcessing();
    }
    std::cout << "Left the block. Machine (aggregator) was destroyed." << std::endl;

    std::cout << "\n[Checking life of aggregated object]:" << std::endl;
    independentPart->printState();  // Деталь жива после смерти станка

    delete independentPart;
    delete dynamicPart;

    // === РАБОТА ПО ССЫЛКЕ И УКАЗАТЕЛЮ ===
    std::cout << "\n=== REFERENCE & POINTER USAGE ===" << std::endl;
    Part partForReference("Rail", Material::SolidWood);
    Machine* machinePointer = new Machine("Cutting_1", MachineType::Cutting);

    ProcessOnMachine(partForReference, machinePointer);

    delete machinePointer;

    std::cout << "\n=== END OF PROGRAM. DESTROYING STATIC OBJECTS ===" << std::endl;
    return 0;
}