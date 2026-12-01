#include "Chao.hpp"
#include "Inimigo.hpp"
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

    void Chao::resolverColisao(Inimigo* inimigo) {
        if (!inimigo || !inimigo->isAtivo() || !inimigo->getFigura()) {
            return;
        }

        sf::Vector2f posicao = inimigo->getPosicao();
        const sf::Vector2f tamanho =
            inimigo->getFigura()->getGlobalBounds().size;
        const float maxY = std::max(
            y, y + altura - tamanho.y - 40.f);
        if (posicao.y >= maxY) {
            posicao.y = maxY;
            inimigo->setPosicao(posicao);
            inimigo->getFigura()->setPosition(posicao);
            inimigo->setNoChao(true);
        }
    }

    void Chao::executar() {
    }

    void Chao::salvar() {
        if (buffer) {
            *buffer << "CHAO ";
            salvarDataBuffer();
            *buffer << largura << " " << altura;
        }
    }
}