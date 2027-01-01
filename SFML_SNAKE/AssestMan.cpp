#include "AssestMan.h"

Engine::AssestMan::AssestMan() {

}
Engine::AssestMan::~AssestMan() {

}

void Engine::AssestMan::AddTexture(int id, const string& filePath, bool wantrepeated) {
	if (m_textures.find(id) != m_textures.end())
		return;

	auto texture = make_unique<sf::Texture>();

	if (texture->loadFromFile(filePath))
	{
		texture->setRepeated(wantrepeated);
		m_textures[id] = move(texture);
	}
}
void Engine::AssestMan::AddFont(int id, const string& filePath) {
	if (m_font.find(id) != m_font.end())
		return;

	auto font = make_unique<sf::Font>();

	if (font->openFromFile(filePath)) {
		m_font[id] = move(font);
	}
}

const sf::Texture& Engine::AssestMan::GetTexture(int id) const {
	return *(m_textures.at(id).get());
}
const sf::Font& Engine::AssestMan::GetFont(int id) const {
	return *(m_font.at(id).get());
}