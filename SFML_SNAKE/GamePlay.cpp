#include "GamePlay.h"
#include <algorithm>
#include <SFML/Window/Event.hpp>
#include <stdlib.h>
#include <time.h>

using namespace std;

GamePlay::GamePlay(shared_ptr<Context>& context)
	: m_context(context), m_snakeDirection({16.f, 0.f}), m_elapsedTime(sf::Time::Zero)
{
	srand(static_cast<unsigned int>(time(nullptr)));
}

GamePlay::~GamePlay()
{

}

void GamePlay::Init()
{
	m_context->m_assests->AddTexture(GRASS, "assests/textures/grass.png", true);
	m_context->m_assests->AddTexture(SNAKE, "assests/textures/snake.png");
	m_context->m_assests->AddTexture(FOOD, "assests/textures/food.png");
	m_context->m_assests->AddTexture(WALL, "assests/textures/wall.png", true);

	m_grass.emplace(m_context->m_assests->GetTexture(GRASS));
	m_grass->setTextureRect(m_context->m_window->getViewport(m_context->m_window->getDefaultView()));

	for (auto& wall : m_walls)
	{
		wall.emplace(m_context->m_assests->GetTexture(WALL));
	}

	m_walls[0]->setTextureRect({{ 0, 0 },{ static_cast<int>(m_context->m_window->getSize().x), 16 } });
	m_walls[1]->setTextureRect({{ 0, 0 },{ static_cast<int>(m_context->m_window->getSize().x), 16 } });
	m_walls[1]->setPosition({0, static_cast<float>(m_context->m_window->getSize().y - 16) });

	m_walls[2]->setTextureRect({{ 0, 0 },{ 16, static_cast<int>(m_context->m_window->getSize().y) } });
	m_walls[3]->setTextureRect({{ 0, 0 },{ 16, static_cast<int>(m_context->m_window->getSize().y) } });
	m_walls[3]->setPosition({static_cast<float>(m_context->m_window->getSize().x - 16), 0.f });

	m_food.emplace(m_context->m_assests->GetTexture(FOOD));
	m_food->setPosition({
		static_cast<float>(m_context->m_window->getSize().x) / 2.f,
		static_cast<float>(m_context->m_window->getSize().y) / 2.f
		});

	m_snake.Init(m_context->m_assests->GetTexture(SNAKE));
}
void GamePlay::ProcessInput()
{
	while (const auto event = m_context->m_window->pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			m_context->m_window->close();
		}
		else if (event->is< sf::Event::KeyPressed>())
		{
			sf::Vector2f newDirection = m_snakeDirection;
			switch (event->getIf<sf::Event::KeyPressed>()->code)
			{
			case sf::Keyboard::Key::Up:
				newDirection = { 0.f, -16.f };
				break;

			case sf::Keyboard::Key::Down:
				newDirection = { 0.f, 16.f };
				break;
			
			case sf::Keyboard::Key::Left:
				newDirection = { -16.f, 0.f };
				break;
			
			case sf::Keyboard::Key::Right:
				newDirection = {16.f, 0.f};
				break;

			default:
				break;
			}
			if (abs(m_snakeDirection.x) != abs(newDirection.x) || abs(m_snakeDirection.y) != abs(newDirection.y))
			{
				m_snakeDirection = newDirection;
			}
		}
	}
}
void GamePlay::Update(sf::Time deltaTime)
{
	m_elapsedTime += deltaTime;
	{
		bool isOnWall = false;

		for (auto& wall : m_walls)
		{
			if (m_snake.IsOn(*wall))
			{
				//Todo:
				//Go to GameOver State
				break;
			}
		}

		if (m_snake.IsOn(*m_food))
		{
			m_snake.Grow(m_snakeDirection);

			int x = 0, y = 0;
			x = clamp<int>(rand() % m_context->m_window->getSize().x, 16, m_context->m_window->getSize().x - 2 * 16);
			y = clamp<int>(rand() % m_context->m_window->getSize().y, 16, m_context->m_window->getSize().y - 2 * 16);

			m_food->setPosition({ static_cast<float>(x), static_cast<float>(y)});

		}
		else
		{
			m_snake.Move(m_snakeDirection);
		}

		m_elapsedTime = sf::Time::Zero;
	}
}

void GamePlay::Draw()
{
	m_context->m_window->clear();
	m_context->m_window->draw(*m_grass);

	for (auto& wall : m_walls)
	{
		m_context->m_window->draw(*wall);
	}
	m_context->m_window->draw(*m_food);
	m_context->m_window->draw(m_snake);

	m_context->m_window->display();
}

void GamePlay::Pause()
{

}
void GamePlay::Start()
{

}