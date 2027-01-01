#include "MainMenu.h"
using namespace std;
#include <SFML/Window/Event.hpp>
#include "GamePlay.h"

MainMenu::MainMenu(shared_ptr<Context>& context)
	:m_context(context),
	m_isPlayButtonPressed(false),
	m_isExitButtonPressed(false),
	m_isExitButtonSelected(false),
	m_isPlayButtonSelected(true)
{

}

MainMenu::~MainMenu()
{

}

void MainMenu::ProcessInput()
{
	while (const auto event = m_context->m_window->pollEvent())
	{
		if (event->is<sf::Event::Closed>()) {
			m_context->m_window->close();
		}
		else if (event->is<sf::Event::KeyPressed>())
		{
			switch (event->getIf<sf::Event::KeyPressed>()->code)
			{
			case sf::Keyboard::Key::Up: {
				if (!m_isPlayButtonSelected)
				{
					m_isPlayButtonSelected = true;
					m_isExitButtonSelected = false;
				}
				break;
			}
			case sf::Keyboard::Key::Down:
			{
				if (!m_isExitButtonSelected)
				{
					m_isPlayButtonSelected = false;
					m_isExitButtonSelected = true;
				}
				break;
			}
			case sf::Keyboard::Key::Enter:
			{
				m_isPlayButtonPressed = false;
				m_isExitButtonPressed = false;

				if (m_isPlayButtonSelected) {
					m_isPlayButtonPressed = true;
				}
				else {
					m_isExitButtonPressed = true;
				}
				break;
			}
			}
		}
	}
}

void MainMenu::Init()
{
	float centerX = static_cast<float>(m_context->m_window->getSize().x) / 2.f;
	float centerY = static_cast<float>(m_context->m_window->getSize().y) / 2.f;

	//Title
	m_context->m_assests->AddFont(MAIN_FONT, "assests/fonts/Fraunces-Italic.ttf");
	m_gameTitle.emplace((m_context->m_assests->GetFont(MAIN_FONT)), ("Snake Game"));
	const sf::FloatRect bounds = m_gameTitle->getLocalBounds();
	m_gameTitle->setOrigin(bounds.position + bounds.size / 2.f);
	m_gameTitle->setPosition({ centerX, centerY - 150.f });

	//Play Button
	m_playButton.emplace((m_context->m_assests->GetFont(MAIN_FONT)), ("Play"));
	const sf::FloatRect bounds1 = m_playButton->getLocalBounds();
	m_playButton->setOrigin(bounds1.position + bounds1.size / 2.f);
	m_playButton->setPosition({ centerX, centerY - 50.f });
	m_playButton->setCharacterSize(20);

	//Exit Button
	m_exitButton.emplace((m_context->m_assests->GetFont(MAIN_FONT)), ("Exit"));
	const sf::FloatRect bounds2 = m_exitButton->getLocalBounds();
	m_exitButton->setOrigin(bounds2.position + bounds2.size / 2.f);
	m_exitButton->setPosition({ centerX, centerY + 50.f });
	m_exitButton->setCharacterSize(20);
}

void MainMenu::Update(sf::Time deltaTime) {
	if (m_isPlayButtonSelected) {
		m_playButton->setFillColor(sf::Color::Black);
		m_exitButton->setFillColor(sf::Color::White);
	}
	else
	{
		m_exitButton->setFillColor(sf::Color::Black);
		m_playButton->setFillColor(sf::Color::White);
	}
	if (m_isPlayButtonPressed) {
		m_context->m_states->Add(make_unique<GamePlay> (m_context), true);
	}
	else if (m_isExitButtonPressed) {
		m_context->m_window->close();
	}
}

void MainMenu::Draw() {
	m_context->m_window->clear(sf::Color::Green);
	m_context->m_window->draw(*m_gameTitle);
	m_context->m_window->draw(*m_playButton);
	m_context->m_window->draw(*m_exitButton);

	m_context->m_window->display();
}