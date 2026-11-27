#include "controllableentity.hpp"

#include "../../utility/utility.hpp"

engine::ControllableEntity::ControllableEntity(sf::Texture& controllablesTexture): Entity(
	controllablesTexture,
	utility::animate::player::playerSize,
	{
		std::make_pair<size_t, size_t>(0, 0),
		std::make_pair<size_t, size_t>(1, 2),
	}
	) {
}

void engine::ControllableEntity::RunPhysics(engine::Tilemap& tilemap, engine::Keybinds& keybinds, void* customData) {
	// To set speed do this formula:
	// TODO: Lower this to entity animation too so that the step is decoupled from the frame rate
	// (1.5 * (200/60)) * 60
    constexpr float stepWeight{ 2.f };

	sf::Vector2f cardinality {
        1.f * sf::Keyboard::isKeyPressed(keybinds.playerRight) +
        -1.f * sf::Keyboard::isKeyPressed(keybinds.playerLeft),
        1.f * sf::Keyboard::isKeyPressed(keybinds.playerDown) +
        -1.f * sf::Keyboard::isKeyPressed(keybinds.playerUp)
    };
	// Normalise movement around circle
	const float vectorLength = cardinality.length();
	// TODO: This should be done without using a branch somehow
	if (vectorLength > 0) {
		cardinality = cardinality * (stepWeight / vectorLength);
	}

	shape.move(sf::Vector2f(cardinality.x, 0.f));
	sf::Vector2<bool> collisionData = tilemap.GetCollisionData(this->shape.getGlobalBounds());
	if (!collisionData.x) {
		shape.move(sf::Vector2f(-cardinality.x, 0.f));
	}

	shape.move(sf::Vector2f(0.f, cardinality.y));
	collisionData = tilemap.GetCollisionData(this->shape.getGlobalBounds());
	if (!collisionData.y) {
		shape.move(sf::Vector2f(0.f, -cardinality.y));
	}

	// Handle animation
	this->UpdateAnimation(cardinality.x != 0.f, cardinality.x < 0.f);
}

sf::Sprite& engine::ControllableEntity::GetSpriteForModify() {
    return this->shape;
}
