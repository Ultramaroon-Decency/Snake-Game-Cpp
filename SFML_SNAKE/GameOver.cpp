#include "GameOver.h"
using namespace std;
#include "GamePlay.h"

#include <SFML/Window/Event.hpp>



GameOver::GameOver(shared_ptr<Context>& context)
	:m_context(context),
	m_isRetryButtonPressed(false),
	m_isExitButtonPressed(false),
	m_isExitButtonSelected(false),
	m_isRetryButtonSelected(true)
{

}

GameOver::~GameOver()
{

}

void GameOver::ProcessInput()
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
				if (!m_isRetryButtonSelected)
				{
					m_isRetryButtonSelected = true;
					m_isExitButtonSelected = false;
				}
				break;
			}
			case sf::Keyboard::Key::Down:
			{
				if (!m_isExitButtonSelected)
				{
					m_isRetryButtonSelected = false;
					m_isExitButtonSelected = true;
				}
				break;
			}
			case sf::Keyboard::Key::Enter:
			{
				m_isRetryButtonPressed = false;
				m_isExitButtonPressed = false;

				if (m_isRetryButtonSelected) {
					m_isRetryButtonPressed = true;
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

void GameOver::Init()
{
	float centerX = static_cast<float>(m_context->m_window->getSize().x) / 2.f;
	float centerY = static_cast<float>(m_context->m_window->getSize().y) / 2.f;

	//Title
	m_context->m_assests->AddFont(MAIN_FONT, "assests/fonts/Fraunces-Italic.ttf");
	m_gameOverTitle.emplace((m_context->m_assests->GetFont(MAIN_FONT)), ("Game Over"));
	const sf::FloatRect bounds = m_gameOverTitle->getLocalBounds();
	m_gameOverTitle->setOrigin(bounds.position + bounds.size / 2.f);
	m_gameOverTitle->setPosition({ centerX, centerY - 150.f });

	//Play Button
	m_retryButton.emplace((m_context->m_assests->GetFont(MAIN_FONT)), ("Retry"));
	const sf::FloatRect bounds1 = m_retryButton->getLocalBounds();
	m_retryButton->setOrigin(bounds1.position + bounds1.size / 2.f);
	m_retryButton->setPosition({ centerX, centerY - 50.f });
	m_retryButton->setCharacterSize(20);

	//Exit Button
	m_exitButton.emplace((m_context->m_assests->GetFont(MAIN_FONT)), ("Exit"));
	const sf::FloatRect bounds2 = m_exitButton->getLocalBounds();
	m_exitButton->setOrigin(bounds2.position + bounds2.size / 2.f);
	m_exitButton->setPosition({ centerX, centerY + 50.f });
	m_exitButton->setCharacterSize(20);
}

void GameOver::Update(sf::Time deltaTime) {
	if (m_isRetryButtonSelected) {
		m_retryButton->setFillColor(sf::Color::Black);
		m_exitButton->setFillColor(sf::Color::White);
	}
	else
	{
		m_exitButton->setFillColor(sf::Color::Black);
		m_retryButton->setFillColor(sf::Color::White);
	}
	if (m_isRetryButtonPressed) {
		m_context->m_states->Add(make_unique<GamePlay>(m_context), true);
	}
	else if (m_isExitButtonPressed) {
		m_context->m_window->close();
	}
}

void GameOver::Draw() {
	m_context->m_window->clear(sf::Color::Green);
	m_context->m_window->draw(*m_gameOverTitle);
	m_context->m_window->draw(*m_retryButton);
	m_context->m_window->draw(*m_exitButton);

	m_context->m_window->display();
}
