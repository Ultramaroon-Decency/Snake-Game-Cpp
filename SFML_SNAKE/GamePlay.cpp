#include "GamePlay.h"

#include <SFML/Window/Event.hpp>

using namespace std;

GamePlay::GamePlay(shared_ptr<Context>& context)
	: m_context(context)
{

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

}
void GamePlay::ProcessInput()
{
	while (const auto event = m_context->m_window->pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			m_context->m_window->close();
		}
	}
}
void GamePlay::Update(sf::Time deltaTime)
{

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

	m_context->m_window->display();
}

void GamePlay::Pause()
{

}
void GamePlay::Start()
{

}