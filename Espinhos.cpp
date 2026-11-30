/*#include "Espinhos.hpp"

#include "Jogador.hpp"

#include <iostream>

namespace forestry {

namespace {
const sf::Vector2f TAMANHO_PADRAO_ESPINHOS(91.f, 82.f);
}

Espinhos::Espinhos(sf::Vector2f baseEsquerda)
    : Obstaculo(baseEsquerda, false)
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
    resolverColisaoPlataforma(p);
}

void Espinhos::salvar()
{
    salvarDataBuffer();
    if (buffer.is_open()) {
        buffer << " ESPINHOS" << std::endl;
    }
}

}
*/
#include "Espinhos.hpp"
#include "Jogador.hpp"
#include <algorithm>

namespace forestry {

Espinhos::Espinhos(sf::Vector2f pos, int danoEspinhos)
    : Obstaculo(pos, true),
      corpo(sf::Vector2f(108.f, 97.f)),
      danoEspinhos(danoEspinhos)
{
    corpo.setPosition(pos);
    pFig = &corpo;

    if (textura.loadFromFile("Assets/Espinhos.png")) {
        textura.setSmooth(false);
        corpo.setTexture(&textura, true);
    } else {
        // Cor sólida laranja/vermelha caso ainda não tenha imagem
        corpo.setFillColor(sf::Color(220, 90, 20));
    }
}

Espinhos::~Espinhos()
{
}

sf::FloatRect Espinhos::getLimitesDano() const
{
    const sf::FloatRect limites = corpo.getGlobalBounds();
    const float margemHorizontal = limites.size.x * 0.10f;
    return sf::FloatRect(
        sf::Vector2f(limites.position.x + margemHorizontal,
                     limites.position.y),
        sf::Vector2f(limites.size.x - 2.f * margemHorizontal,
                     limites.size.y));
}

void Espinhos::obstaculizar(Jogador* p)
{
    if (!p) return;

    const sf::FloatRect atual = p->getLimitesVisuais();
    const sf::FloatRect anterior = p->getLimitesVisuaisAnteriores();
    const float esquerda = std::min(anterior.position.x, atual.position.x);
    const float topo = std::min(anterior.position.y, atual.position.y);
    const float direita = std::max(
        anterior.position.x + anterior.size.x,
        atual.position.x + atual.size.x);
    const float base = std::max(
        anterior.position.y + anterior.size.y,
        atual.position.y + atual.size.y);
    const sf::FloatRect trajetoria(
        sf::Vector2f(esquerda, topo),
        sf::Vector2f(direita - esquerda, base - topo));
    if (trajetoria.findIntersection(getLimitesDano()).has_value()) {
        p->receberDano(danoEspinhos);
    }

    resolverColisaoPlataforma(p);
}

void Espinhos::executar()
{
}

void Espinhos::salvar()
{
    if (buffer) {
        *buffer << "ESPINHOS ";
        salvarDataBuffer();
        *buffer << danoEspinhos;
    }
}

}
