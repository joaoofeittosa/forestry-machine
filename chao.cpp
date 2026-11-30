#include "Chao.hpp"
#include "Jogador.hpp"
#include <algorithm>

namespace forestry
{
    Chao::Chao(float x, float y, float largura, float altura)
    : Entidade(sf::Vector2f(x, y)),
      largura(largura),
      altura(altura) {
    }

    Chao::~Chao() {
    }

    void Chao::definirLimites(float novoX, float novoY,
                              float novaLargura, float novaAltura) {
        setPosicao(sf::Vector2f(novoX, novoY));
        largura = novaLargura;
        altura = novaAltura;
    }

    void Chao::resolverColisao(Jogador* jogador) {
        if (!jogador || !jogador->getFigura()) {
            return;
        }

        const sf::Vector2f tamanhoFigura =
            jogador->getFigura()->getGlobalBounds().size;
        sf::Vector2f posicao = jogador->getPosicao();
        const float margemInferior = 40.f;
        const float maxX = std::max(x, x + largura - tamanhoFigura.x);
        const float maxY = std::max(
            y, y + altura - tamanhoFigura.y - margemInferior);
        const bool atingiuChao = posicao.y >= maxY;

        posicao.x = std::clamp(posicao.x, x, maxX);
        posicao.y = std::clamp(posicao.y, y, maxY);
        jogador->setPosicao(posicao);
        jogador->getFigura()->setPosition(posicao);
        if (atingiuChao) {
            jogador->setNoChao(true);
        }
    }

    void Chao::executar() {
    }

    void Chao::salvar() {
        salvarDataBuffer();
        buffer << " CHAO";
    }
}