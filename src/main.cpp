// Global Imports
#include <SFML/Graphics.hpp> // SFML sf:: typing
#include <map>

// Utility variables
#include "utility/utility.hpp" // util:: variables

// Engine Classes
#include "engine/context/context.hpp" // Window context framework for typing
#include "engine/settings/keybinds.hpp" // Keybinds file object manager
#include "engine/settings/settings.hpp" // Settings file object manager
#include "engine/render_utility/fpsdisplay.hpp" // FPS display object
#include "engine/ui/ui.hpp" // UI Inventory renderer for Game Context

// Game Classes
#include "game/contexts/contexts.hpp" // Window context classes

// Namespace simplifications
namespace g = game;
namespace e = engine;
namespace util = utility;

// Types
typedef std::map<g::Contexts, e::Context*> ContextList_t;

// Context knowledge
g::Contexts previousContext{ g::Contexts::Terminate };
g::Contexts selectedContext{ g::Contexts::Terminate };
g::Contexts nextContext{ g::Contexts::SplashScreen };

// Assets
// Load all fonts
sf::Font defaultFont{ ASSET_FILE(util::assets::defaultFont) };
// Load settings config
e::Keybinds keybinds{ };
e::Settings settings{ defaultFont, keybinds };
// TODO: Change how this is passed through so the wrapper function can be deleted
util::StratErrorCodes SettingsFileWriteWrapper(const std::string& settingsFile) { return settings.WriteToFile(settingsFile); }

void ChangeCurrentContext(
	ContextList_t& contexts,
	sf::View& viewGame,
	sf::View& viewUI
) {
	previousContext =
		nextContext == game::Contexts::VARIABLE_PreviousContext ?
		previousContext :
		selectedContext;
	
	// TODO: Add Context::Unload() function
	// contexts[*currentContext]->Unload();
	if (nextContext == g::Contexts::Terminate) {
		util::SafeExit(0, SettingsFileWriteWrapper);
	}
	selectedContext =
		nextContext == game::Contexts::VARIABLE_PreviousContext ?
		previousContext :
		nextContext;

	contexts[selectedContext]->Reload();
}

int main() {
	const util::StratErrorCodes keybindsSuccess = keybinds.LoadFromFile(ASSET_FILE(util::settings::keybindsFile));
	if (keybindsSuccess != util::StratErrorCodes::OK) {
		exit((int)keybindsSuccess);
	}

	const util::StratErrorCodes settingsSuccess = settings.LoadFromFile(ASSET_FILE(util::settings::settingsFile));
	if (settingsSuccess != util::StratErrorCodes::OK) {
		exit((int)settingsSuccess);
	}	

	// Initialise Render components
	sf::RenderWindow window;
	util::ReloadWindow(window, settings.fullscreenEnabled);
	util::_window::isWindowFullscreen = settings.fullscreenEnabled;

	// Create views
	sf::View viewGame{ window.getView() };
	sf::View viewUI{ sf::FloatRect({ 0.f, 0.f }, (sf::Vector2f)util::defaultWindowSize) };

	// Load all textures
	sf::Texture screenshotTexture{ window.getSize() };
	sf::Texture splashScreenTexture{ ASSET_FILE(util::assets::splashScreen) };
	sf::Texture tilemapTexture{ ASSET_FILE(util::assets::tilemap) };
	sf::Texture playerTexture{ ASSET_FILE(util::assets::playerTexture) };
	sf::Texture sheepTexture{ ASSET_FILE(util::assets::sheepTexture) };
	sf::Texture itemsTexture{ ASSET_FILE(util::assets::items) };

	// Configure auxiliary components
	e::UI_Template ui {nullptr, itemsTexture, defaultFont};

	// Initialise Contexts
	#define BIG_THREE_INIT window, viewGame, viewUI
	g::contexts::SplashScreen contextSplashScreen{ BIG_THREE_INIT, defaultFont, splashScreenTexture };
	g::contexts::Game contextGame{ BIG_THREE_INIT, tilemapTexture, playerTexture, sheepTexture, ui };
	g::contexts::Settings contextSettings{ BIG_THREE_INIT, defaultFont, screenshotTexture, previousContext, settings };

	// Map Contexts
	ContextList_t contexts {
		std::make_pair(g::Contexts::SplashScreen, &contextSplashScreen),
		std::make_pair(g::Contexts::Game, &contextGame),
		std::make_pair(g::Contexts::Settings, &contextSettings),
	};

	// Create FPS tracking object
	e::FPSCounter fpsCounter{ defaultFont };

	// Step loop
	while (window.isOpen()) {
		if (selectedContext != nextContext) {
			ChangeCurrentContext(contexts, viewGame, viewUI);
		}

		// System polls
		while (const std::optional event = window.pollEvent()) {
			// Exit application
			if ( event->is<sf::Event::Closed>() ) {
				window.close();
				util::SafeExit(0, SettingsFileWriteWrapper);
			}
			else if (event->is<sf::Event::Resized>()) {
				// Resize views
				viewGame.setSize((sf::Vector2f)window.getSize());
				viewUI.setSize((sf::Vector2f)window.getSize());
				// Recentre ui view (game view should remain unchanged)
				viewUI.setCenter(
					sf::Vector2f(
						(float)viewUI.getSize().x / 2,
						(float)viewUI.getSize().y / 2
					)
				);
				// While this resizes correctly, it does not move items calculated at 1920x1080 to new padding
				// Call custom resize function for context to fix this issue
				contexts[selectedContext]->ResizeUI();
			}
			// Let current context handle poll
			(void)contexts[selectedContext]->Poll(event, keybinds, &nextContext);
		}

		// Perform physic steps
		window.setView(viewGame);
		contexts[selectedContext]->Physics(keybinds);
		viewGame = window.getView();
		window.setView(viewUI);
		contexts[selectedContext]->PhysicsUI();

		// Update FPS step (if requested)
		// TODO: Change this to draw every frame, but move it off screen on and off toggle
		if (settings.fpsEnabled)
			fpsCounter.UpdateFPSStep();

		// Rasterise current context
		window.clear();
		window.setView(viewGame);
		contexts[selectedContext]->DrawContext();
		viewGame = window.getView();
		window.setView(viewUI);
		contexts[selectedContext]->DrawUIContext();
		if (settings.fpsEnabled)
			fpsCounter.DrawFPS(window);
		window.display();
	}
}
