#include "Rocha.hpp"
#include "Jogador.hpp"
#include <algorithm>
#include <iostream>
#include <random>

namespace forestry {

namespace {
const float LARGURA_ROCHA = 130.f;

bool ocorrerDanoDaPlataforma()
{
    static std::mt19937 gerador(std::random_device{}());
    return std::uniform_int_distribution<int>(
        1, 1000000)(gerador) == 1;
}
}

Rocha::Rocha(
    sf::Vector2f posicao,
    int altura,
    const std::string& caminhoTextura)
    : Obstaculo(posicao, false),
      altura(std::max(1, altura))
{
    sf::RectangleShape* retangulo = new sf::RectangleShape(
        sf::Vector2f(LARGURA_ROCHA, static_cast<float>(this->altura)));
    retangulo->setPosition(posicao);
    if (textura.loadFromFile(caminhoTextura)) {
        retangulo->setTexture(&textura, true);
        retangulo->setFillColor(sf::Color::White);
    } else {
        std::cerr << "Rocha: nao foi possivel carregar " << caminhoTextura
                  << "." << std::endl;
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
    if (p && p->getVelocidade().y > 0.f) {
        const sf::FloatRect limitesRocha = pFig->getGlobalBounds();
        const sf::FloatRect jogadorAtual = p->getLimitesVisuais();
        const sf::FloatRect jogadorAnterior =
            p->getLimitesVisuaisAnteriores();
        const float peAnterior =
            jogadorAnterior.position.y + jogadorAnterior.size.y;
        const float peAtual =
            jogadorAtual.position.y + jogadorAtual.size.y;
        const bool sobrepoeHorizontalmente =
            jogadorAtual.position.x
                < limitesRocha.position.x + limitesRocha.size.x
            && jogadorAtual.position.x + jogadorAtual.size.x
                > limitesRocha.position.x;
        const bool pousouNaRocha =
            peAnterior <= limitesRocha.position.y + 1.f
            && peAtual >= limitesRocha.position.y - 1.f
            && sobrepoeHorizontalmente;
        if (pousouNaRocha && ocorrerDanoDaPlataforma()) {
            p->receberDano(5);
        }
    }

    resolverColisaoPlataforma(p);
}

void Rocha::salvar()
{
    if (buffer) {
        *buffer << "ROCHA ";
        salvarDataBuffer();
        *buffer << altura;
    }
}

}