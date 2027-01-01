#pragma once
#include "State.hpp"
#include <memory>
#include <array>

#include <SFML/Graphics/Sprite.hpp>

#include "Game.h"


using namespace std;
class GamePlay : public Engine::State
{
private:
	shared_ptr<Context> m_context;
	optional<sf::Sprite> m_grass;
	optional<sf::Sprite> m_food;
	array<optional<sf::Sprite>, 4> m_walls;

	//Todo:
	//Add Snake
public:
	GamePlay(std::shared_ptr<Context> &context);
	~GamePlay();

	void Init() override;
	void ProcessInput() override;
	void Update(sf::Time deltaTime) override;
	void Draw() override;
	void Pause() override;
	void Start() override;
};



