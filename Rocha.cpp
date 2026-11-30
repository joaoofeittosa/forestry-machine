#include "Rocha.hpp"
#include "Jogador.hpp"

#include <algorithm>
#include <iostream>

namespace forestry {

namespace {
const float LARGURA_ROCHA = 130.f;
}

Rocha::Rocha(sf::Vector2f posicao, int altura)
    : Obstaculo(posicao, false),
      altura(std::max(1, altura))
{
    sf::RectangleShape* retangulo = new sf::RectangleShape(
        sf::Vector2f(LARGURA_ROCHA, static_cast<float>(this->altura)));
    retangulo->setPosition(posicao);
    if (textura.loadFromFile("Assets/Rocha.PNG")) {
        retangulo->setTexture(&textura, true);
        retangulo->setFillColor(sf::Color::White);
    } else {
        std::cerr << "Rocha: nao foi possivel carregar a textura da floresta."
                  << std::endl;
        retangulo->setFillColor(sf::Color::Green);
    }
    pFig = retangulo;
}

Rocha::~Rocha()
{
    delete pFig;
    pFig = nullptr;
}

void Rocha::executar()
{
}

void Rocha::obstaculizar(Jogador* p)
{
    if (!p || !p->getFigura() || !pFig) {
        return;
    }

    const sf::FloatRect jogador = p->getLimitesVisuais();
    const sf::FloatRect jogadorAnterior = p->getLimitesVisuaisAnteriores();
    const sf::FloatRect limitesColisao = p->getFigura()->getGlobalBounds();
    const sf::FloatRect rocha = pFig->getGlobalBounds();
    const sf::Vector2f velocidade = p->getVelocidade();
    const float esquerda = rocha.position.x;
    const float direita = esquerda + rocha.size.x;
    const float topo = rocha.position.y;
    const float base = topo + rocha.size.y;
    const bool sobrepoeHorizontalmente =
        jogador.position.x < direita
        && jogador.position.x + jogador.size.x > esquerda;
    const float peAnterior =
        jogadorAnterior.position.y + jogadorAnterior.size.y;
    const float peAtual = jogador.position.y + jogador.size.y;
    const bool sobrepoeVerticalmente =
        jogador.position.y < base
        && jogador.position.y + jogador.size.y >= topo - 1.f;
    const bool cruzouTopo =
        velocidade.y > 0.f
        && peAnterior <= topo + 1.f
        && peAtual >= topo - 1.f
        && sobrepoeHorizontalmente;
    const bool cruzouBase =
        velocidade.y < 0.f
        && jogadorAnterior.position.y >= base
        && jogador.position.y <= base
        && sobrepoeHorizontalmente;
    const bool cruzouLadoEsquerdo =
        velocidade.x > 0.f
        && jogadorAnterior.position.x + jogadorAnterior.size.x <= esquerda
        && jogador.position.x + jogador.size.x >= esquerda
        && sobrepoeVerticalmente;
    const bool cruzouLadoDireito =
        velocidade.x < 0.f
        && jogadorAnterior.position.x >= direita
        && jogador.position.x <= direita
        && sobrepoeVerticalmente;
    const bool contatoTopo =
        velocidade.y >= 0.f
        && peAnterior <= topo + 1.f
        && peAtual >= topo - 1.f
        && sobrepoeHorizontalmente;

    sf::Vector2f posicao = p->getPosicao();
    if (cruzouTopo) {
        posicao.y = topo - limitesColisao.size.y;
        p->setPosicao(posicao);
        p->getFigura()->setPosition(posicao);
        p->setNoChao(true);
    } else if (cruzouBase) {
        posicao.y += base - jogador.position.y;
        p->setPosicao(posicao);
        p->getFigura()->setPosition(posicao);
        p->setNoChao(false);

        sf::Vector2f novaVelocidade = velocidade;
        novaVelocidade.y = 0.f;
        p->setVelocidade(novaVelocidade);
    } else if (cruzouLadoEsquerdo) {
        const float deslocamentoDireita =
            jogador.position.x + jogador.size.x - posicao.x;
        posicao.x = esquerda - deslocamentoDireita;
        p->setPosicao(posicao);
        p->getFigura()->setPosition(posicao);

        sf::Vector2f novaVelocidade = velocidade;
        novaVelocidade.x = 0.f;
        p->setVelocidade(novaVelocidade);
    } else if (cruzouLadoDireito) {
        const float deslocamentoEsquerda =
            jogador.position.x - posicao.x;
        posicao.x = direita - deslocamentoEsquerda;
        p->setPosicao(posicao);
        p->getFigura()->setPosition(posicao);

        sf::Vector2f novaVelocidade = velocidade;
        novaVelocidade.x = 0.f;
        p->setVelocidade(novaVelocidade);
    } else if (contatoTopo) {
        posicao.y = topo - limitesColisao.size.y;
        p->setPosicao(posicao);
        p->getFigura()->setPosition(posicao);
        p->setNoChao(true);
    }
}

void Rocha::salvar()
{
    salvarDataBuffer();
    if (buffer.is_open()) {
        buffer << " ROCHA " << altura << std::endl;
    }
}

}