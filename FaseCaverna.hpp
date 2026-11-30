#ifndef FASE_CAVERNA_HPP
#define FASE_CAVERNA_HPP

#include "Fase.hpp"

namespace forestry {

class Jogador;
class Mineiro;

class FaseCaverna : public Fase {
private:
    Jogador* pJogador1;
    Jogador* pJogador2;
    Mineiro* mineiro1;
    Mineiro* mineiro2;
    sf::Texture texturaFundo;

public:
    FaseCaverna(Jogador* jogador1, Jogador* jogador2 = nullptr);
    ~FaseCaverna() override;

    void executar() override;
    void criarInimigos() override;
    void criarObstaculo() override;
    void criarCenario() override;
    bool todosMineirosDerrotados() const;
};

}

#endif