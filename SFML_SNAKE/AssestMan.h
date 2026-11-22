#pragma once

#include<map>
#include<memory>
#include <string>

#include<SFML/Graphics/Texture.hpp>
#include<SFML/Graphics/Font.hpp>

using namespace std;

namespace Engine {
	class AssestMan
	{
	private:
		map<int, unique_ptr<sf::Texture>> m_textures;
		map<int, unique_ptr<sf::Font>> m_font;
	public:
		AssestMan();
		~AssestMan();

		void AddTexture(int id, const string& filePath, bool wantrepeated = false);
		void AddFont(int id, const string& filePath);

		const sf::Texture& GetTexture(int id) const;
		const sf::Font& GetFont(int id) const;
	};
}
