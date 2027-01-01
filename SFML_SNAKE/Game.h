#pragma once

#include<memory>
#include<SFML/Graphics/RenderWindow.hpp>
#include "AssestMan.h"
#include "StateMan.h"

using namespace std;

enum AssestId
{
	MAIN_FONT = 0,
	GRASS,
	FOOD,
	WALL,
	SNAKE
};

struct Context {
	unique_ptr<Engine::AssestMan> m_assests;
	unique_ptr<Engine::StateMan> m_states;
	unique_ptr<sf::RenderWindow> m_window;

	Context() {
		m_assests = make_unique<Engine::AssestMan>();
		m_states = make_unique<Engine::StateMan>();
		m_window = make_unique<sf::RenderWindow>();
	}
};

class Game
{
private:
	shared_ptr<Context> m_context;
	const sf::Time FRAMES_PER_SECOND = sf::seconds(1.f / 60.f);
public:
	Game();
	~Game();

	void Run();
};

