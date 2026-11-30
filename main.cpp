#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>

const int cellSize = 20;
const int gridWidth = 20;
const int gridHeight = 20;

std::vector<std::vector<int>> grid(gridHeight, std::vector<int>(gridWidth, 0));

void renderGrid(sf::RenderWindow& window) {
    window.clear();
    sf::RectangleShape cell(sf::Vector2f(cellSize - 1.0f, cellSize - 1.0f));
    for (int y = 0; y < gridHeight; ++y) {
        for (int x = 0; x < gridWidth; ++x) {
            if (grid[y][x] == 1) {
                cell.setPosition({static_cast<float>(x * cellSize), static_cast<float>(y * cellSize)});
                window.draw(cell);
            }
        }
    }
    window.display();
}

int main() {
    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned int>(gridWidth * cellSize), static_cast<unsigned int>(gridHeight * cellSize)}), "Game of Life");
    grid[1][2] = 1; grid[2][3] = 1; grid[3][1] = 1; grid[3][2] = 1; grid[3][3] = 1;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        renderGrid(window);
    }
    return 0;
}
