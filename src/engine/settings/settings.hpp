#ifndef ENGINE_SETTINGS_SETTINGS_HPP
#define ENGINE_SETTINGS_SETTINGS_HPP

#include <vector>

#include "../../utility/utility.hpp"
#include "../abstract/serialisable.hpp"

#include "keybinds.hpp"

namespace engine {
    class Settings : public engine::Serialisable {
        // Public Members
    public:
        bool fpsEnabled;
        bool fullscreenEnabled;

        // Public Functions
    public:
        Settings(sf::Font&, Keybinds&); // Does not deserialise by default to return error code
        utility::StratErrorCodes LoadFromFile(const std::string& settingsPath);
        utility::StratErrorCodes WriteToFile(const std::string& settingsPath);

        Value* GetSelectedValue(sf::Vector2f);

        void DrawBooleanValues(sf::RenderWindow&);

        void SetToggleValue(Value*);

        const Value * const GetToggledValueRef();

        // Private Members
    private:
        sf::Font& fontRef;
        std::vector<ToggleValue> booleanValues;
        Value* selectedValue;
        sf::RectangleShape selectedHighlight;

        Keybinds keybinds;

        // Private Functions
    private:
    };
}

#endif