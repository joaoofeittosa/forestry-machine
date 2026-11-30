#ifndef INIMIGO_HPP
#define INIMIGO_HPP

#include "Personagem.hpp"
#include <iosfwd>

namespace forestry {

    class Jogador;

    class Inimigo : public Personagem {
    protected:
        int nivelMaldade;
        bool ativo;
        Jogador* pJogador1;
        Jogador* pJogador2;
        sf::Texture textura;
        sf::RectangleShape corpo;
        bool noChao;
        float yAnterior;

        Jogador* getJogadorMaisProximo() const;
        sf::RectangleShape& getCorpo() { return corpo; }
        void moverHorizontal(float deslocamento);
        void atualizarGravidade();
        void salvarEstadoBase(const char* tipo);

    public:
        Inimigo(sf::Vector2f pos = sf::Vector2f(0.f, 0.f), int maldade = 1);
        virtual ~Inimigo();

        void setJogadores(Jogador* pJ1, Jogador* pJ2 = nullptr);
        int getNivelMaldade() const;

        virtual void danificar(Jogador* pJ) = 0;
        virtual void mover() = 0;
        virtual void executar() override;
        virtual void salvar() override;

        bool isAtivo() const;
        float getYAnterior() const;
        void setNoChao(bool valor);
        void restaurarEstadoBase(
            int vidas, bool ativo, sf::Vector2f velocidade,
            float yAnterior, bool noChao);
        virtual void receberDano(int dano);
        virtual int getDanoPisao() const;

    };

}

#endif