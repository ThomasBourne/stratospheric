#include "utility.hpp"

#include <algorithm>

const std::string utility::windowName{ "Hello Window!" };
const sf::Vector2u utility::defaultWindowSize{ 1920U, 1080U };
const unsigned int utility::stepRate{ 200 };
const unsigned int utility::frameStepInfoUpdate{ 200 };
bool utility::_window::isWindowFullscreen{ false }; // False by default, see todo

std::string utility::assets::assetFolderPath{ "/assets/" };
const std::string utility::assets::splashScreen{ "splash_screen.png" };
const std::string utility::assets::tilemap{ "tilemap.png" };
const std::string utility::assets::defaultFont{ "fc.ttf" };
const std::string utility::assets::playerTexture{ "player.png" };
const std::string utility::assets::sheepTexture{ "sheep.png" };
const std::string utility::assets::items{ "items.png" };

const std::string utility::game::tilemapFileName{ "map.save" };
const int utility::game::tilemapDefinition{ 100 };
const sf::Vector2i utility::game::tileSize{ utility::game::tilemapDefinition, utility::game::tilemapDefinition };
const sf::Vector2<sf::Vector2f> utility::game::viewBounds{ {150.f, 150.f}, {100.f, 100.f} };

const std::string utility::settings::settingsFile{ "settings.strat" };
const std::string utility::settings::keybindsFile{ "keybinds.stratconf" };
const std::string utility::settings::compatibleConfigVersion{ "0.0.1" };
const std::string utility::settings::compatibleLevelVersion{ "0.0.1" };
const std::string utility::settings::compatibleKeybindVersion{ "0.0.1" };
const char utility::settings::globalDelimiter{ ',' };

const size_t utility::animate::player::framesPerAnimationFrame{ 25ULL };
const sf::Vector2f utility::animate::player::playerSize{ 50.f, 75.f };

std::string utility::GetCWD() {
    std::string cwd = std::filesystem::current_path().string();
    // In Windows, current_path uses \ for folder structure, remove these for SFML
    std::replace(cwd.begin(), cwd.end(), '\\', '/');
    return cwd;
}

void utility::ReloadWindow(sf::RenderWindow& win, bool fullscreen) {
    win.create(
        utility::GetCorrectVideoMode(fullscreen),
		utility::windowName,
		sf::Style::Default,
		utility::GetCorrectWinState(fullscreen)
    );
	win.setVerticalSyncEnabled(false);
	win.setFramerateLimit(utility::stepRate);
    utility::_window::isWindowFullscreen = fullscreen;
}

sf::VideoMode utility::GetCorrectVideoMode(bool isRequestingFullscreen) {
    if (isRequestingFullscreen) {
        return sf::VideoMode( sf::Vector2u(sf::VideoMode::getDesktopMode().size) );
    }
    return sf::VideoMode( utility::defaultWindowSize );
}

sf::State utility::GetCorrectWinState(bool isRequestingFullscreen) {
    return isRequestingFullscreen ? sf::State::Fullscreen : sf::State::Windowed;
}

utility::StratErrorCodes utility::SafeExit(int exitCode, StratErrorCodes (*WriteConfigToFile)(const std::string&)) {
    const StratErrorCodes configWrite = WriteConfigToFile(ASSET_FILE(utility::settings::settingsFile));
    bool safeExitAchieved = (
        configWrite == StratErrorCodes::OK
    );
    int finalExitCode = exitCode != 0 ? exitCode : (int)!safeExitAchieved;
    exit(finalExitCode);
}

void utility::logic::ResizeSpriteToWin(sf::Sprite& sprite, const sf::View& view) {
    sprite.setScale(sf::Vector2f(1.f, 1.f));
    sprite.setScale(
        sf::Vector2f(
            view.getSize().x / sprite.getGlobalBounds().size.x,
            view.getSize().y / sprite.getGlobalBounds().size.y
        )
    );
}

template <typename T>
T utility::logic::CentrePointToWidth(T width, T point) {
    return width / static_cast<T>(2) - point / static_cast<T>(2);
}

// TODO: Figure out a nice way to make this generation into a macro
template float utility::logic::CentrePointToWidth(float width, float point);
template int utility::logic::CentrePointToWidth(int width, int point);
template unsigned int utility::logic::CentrePointToWidth(unsigned int width, unsigned int point);
template size_t utility::logic::CentrePointToWidth(size_t width, size_t point);

template <typename T>
sf::Vector2<T> utility::logic::CentreObjectToObject(sf::Vector2<T> bigShape, sf::Vector2<T> smallShape) {
    return {
        CentrePointToWidth<T>(bigShape.x, smallShape.x),
        CentrePointToWidth<T>(bigShape.y, smallShape.y),
    };
}

template sf::Vector2<float> utility::logic::CentreObjectToObject(sf::Vector2<float> bigShape, sf::Vector2<float> smallShape);
template sf::Vector2<int> utility::logic::CentreObjectToObject(sf::Vector2<int> bigShape, sf::Vector2<int> smallShape);
template sf::Vector2<unsigned int> utility::logic::CentreObjectToObject(sf::Vector2<unsigned int> bigShape, sf::Vector2<unsigned int> smallShape);
template sf::Vector2<size_t> utility::logic::CentreObjectToObject(sf::Vector2<size_t> bigShape, sf::Vector2<size_t> smallShape);
