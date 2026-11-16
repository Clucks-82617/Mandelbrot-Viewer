#include <iostream>
#include <SFML/Graphics.hpp>
#include "Mandelbrot.h"

int main() {

sf::RenderWindow window(
    sf::VideoMode({800, 600}),
    "Mandelbrot Explorer"
);


while (window.isOpen())
{
    // Handle events
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
        }
    }

    // Clear previous frame
    window.clear(sf::Color::Black);

    // Drawing goes here

    // Display the new frame
    window.display();
}

}