#include "contexts.hpp"
#include "../../utility/utility.hpp"

#include "SFML/System/Vector2.hpp"

using namespace game::contexts;

Settings::Settings(
    THE_BIG_THREE_WITH_TEXT,
    sf::Font& sharedFont,
    sf::Texture& screenshotTexture,
    Contexts& previousContext,
    engine::Settings& settings
    ) :
    engine::Context(winRef, viewGame, viewUI),
    returnButton(sharedFont),
    splashscreenButton(sharedFont),
    captureTexture(screenshotTexture),
    capture(captureTexture),
    transparency((sf::Vector2f)winRef.getSize()),
    previousContext(previousContext),
    configRef(settings)
    {
        this->transparency.setFillColor(sf::Color(0, 0, 0, 230));
        this->transparency.setPosition(sf::Vector2f(0.f, 0.f));
        this->returnButton.setString("Back"); // TODO: Remove magic string
        this->returnButton.setPosition({
            utility::logic::CentrePointToWidth<float>(
                (float)this->winRef.getSize().x,
                this->returnButton.getGlobalBounds().size.x
            ),
            (float)winRef.getSize().y - 125.f, // TODO: Remove magic number
        });
        this->splashscreenButton.setString("Home"); // TODO: Remove magic string
        this->splashscreenButton.setPosition({
            utility::logic::CentrePointToWidth<float>(
                (float)this->winRef.getSize().x,
                this->splashscreenButton.getGlobalBounds().size.x
            ),
            (float)winRef.getSize().y - (125.f + this->returnButton.getGlobalBounds().size.y + 50.f), // TODO: Remove magic number
        });
    }

void Settings::Reload() {
    (void)this->captureTexture.resize(winRef.getSize());
    this->captureTexture.update(winRef);
    this->capture.setPosition(sf::Vector2f(0.f, 0.f));
}

bool Settings::Poll(const std::optional<sf::Event>& event, engine::Keybinds& keybinds, void* nextContext) {
    // Return to previous context
    if (
        event->is<sf::Event::KeyReleased>() &&
        event->getIf<sf::Event::KeyReleased>()->code == keybinds.menuClose
    ) {
        *((Contexts*)nextContext) = previousContext;
        return true;
    }
    // Check for click
    else if (
        event->is<sf::Event::MouseButtonReleased>() &&
        event->getIf<sf::Event::MouseButtonReleased>()->button == sf::Mouse::Button::Left
    ) {
        const sf::Vector2f mousePos = winRef.mapPixelToCoords(sf::Mouse::getPosition(winRef), winRef.getView());
        // Check back button is pressed
        if (this->returnButton.getGlobalBounds().contains(mousePos)) {
            *(game::Contexts*)nextContext = game::Contexts::VARIABLE_PreviousContext;
            return true;
        }
        if (this->splashscreenButton.getGlobalBounds().contains(mousePos)) {
            *(game::Contexts*)nextContext = game::Contexts::SplashScreen;
            return true;
        }

        // Check for press on a config
        engine::Settings::Value* selectedValue = this->configRef.GetSelectedValue(mousePos);
        
        if (selectedValue != nullptr && selectedValue == this->configRef.GetToggledValueRef()) {
            // TODO: Figure out a modular way to determine if the fullscreen button has been triggered and perform an associated action
            selectedValue->ChangeValue();
            // Check for changes from the "->ChangeValue" trigger
            // Has fullscreen been toggled
            if (this->configRef.fullscreenEnabled != utility::_window::isWindowFullscreen) {
                utility::ReloadWindow(winRef, this->configRef.fullscreenEnabled);
                this->ResizeUI();
            }
        }
        
        this->configRef.SetToggleValue(selectedValue);
        
        return false;
    }
    return false;
}

void Settings::Physics(engine::Keybinds& keybinds) { }

void Settings::PhysicsUI() {

}

void Settings::ResizeUI() {
    // TODO: This does not work when fullscreen is toggled
    utility::logic::ResizeSpriteToWin(this->capture, viewUI);
    this->transparency.setSize(viewUI.getSize());
}

void Settings::DrawContext() { }

void Settings::DrawUIContext() {
    winRef.draw(this->capture);
    winRef.draw(this->transparency);

    this->configRef.DrawBooleanValues(winRef);

    winRef.draw(this->returnButton);
    winRef.draw(this->splashscreenButton);
}
