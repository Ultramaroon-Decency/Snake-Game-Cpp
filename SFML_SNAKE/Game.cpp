#include "Game.h"
#include <SFML/Graphics/CircleShape.hpp>
#include<SFML/Window/Event.hpp>
#include "MainMenu.h"
using namespace std;

Game::Game() : m_context(make_shared<Context>()) {
	m_context->m_window->create(sf::VideoMode({ 640, 352 }), "Snake Game!", sf::Style::Close);
    m_context->m_states->Add(make_unique<MainMenu>(m_context));
}

Game::~Game() {

}

void Game::Run() {
    sf::CircleShape shape(100.f);                                
    shape.setFillColor(sf::Color::Green);

    sf::Clock clock;
    sf::Time timeSinceLastframe = sf::Time::Zero;



    while (m_context->m_window->isOpen())
    {
        timeSinceLastframe += clock.restart();

        while (timeSinceLastframe > FRAMES_PER_SECOND) {
            timeSinceLastframe -= FRAMES_PER_SECOND;

            //Todo:
            m_context->m_states->ProcessStateChange();
            m_context->m_states->GetCurrent()->ProcessInput();
            m_context->m_states->GetCurrent()->Update(FRAMES_PER_SECOND);
            m_context->m_states->GetCurrent()->Draw();
            
        }

        // while (const auto event = m_context->m_window->pollEvent())
        // {
        //     if (event->is<sf::Event::Closed>())
        //         m_context->m_window->close();
        // }

        //m_context->m_window->clear();
        //m_context->m_window->draw(shape);
        //m_context->m_window->display();
    }
}