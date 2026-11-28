#include "Rocha.hpp"
#include <algorithm>
#include <iostream>

namespace forestry {

namespace {
const float LARGURA_ROCHA = 130.f;
}

Rocha::Rocha(sf::Vector2f posicao, int altura)
    : Obstaculo(posicao, false),
      altura(std::max(1, altura))
{
    sf::RectangleShape* retangulo = new sf::RectangleShape(
        sf::Vector2f(LARGURA_ROCHA, static_cast<float>(this->altura)));
    retangulo->setPosition(posicao);
    if (textura.loadFromFile("Assets/Rocha.PNG")) {
        retangulo->setTexture(&textura, true);
        retangulo->setFillColor(sf::Color::White);
    } else {
        std::cerr << "Rocha: nao foi possivel carregar a textura da floresta."
                  << std::endl;
        retangulo->setFillColor(sf::Color::Green);
    }
    pFig = retangulo;
}

Rocha::~Rocha()
{
    delete pFig;
    pFig = nullptr;
}

void Rocha::executar()
{
}

void Rocha::obstaculizar(Jogador* p)
{
    resolverColisaoPlataforma(p);
}

void Rocha::salvar()
{
    salvarDataBuffer();
    if (buffer.is_open()) {
        buffer << " ROCHA " << altura << std::endl;
    }
}

}