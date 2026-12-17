#include "GameState.h"
#include <fstream>

void GameState::capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki) {
    paddlePosition = sf::Vector2f(paletka.getx(), paletka.gety());
    ballPosition = sf::Vector2f(pilka.getx(), pilka.gety());
    ballVelocity = sf::Vector2f(pilka.getvx(), pilka.getvy());
    blocks.clear();
    blocks.reserve(bloki.size());

    for (const auto& blok : bloki) {
        if (!blok.isDestroyed()) {
            sf::Vector2f pos = blok.getPosition();
            blocks.push_back({pos.x, pos.y, blok.getHP()});
        }
    }
}

bool GameState::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) return false;
    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " " 
     << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "BLOCKS_COUNT " << blocks.size() << "\n";
    for (const auto& block : blocks) {
    file << block.x << " " << block.y << " " << block.hp << "\n";
    }
    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;
    std::string label;
    if (file >> label >> paddlePosition.x >> paddlePosition.y) {
        // Dane wczytane do zmiennych tymczasowych w GameState
    }

    if (file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y) {
        // ...
    }
    int blocksCount;
    file >> label >> blocksCount;   
    blocks.clear(); 
    for (int i = 0; i < blocksCount; ++i) {
        float x, y;
        int hp;
        file >> x >> y >> hp;
        blocks.push_back({x, y, hp});
    }
    file.close();
    return true;
}

void GameState::apply(Paletka& p, Pilka& b, std::vector<Stone>& stones) {
    p.setPosition(paddlePosition);
    b.reset(ballPosition, ballVelocity);
    stones.clear();
    stones.reserve(blocks.size());
    sf::Vector2f size(105.f, 25.f);
    for (const auto& data : blocks) {
        stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
    }
}