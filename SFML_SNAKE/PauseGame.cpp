#include "PauseGame.h"

using namespace std;

#include <SFML/Window/Event.hpp>

PauseGame::PauseGame(shared_ptr<Context>& context)
	: m_context(context)
{

}

PauseGame::~PauseGame()
{

}

void PauseGame::Init()
{
    m_context->m_assests->AddFont(MAIN_FONT, "assests/fonts/Fraunces-Italic.ttf");

    // Title
    m_pauseTitle.emplace(m_context->m_assests->GetFont(MAIN_FONT), "Paused");
    const auto bounds = m_pauseTitle->getLocalBounds();

    m_pauseTitle->setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
        });

    m_pauseTitle->setPosition({
        static_cast<float>(m_context->m_window->getSize().x) / 2.f,
        static_cast<float>(m_context->m_window->getSize().y) / 2.f
        });
}

void PauseGame::ProcessInput()
{
    while (const auto event = m_context->m_window->pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            m_context->m_window->close();
        }
        else if (event->is<sf::Event::KeyPressed>())
        {
            switch (event->getIf<sf::Event::KeyPressed>()->code)
            {
            case sf::Keyboard::Key::Escape:
            {
                m_context->m_states->PopCurrent();
                break;
            }
            default:
            {
                break;
            }
            }
        }
    }
}

void PauseGame::Update(sf::Time deltaTime)
{
}

void PauseGame::Draw()
{
    m_context->m_window->draw(*m_pauseTitle);
    m_context->m_window->display();
}