#ifndef ENTIDADE_HPP
#define ENTIDADE_HPP

#include "Ente.hpp"
#include <fstream>
#include <ostream>

namespace forestry {

class Entidade : public Ente {
protected:
    float x;
    float y;
    std::ostream* buffer;
    sf::Texture textura;          // <- subiu de Jogador, Inimigo, Obstaculo e Projetil
    sf::RectangleShape corpo;     // <- subiu de Inimigo, Obstaculo, Projetil (e Jogador::figuraVisual)

public:
    explicit Entidade(sf::Vector2f posicao = sf::Vector2f(0.f, 0.f));
    virtual ~Entidade();
    void salvarDataBuffer();
    void setBuffer(std::ostream* saida);
    virtual void executar() = 0;
    virtual void salvar() = 0;
    sf::Vector2f getPosicao() const {
        return sf::Vector2f(x, y);
    }
    void setPosicao(sf::Vector2f p) { x = p.x; y = p.y; }
};

}
#endif
