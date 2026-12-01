#ifndef PERSONAGEM_HPP
#define PERSONAGEM_HPP

#include "Entidade.hpp"

namespace forestry {

class Personagem : public Entidade {
protected:
    int num_vidas;
    sf::Vector2f velocidade;
    bool noChao;        // <- subiu de Jogador e Inimigo
    float yAnterior;    // <- subiu de Jogador e Inimigo

public:
    explicit Personagem(sf::Vector2f posicao = sf::Vector2f(0.f, 0.f),
                        int vidas = 1);
    virtual ~Personagem();
    virtual void executar() = 0;
    virtual void salvar() = 0;
    virtual void mover() = 0;
    int geVidas() const {
        return num_vidas;
    }
    sf::Vector2f getVelocidade() const { return velocidade; }
    void setVelocidade(sf::Vector2f v) { velocidade = v; }
    void setNoChao(bool valor);          // <- subiu de Jogador e Inimigo
    float getYAnterior() const;          // <- subiu de Jogador e Inimigo
};

}
#endif