#pragma once
#include <memory>
#include <optional>
#include <SFML/Graphics/Text.hpp>

#include "State.hpp"
#include "Game.h"

using namespace std;

class MainMenu  : public Engine::State
{
private:
	shared_ptr<Context> m_context;
	optional<sf::Text> m_gameTitle;
	optional<sf::Text> m_playButton;
	optional<sf::Text> m_exitButton;

	bool m_isPlayButtonSelected;
	bool m_isPlayButtonPressed;

	bool m_isExitButtonPressed;
	bool m_isExitButtonSelected;
public :
	MainMenu(shared_ptr<Context> &context);
	~MainMenu();

	void Init() override;
	void ProcessInput() override;
	void Update(sf::Time deltaTime) override;
	void Draw() override;
};