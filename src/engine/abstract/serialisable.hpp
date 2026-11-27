#ifndef ENGINE_ABSTRACT_SERIALISABLE_HPP
#define ENGINE_ABSTRACT_SERIALISABLE_HPP

#include <SFML/Graphics.hpp>
#include <string>

// TODO: Make a class that has LoadFromFile and WriteToFile & maybe a generic safety wrapper

namespace engine {
    class Serialisable {
        // Public Structures
    public:
        struct Value {
            sf::Text renderedOutput;
            std::string lText;
            std::string rText;
            std::string fullText;
            Value(sf::Font&);
            void SetLText(const std::string);
            void SetRText(const std::string);
            virtual void ChangeValue();
        private:
            void ComputeText();
        };
        
        struct ToggleValue : public Value {
            bool* value;
            ToggleValue(sf::Font&, std::string, bool*);
            void ChangeValue();

        private:
            static std::string BoolToString(bool&);
        };

        using Button = sf::Text;
    };
}

#endif