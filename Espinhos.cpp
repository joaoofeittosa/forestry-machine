#include "Espinhos.hpp"

#include "Jogador.hpp"

#include <iostream>

namespace forestry {

namespace {
const sf::Vector2f TAMANHO_PADRAO_ESPINHOS(91.f, 82.f);
}

Espinhos::Espinhos(sf::Vector2f baseEsquerda)
    : Obstaculo(baseEsquerda, true)
{
    sf::RectangleShape* figura = new sf::RectangleShape(
        TAMANHO_PADRAO_ESPINHOS);

    if (textura.loadFromFile("Assets/Espinhos.png")) {
        const sf::Vector2u tamanhoTextura = textura.getSize();
        figura->setSize(sf::Vector2f(
            static_cast<float>(tamanhoTextura.x),
            static_cast<float>(tamanhoTextura.y)));
        figura->setTexture(&textura, true);
        figura->setFillColor(sf::Color::White);
    } else {
        std::cerr << "Espinhos: nao foi possivel carregar a textura."
                  << std::endl;
        figura->setFillColor(sf::Color::Red);
    }

    const sf::Vector2f posicao(
        baseEsquerda.x,
        baseEsquerda.y - figura->getSize().y);
    setPosicao(posicao);
    figura->setPosition(posicao);
    pFig = figura;
}

Espinhos::~Espinhos()
{
    delete pFig;
    pFig = nullptr;
}

void Espinhos::executar()
{
}

void Espinhos::obstaculizar(Jogador* p)
{
    if (p) {
        p->receberDano();
    }
}

void Espinhos::salvar()
{
    salvarDataBuffer();
    if (buffer.is_open()) {
        buffer << " ESPINHOS" << std::endl;
    }
}

}
