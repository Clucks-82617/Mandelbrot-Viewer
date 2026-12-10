#pragma once
#include "Types.h"
#include <vector>
#include <SFML/Graphics/Color.hpp>

const int WIDTH = 800;
const int HEIGHT = 600;

const double SCALE_FACTOR = 3.5/WIDTH;

inline double Iterations = 200.0;
inline bool hasChanged = true;
inline double Zoom_Factor = 1.00;
inline Complex Centre = {-0.5, 0.0};
inline std::vector<std::vector<Complex>> compCoords(HEIGHT, std::vector<Complex>(WIDTH));


// Slightly tweaked values from google

namespace Palette {
    const sf::Color deepNavy(0, 0, 45);
    const sf::Color darkBlue(0, 15, 110);
    const sf::Color royalBlue(0, 45, 190);
    const sf::Color electricBlue(0, 110, 255);
    const sf::Color brightCyan(0, 200, 255);
    const sf::Color paleCyan(130, 235, 255);
    const sf::Color paleGold(255, 220, 130);
    const sf::Color goldenYellow(255, 190, 50);
}