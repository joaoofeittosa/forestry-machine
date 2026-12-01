#ifndef CHAO_HPP
#define CHAO_HPP

#include "Entidade.hpp"

namespace forestry
{
    class Inimigo;
    class Jogador;

    class Chao : public Entidade {
    private:
        float largura;
        float altura;

    public:
        Chao(float x, float y, float largura, float altura);
        virtual ~Chao();

        void definirLimites(float x, float y, float largura, float altura);
        void resolverColisao(Jogador* jogador);
        void resolverColisao(Inimigo* inimigo);
        virtual void executar();
        virtual void salvar();
    };
}
#endif