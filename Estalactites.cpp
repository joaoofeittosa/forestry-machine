#include "Estalactites.hpp"

#include "Jogador.hpp"
#include "Gerenciador_grafico.hpp"

#include <algorithm>
#include <iostream>

namespace forestry {

Estalactites::Estalactites(sf::Vector2f posicao, int dano)
    : Obstaculo(posicao, true),
      corpo(sf::Vector2f(150.f, 130.f)),
      danoEstalactite(dano),
      estado(Estado::Aguardando),
      velocidadeQueda(0.f),
      posicaoAnterior(posicao),
      pJogador1(nullptr),
      pJogador2(nullptr)
{
    corpo.setPosition(posicao);
    pFig = &corpo;

    if (textura.loadFromFile("Assets/Estalactites.png")) {
        textura.setSmooth(false);
        corpo.setTexture(&textura, true);
    } else {
        std::cerr << "Estalactites: nao foi possivel carregar "
                     "Assets/Estalactites.png."
                  << std::endl;
        corpo.setFillColor(sf::Color(165, 175, 190));
    }
}

Estalactites::~Estalactites()
{
}

void Estalactites::setJogadores(Jogador* jogador1, Jogador* jogador2)
{
    pJogador1 = jogador1;
    pJogador2 = jogador2;
}

sf::FloatRect Estalactites::getLimitesDano() const
{
    const sf::FloatRect limites = corpo.getGlobalBounds();
    const float margemHorizontal = limites.size.x * 0.1f;
    return sf::FloatRect(
        sf::Vector2f(limites.position.x + margemHorizontal,
                     limites.position.y),
        sf::Vector2f(limites.size.x - 2.f * margemHorizontal,
                     limites.size.y));
}

void Estalactites::executar()
{
    if (estado == Estado::Inativa) return;

    const sf::FloatRect limites = corpo.getGlobalBounds();
    if (estado == Estado::Aguardando) {
        Jogador* jogadores[] = {pJogador1, pJogador2};
        for (Jogador* jogador : jogadores) {
            if (!jogador || !jogador->getFigura()) continue;

            const sf::FloatRect boundsJogador = jogador->getLimitesVisuais();
            const bool estaAbaixo =
                boundsJogador.position.y >= limites.position.y + limites.size.y;
            const bool alinhado =
                boundsJogador.position.x
                    < limites.position.x + limites.size.x
                && boundsJogador.position.x + boundsJogador.size.x
                    > limites.position.x;
            if (estaAbaixo && alinhado) {
                estado = Estado::Caindo;
                break;
            }
        }
    }

    if (estado != Estado::Caindo) return;

    posicaoAnterior = corpo.getPosition();
    const float deltaTime = pGG ? pGG->getDeltaTime() : 1.f / 60.f;
    velocidadeQueda = std::min(velocidadeQueda + 1100.f * deltaTime, 900.f);
    corpo.move(sf::Vector2f(0.f, velocidadeQueda * deltaTime));
    setPosicao(corpo.getPosition());

    if (pGG) {
        const sf::Vector2u tamanhoJanela = pGG->getTamanhoJanela();
        if (corpo.getPosition().y >= static_cast<float>(tamanhoJanela.y)) {
            estado = Estado::Inativa;
            corpo.setPosition(sf::Vector2f(-2000.f, -2000.f));
            corpo.setFillColor(sf::Color::Transparent);
        }
    }
}

void Estalactites::obstaculizar(Jogador* p)
{
    if (!p || estado != Estado::Caindo) return;

    const sf::FloatRect jogador = p->getLimitesVisuais();
    const sf::FloatRect limitesAtuais = corpo.getGlobalBounds();
    const sf::Vector2f tamanho = corpo.getSize();
    const float margemHorizontal =
        (tamanho.x - getLimitesDano().size.x) / 2.f;
    const float esquerda = std::min(
        posicaoAnterior.x, limitesAtuais.position.x) + margemHorizontal;
    const float topo = std::min(
        posicaoAnterior.y, limitesAtuais.position.y);
    const float direita = std::max(
        posicaoAnterior.x + tamanho.x,
        limitesAtuais.position.x + limitesAtuais.size.x) - margemHorizontal;
    const float base = std::max(
        posicaoAnterior.y + tamanho.y,
        limitesAtuais.position.y + limitesAtuais.size.y);
    const sf::FloatRect trajetoria(
        sf::Vector2f(esquerda, topo),
        sf::Vector2f(direita - esquerda, base - topo));
    if (trajetoria.findIntersection(jogador).has_value()) {
        p->receberDano(danoEstalactite);
    }
}

void Estalactites::salvar()
{
    if (buffer) {
        *buffer << "ESTALACTITE ";
        salvarDataBuffer();
        *buffer << danoEstalactite << " "
                << static_cast<int>(estado) << " "
                << velocidadeQueda << " "
                << posicaoAnterior.x << " " << posicaoAnterior.y;
    }
}

bool Estalactites::restaurarEstado(
    int estadoSalvo, float velocidade, sf::Vector2f anterior)
{
    if (estadoSalvo < static_cast<int>(Estado::Aguardando)
        || estadoSalvo > static_cast<int>(Estado::Inativa)) {
        return false;
    }

    estado = static_cast<Estado>(estadoSalvo);
    velocidadeQueda = std::max(0.f, velocidade);
    posicaoAnterior = anterior;
    if (estado == Estado::Inativa) {
        corpo.setPosition(sf::Vector2f(-2000.f, -2000.f));
        corpo.setFillColor(sf::Color::Transparent);
    } else {
        corpo.setPosition(getPosicao());
    }
    return true;
}

}
