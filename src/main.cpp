#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>

// TODO Implement a textbox

int main()
{
    sf::RenderWindow window( sf::VideoMode( { 400, 400 } ), "SFML works!" );

    sf::Font font("RedHatMono-Regular.ttf");
    sf::Text text(font);

    std::vector<char> in_stream{};

    while ( window.isOpen() )
        {
            while ( const std::optional event = window.pollEvent() )
                {
                    if ( event->is<sf::Event::Closed>() )
                        window.close();

                    if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
                        {
                            if (keyPressed->scancode == sf::Keyboard::Scan::Enter)
                                in_stream.push_back('\n');
                            if (keyPressed->scancode == sf::Keyboard::Scan::Backspace)
                                in_stream.pop_back();
                        }
                    if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
                        {
                            if (keyPressed->scancode == sf::Keyboard::Scan::Backspace)
                                in_stream.pop_back();
                        }
                    if (const auto* textEntered = event->getIf<sf::Event::TextEntered>())
                        {
                            if (textEntered->unicode < 128)
                                {
                                    const auto bounds = text.getLocalBounds();
                                    std::cout << "ASCII character typed: "
                                              << static_cast<char>(textEntered->unicode)
                                              << "| width :" << bounds.size.x
                                              << "| height :" << bounds.size.y
                                              << std::endl;
                                    in_stream.push_back(static_cast<char>(textEntered->unicode));
                                }

                        }

                    std::string str_in_stream(in_stream.begin(), in_stream.end());
                    text.setString(str_in_stream);
                }

            window.clear();
            window.draw(text);
            window.display();
        }
}
