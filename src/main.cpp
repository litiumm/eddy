#include <SFML/Graphics.hpp>
#include <iostream>

int main()
{
	sf::RenderWindow window( sf::VideoMode( { 200, 200 } ), "SFML works!" );

    sf::Font font("jetbrains.ttf");
    sf::Text text(font);

	while ( window.isOpen() )
	{
		while ( const std::optional event = window.pollEvent() )
		{
			if ( event->is<sf::Event::Closed>() )
				window.close();

            if (const auto* textEntered = event->getIf<sf::Event::TextEntered>())
                {
                    if (textEntered->unicode < 128)
                        {
                        std::cout << "ASCII character typed: "
                                  << static_cast<char>(textEntered->unicode)
                                  << std::endl;
                        text.setString(static_cast<char>(textEntered->unicode));
                        }

                }
		}

		window.clear();
        window.draw(text);
		window.display();
	}
}
