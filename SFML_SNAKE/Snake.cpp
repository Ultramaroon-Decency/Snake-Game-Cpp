#include "Snake.h"

Snake::Snake() = default;

Snake::~Snake() = default;

void Snake::Init(const sf::Texture& texture)
{
	float x = 16.f;

	m_body.clear();

	for (int i = 0; i < 4; ++i)
	{
		m_body.emplace_back(texture);
		m_body.back().setPosition({ x, 16.f });
		x += 16.f;
	}

	m_head = std::prev(m_body.end());
	m_tail = m_body.begin();
}


void Snake::Move(const sf::Vector2f& direction)
{
	m_tail->setPosition(m_head->getPosition() + direction);
	m_head = m_tail;
	++m_tail;

	if (m_tail == m_body.end())
	{
		m_tail = m_body.begin();
	}
}

bool Snake::IsOn(const sf::Sprite& other) const
{
	return other.getGlobalBounds().findIntersection(m_head->getGlobalBounds()).has_value();
}

void Snake::Grow(const sf::Vector2f& direction)
{
	const sf::Texture& texture = m_head->getTexture();
	const sf::Vector2f position = m_head->getPosition() + direction;

	m_head = m_body.emplace(next(m_head), texture);
	m_head->setPosition(position);
}
bool Snake::isSelfIntersecting() const
{
	bool flag = false;

	for (auto piece = m_body.begin(); piece != m_body.end(); ++piece)
	{
		if (m_head != piece)
		{
			flag = IsOn(*piece);

			if (flag) break;
		}
	}

	return flag;
}
void Snake::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	for (auto& piece : m_body)
	{
		target.draw(piece);
	}
}
