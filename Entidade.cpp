#include "Entidade.hpp"


namespace forestry {


Entidade::Entidade(sf::Vector2f posicao) :
    Ente(),
    x(posicao.x),
    y(posicao.y),
    buffer(nullptr)
{
}


Entidade::~Entidade() = default;


void Entidade::salvarDataBuffer()
{
    if (buffer) {
        *buffer << x << " " << y << " ";
    }
}

void Entidade::setBuffer(std::ostream* saida)
{
    buffer = saida;
}


}

