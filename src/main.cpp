#include <iostream>
#include <SFML/Graphics.hpp>
#include "Mandelbrot.h"
#include "Config.h"

// Change colour of pixels based on divergance rate
sf::Color gradient(double currentIteration, double startIteration, double endIteration, sf::Color startColour, sf::Color endColour)
{
    sf::Color gradColour;
    double gradFactor = (currentIteration-startIteration) / (endIteration-startIteration);    
    
    gradColour.r = startColour.r + (endColour.r-startColour.r) * gradFactor;
    gradColour.b = startColour.b + (endColour.b-startColour.b) * gradFactor;
    gradColour.g = startColour.g + (endColour.g-startColour.g) * gradFactor;

    return gradColour;
}


sf::Color getColour(Complex coord)
{
    double result = doesDiverge(coord, Iterations);
    double percentResult = (result / Iterations);

    if (result == 0) {
        return sf::Color::Black;
    }
    if (percentResult >= 0 && percentResult < 0.01) {
        return gradient(result, 0, 0.01*Iterations, sf::Color::Black, Palette::deepNavy);
    }
    if (percentResult >= 0.01 && percentResult < 0.03) {
        return gradient(result, 0.01*Iterations, 0.03*Iterations, Palette::deepNavy, Palette::darkBlue);
    }
    if (percentResult >= 0.03 && percentResult < 0.08) {
        return gradient(result, 0.03*Iterations, 0.08*Iterations, Palette::darkBlue, Palette::royalBlue);
    }
    if (percentResult >= 0.08 && percentResult < 0.18) {
        return gradient(result, 0.08*Iterations, 0.18*Iterations, Palette::royalBlue, Palette::electricBlue);
    }
    if (percentResult >= 0.18 && percentResult < 0.35) {
        return gradient(result, 0.18*Iterations, 0.35*Iterations, Palette::electricBlue, Palette::brightCyan);
    }
    if (percentResult >= 0.35 && percentResult < 0.55) {
        return gradient(result, 0.35*Iterations, 0.55*Iterations, Palette::brightCyan, Palette::paleCyan);
    }
    if (percentResult >= 0.55 && percentResult < 0.75) {
        return gradient(result, 0.55*Iterations, 0.75*Iterations, Palette::paleCyan, Palette::goldenYellow);
    }
    if (percentResult >= 0.75 && percentResult < 0.90) {
        return gradient(result, 0.75*Iterations, 0.90*Iterations, Palette::goldenYellow, Palette::paleGold);
    }
    if (percentResult >= 0.90 && percentResult < 1.0) {
        return gradient(result, 0.90*Iterations, 1.0*Iterations, Palette::paleGold, sf::Color::White);
    }
    else {
        return sf::Color(100, 100, 100);
    }
}

void displaySet(sf::Image& image, Complex centre)
{
    int zerocount = 0;
    Complex tempCompCoord;
    for (unsigned int y=0; y<HEIGHT; y++) {
        for (unsigned int x=0; x<WIDTH; x++) {
            tempCompCoord = genComplexCoord({x,y}, Zoom_Factor, centre);
            image.setPixel({x,y}, getColour(tempCompCoord));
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

    sf::Texture texture(image);
    sf::Sprite sprite(texture);    


    while (window.isOpen())
    {
        // Handle events
        while (const std::optional event = window.pollEvent())
        {
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) 
            {
                if (key->code == sf::Keyboard::Key::Equal) {                    
                    Zoom_Factor *= 1.35;
                    hasChanged = true;
                }
                if (key->code == sf::Keyboard::Key::Hyphen) {
                    if (Zoom_Factor > 1) {
                    Zoom_Factor /= 1.35;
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
            
            else if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) 
            {
                if (wheel->wheel == sf::Mouse::Wheel::Vertical) {
                    if (wheel->delta>0) {
                        Zoom_Factor *= 1.35f;
                        hasChanged = true;
                    } 
                    else if (wheel->delta<0) {
                        Zoom_Factor /= 1.35f;
                        hasChanged = true;
                    }
                }
            } 

            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        if (hasChanged) {
            displaySet(image, Centre);
            texture.update(image);
            hasChanged = false;
        }



        // Clear previous frame
        window.clear(sf::Color::Black);

        // Drawing goes here
        window.draw(sprite);
        // Display the new frame
        window.display();
    }

}