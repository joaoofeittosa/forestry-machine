#include "Personagem.hpp"

namespace forestry {

Personagem::Personagem(sf::Vector2f posicao, int vidas) :
    Entidade(posicao),
    num_vidas(vidas),
    velocidade(0.f, 0.f),
    noChao(false),
    yAnterior(posicao.y)
{
}

Personagem::~Personagem()
{
}

void Personagem::setNoChao(bool valor)
{
    noChao = valor;
    if (valor && velocidade.y > 0.f) {
        velocidade.y = 0.f;
    }
}

float Personagem::getYAnterior() const
{
    return yAnterior;
}

}

