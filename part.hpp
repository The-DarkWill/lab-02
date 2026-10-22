#pragma once
#include <string>
#include <string_view>
#include "Enums.hpp"

namespace furniture
{

    // ƒеталь Ч промежуточный продукт, проход€щий этапы обработки
    class Part
    {
    public:
        //  онструктор по умолчанию
        Part();

        // ќсновной конструктор с параметрами
        Part(std::string_view name, Material material);

        // «апрет копирующих операций
        Part(const Part&) = delete;
        Part(Part&&) = delete;
        Part& operator=(const Part&) = delete;
        Part& operator=(Part&&) = delete;

        // ƒеструктор с сообщением об уничтожении
        ~Part();

        // ѕеревод детали в состо€ние готовности к следующему этапу
        void PrepareForNextStage();

        // ѕечать текущего состо€ни€ детали
        void PrintState() const;

        // ѕолучение названи€ детали
        [[nodiscard]] std::string_view GetName() const
        {
            return m_name;
        }

        // ѕолучение типа материала детали
        [[nodiscard]] auto GetMaterial() const
        {
            return m_material;
        }

        // ѕроверка готовности к следующему этапу
        [[nodiscard]] auto IsReadyForNextStage() const
        {
            return m_isReadyForNextStage;
        }

    private:
        static constexpr auto TAG = "part";
        static constexpr auto BASE_NAME = "unnamed";

        std::string m_name{ BASE_NAME };
        Material    m_material{ Material::eSolidWood };
        bool        m_isReadyForNextStage{ false };
    };

}