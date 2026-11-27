#include "serialisable.hpp"

using namespace engine;

// Value base class
Serialisable::Value::Value(sf::Font& font) :
    renderedOutput(font),
    lText(""),
    rText("")
    { }

void Serialisable::Value::SetLText(const std::string text) {
    this->lText = text;
    this->ComputeText();
}
void Serialisable::Value::SetRText(const std::string text) {
    this->rText = text;
    this->ComputeText();
}
void Serialisable::Value::ChangeValue() { }

void Serialisable::Value::ComputeText() {
    this->fullText = lText + ": " + rText;
    this->renderedOutput.setString(this->fullText);
}

// Toggle Value child class
Serialisable::ToggleValue::ToggleValue(sf::Font& font, std::string lString, bool* initialValue) :
    Value(font)
    {
        this->SetLText(lString);
        this->value = initialValue;
        SetRText(ToggleValue::BoolToString(*this->value));
    }

void Serialisable::ToggleValue::ChangeValue() {
    *this->value = !*this->value;
    this->SetRText(Serialisable::ToggleValue::BoolToString(*this->value));
}

std::string Serialisable::ToggleValue::BoolToString(bool& bVal) {
    if (bVal) {
        return "True";
    }
    return "False";
}
