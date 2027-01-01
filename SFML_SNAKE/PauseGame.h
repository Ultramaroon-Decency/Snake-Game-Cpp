#pragma once
using namespace std;

#include <memory>

#include <SFML/Graphics/Text.hpp>

#include "State.hpp"
#include "Game.h"

class PauseGame : public Engine::State
{
private:
	shared_ptr<Context> m_context;
	optional<sf::Text> m_pauseTitle;

public:
	PauseGame(shared_ptr<Context>& context);
	~PauseGame();

	void Init() override;
	void ProcessInput() override;
	void Update(sf::Time deltaTime) override;
	void Draw() override;
};

