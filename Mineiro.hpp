#ifndef MINEIRO_HPP
#define MINEIRO_HPP

#include "Inimigo.hpp"

namespace forestry {

class Fase;

class Mineiro : public Inimigo {
private:
    float velocidadeBase;
    float alcanceVisao;
    float tempoArremesso;
    float intervaloArremesso;
    bool primeiroDisparo;

public:
    Mineiro(sf::Vector2f pos = sf::Vector2f(0.f, 0.f), Fase* fase = nullptr);
    virtual ~Mineiro();
    void danificar(Jogador* pJ) override;
    void mover() override;
    void executar() override;
    void salvar() override;
    void restaurarEstado(float tempo, bool primeiro);
};

}
#endif