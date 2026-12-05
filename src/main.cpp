#include <iostream>
#include <SFML/Graphics.hpp>
#include "Mandelbrot.h"
#include "Config.h"

// Change colour of pixels based on divergance rate
sf::Color colourGradient(Complex coord)
{
    int result = doesDiverge(coord, 200);

    if (result == 0) {
        return sf::Color::Black;
    }
    if (result < 50) {
        return sf::Color::Blue;
    }
    if (result < 150) {
        return sf::Color::Cyan;
    }
    if (result < 250) {
        return sf::Color::Green;
    }
    if (result < 400) {
        return sf::Color::Yellow;
    }
    if (result < 550) {
        return sf::Color(255, 170, 0); // Orange
    }
    if (result < 750) {
        return sf::Color::Red;
    }
    if (result < 850) {
        return sf::Color::Magenta;
    }
    if (result < 1000) {
        return sf::Color::White;
    }
    else {
        return sf::Color(100, 100, 100);
    }
}

void displaySet(sf::Image& image, Complex centre)
{
    int zerocount = 0;
    Complex tempCompCoord;
    for (int y=0; y<HEIGHT; y++) {
        for (int x=0; x<WIDTH; x++) {
            tempCompCoord = genComplexCoord({x,y}, Zoom_Factor, centre);
            image.setPixel({x,y}, colourGradient(tempCompCoord));
        }
    }
}

double pan() 
{
    double CentreChange = (20/Zoom_Factor)*SCALE_FACTOR;
    return CentreChange;
}

int main() {

    convertAllCoords();
    sf::RenderWindow window(
        sf::VideoMode({WIDTH, HEIGHT}),
        "Mandelbrot Explorer"
    );

    // Make an image that will be used to change the colour of inddividual pixels - might add optimisations later
    sf::Image image({WIDTH, HEIGHT},  sf::Color::White);
    convertAllCoords();

    
    
    
        

    while (window.isOpen())
    {
        // Handle events
        while (const std::optional event = window.pollEvent())
        {
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Equal) {                    
                    Zoom_Factor += 0.5;
                    hasChanged = true;
                }
                if (key->code == sf::Keyboard::Key::Hyphen) {
                    if (Zoom_Factor > 1) {
                    Zoom_Factor -= 0.5;
                    hasChanged = true;  
                    }
                }
                if (key->code == sf::Keyboard::Key::Left) {
                    Centre.re -= pan();
                    hasChanged = true;

                }
                if (key->code == sf::Keyboard::Key::Right) {
                    Centre.re += pan();
                    hasChanged = true;  
                }
                if (key->code == sf::Keyboard::Key::Up) {
                    Centre.im += pan();
                    hasChanged = true;

                }
                if (key->code == sf::Keyboard::Key::Down) {
                    Centre.im -= pan();
                    hasChanged = true;  
                }
            }
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        if (hasChanged) {
            displaySet(image, Centre);
            hasChanged = false;
        }

        sf::Texture texture(image);
        sf::Sprite sprite(texture);

        // Clear previous frame
        window.clear(sf::Color::Black);

        // Drawing goes here
        window.draw(sprite);
        // Display the new frame
        window.display();
    }

}