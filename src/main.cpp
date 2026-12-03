#include <iostream>
#include <SFML/Graphics.hpp>
#include "Mandelbrot.h"
#include "Config.h"

void displaySet(sf::Image& image)
{
    int zerocount = 0;
    Complex tempCompCoord;
    for (int y=0; y<HEIGHT; y++) {
        for (int x=0; x<WIDTH; x++) {
            tempCompCoord = genComplexCoord({x,y});
            int result = doesDiverge(tempCompCoord);

            if (result == 0){   
                image.setPixel({x,y}, sf::Color::Black);
            } else {
                image.setPixel({x,y}, sf::Color::White);
                zerocount ++;
            }
        }
    }
    std::cout << zerocount;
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

    // for (int y=0; y<HEIGHT; y++) {
    //     for (int x=0; x<WIDTH; x++) {
    //         Complex compCoord = genComplexCoord({x,y});
    //         std::cout << "(" << compCoord.re <<", " << compCoord.im <<  ") Diverges at: "<< doesDiverge(compCoord);
    //     }
    // }    
    
    displaySet(image);
        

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