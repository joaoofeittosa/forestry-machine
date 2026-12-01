#ifndef CAVETRON_HPP
#define CAVETRON_HPP

#include "Inimigo.hpp"

namespace forestry {

class FaseCaverna;

class Cavetron : public Inimigo {
private:
    float tempoAtaque;
    bool ataqueIniciado;
    bool ataqueDesbloqueado() const;

public:
    explicit Cavetron(
        sf::Vector2f posicao = sf::Vector2f(0.f, 0.f),
        FaseCaverna* fase = nullptr);
    ~Cavetron() override;
    void danificar(Jogador* jogador) override;
    void receberDano(int dano) override;
    int getDanoPisao() const override;
    void mover() override;
    void executar() override;
    void salvar() override;
    void restaurarEstado(float tempo, bool iniciado);
};

}
#endif
