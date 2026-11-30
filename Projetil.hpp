#ifndef PROJETIL_HPP
#define PROJETIL_HPP

#include "Entidade.hpp"

namespace forestry {

    class Jogador;

    class Projetil : public Entidade {
    private:
        sf::Vector2f velocidade;
        sf::Texture textura;
        int dano;
        bool ativo;
        bool atravessarObstaculos;
        bool ehPedra;
        sf::RectangleShape corpo;

    public:
        Projetil(sf::Vector2f pos = sf::Vector2f(0.f, 0.f),
                 sf::Vector2f vel = sf::Vector2f(0.f, 0.f),
                 int danoProjetil = 15,
                 bool atravessarObstaculos = false,
                 bool usarPedra = false);
        virtual ~Projetil();

        bool isAtivo() const;
        bool deveAtravessarObstaculos() const;
        void desativar();

        void danificar(Jogador* pJ);
        void colidirObstaculo();

        void executar() override;
        void salvar() override;
    };

}

#endif
