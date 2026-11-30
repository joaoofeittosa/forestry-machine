#ifndef MINEIRO_HPP
#define MINEIRO_HPP

#include "Inimigo.hpp"

namespace forestry {

    class Fase;

    class Mineiro : public Inimigo {
    private:
        Fase* pFase;
        float velocidadeBase;
        float alcanceVisao;
        float tempoArremesso;
        float intervaloArremesso;
        bool primeiroDisparo;

        void arremessar(Jogador* alvo);

    public:
        Mineiro(sf::Vector2f pos = sf::Vector2f(0.f, 0.f), Fase* fase = nullptr);
        virtual ~Mineiro();

        void setFase(Fase* fase);

        void danificar(Jogador* pJ) override;
        void mover() override;
        void executar() override;
        void salvar() override;
        void restaurarEstado(float tempo, bool primeiro);
    };

}

#endif
