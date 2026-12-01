#include "Espinhos.hpp"
#include "Jogador.hpp"
#include <algorithm>

namespace forestry {
Espinhos::Espinhos(sf::Vector2f pos, int danoEspinhos)
    : Obstaculo(pos, true),
      danoEspinhos(danoEspinhos)
{
    corpo.setSize(sf::Vector2f(108.f, 97.f));
      corpo.setPosition(pos);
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
