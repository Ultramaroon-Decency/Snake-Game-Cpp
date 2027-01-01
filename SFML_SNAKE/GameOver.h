#pragma once
#include <memory>
#include <optional>
#include <SFML/Graphics/Text.hpp>

#include "State.hpp"
#include "Game.h"

using namespace std;

class GameOver : public Engine::State
{
private:
	shared_ptr<Context> m_context;
	optional<sf::Text> m_gameOverTitle;
	optional<sf::Text> m_retryButton;
	optional<sf::Text> m_exitButton;

	bool m_isRetryButtonSelected;
	bool m_isRetryButtonPressed;

	bool m_isExitButtonPressed;
	bool m_isExitButtonSelected;
public:
	GameOver(shared_ptr<Context>& context);
	~GameOver();

	void Init() override;
	void ProcessInput() override;
	void Update(sf::Time deltaTime) override;
	void Draw() override;
};