#ifndef FASE_FLORESTA_HPP
#define FASE_FLORESTA_HPP

#include "Fase.hpp"

namespace forestry {

    class Jogador;

    class FaseFloresta : public Fase {
    private:
        Jogador* pJogador1;
        Jogador* pJogador2;
        sf::Texture texturaFundo;

    protected:
        bool restaurarEntidade(
            const std::string& tipo, std::istream& entrada) override;

    public:
        FaseFloresta(
            Jogador* jogador1, Jogador* jogador2 = nullptr,
            bool criarConteudo = true);
        virtual ~FaseFloresta();

        virtual void executar() override;
        virtual void criarInimigos() override;   
        virtual void criarPlataformas() override;
        virtual void criarObstaculos() override;
        virtual void criarCenario() override;    
    };
}

#endif


