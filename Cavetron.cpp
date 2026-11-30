#include "Cavetron.hpp"

#include "FaseCaverna.hpp"
#include "Jogador.hpp"
#include "Projetil.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>

namespace forestry {

Cavetron::Cavetron(sf::Vector2f posicao, FaseCaverna* fase)
    : Inimigo(posicao, 5),
      pFaseCaverna(fase),
      tempoAtaque(0.f),
      ataqueIniciado(false)
{
    num_vidas = 200;
    corpo.setSize(sf::Vector2f(225.f, 210.f));
    corpo.setPosition(posicao);
    if (textura.loadFromFile("Assets/Cavetron.png")) {
        textura.setSmooth(false);
        corpo.setTexture(&textura, true);
        corpo.setFillColor(sf::Color::White);
    } else {
        std::cerr << "Cavetron: nao foi possivel carregar "
                     "Assets/Cavetron.png."
                  << std::endl;
        corpo.setFillColor(sf::Color(92, 63, 117));
        corpo.setOutlineColor(sf::Color(42, 30, 55));
        corpo.setOutlineThickness(4.f);
    }
}

Cavetron::~Cavetron()
{
    pFaseCaverna = nullptr;
}

bool Cavetron::ataqueDesbloqueado() const
{
    return pFaseCaverna && pFaseCaverna->todosMineirosDerrotados();
}

void Cavetron::arremessar(Jogador* alvo)
{
    if (!pFaseCaverna) return;

    const sf::FloatRect limites = corpo.getGlobalBounds();
    float direcaoX = 1.f;
    if (alvo && alvo->getFigura()) {
        const sf::FloatRect limitesJogador =
            alvo->getFigura()->getGlobalBounds();
        direcaoX = limitesJogador.getCenter().x >= limites.getCenter().x
            ? 1.f
            : -1.f;
    }

    constexpr float larguraProjetil = 48.f;
    constexpr float alturaProjetil = 48.f;
    constexpr float margemLancamento = 8.f;
    const float saidaX = direcaoX > 0.f
        ? limites.position.x + limites.size.x + margemLancamento
        : limites.position.x - larguraProjetil - margemLancamento;
    const float saidaY = limites.getCenter().y - alturaProjetil / 2.f;

    pFaseCaverna->incluirEntidade(new Projetil(
        sf::Vector2f(saidaX, saidaY),
        sf::Vector2f(direcaoX * 7.f, 0.f),
        50,
        true,
        true));
}

void Cavetron::danificar(Jogador* jogador)
{
    if (ataqueDesbloqueado() && jogador) {
        jogador->receberDano(25);
    }
}

void Cavetron::receberDano(int dano)
{
    if (ataqueDesbloqueado()) {
        Inimigo::receberDano(dano);
    }
}

int Cavetron::getDanoPisao() const
{
    return 25;
}

void Cavetron::mover()
{
    if (!isAtivo()) return;

    Jogador* alvo = getJogadorMaisProximo();
    if (!alvo || !alvo->getFigura()) {
        velocidade.x = 0.f;
        return;
    }

    const float centroAlvo =
        alvo->getFigura()->getGlobalBounds().getCenter().x;
    const float centroCavetron = corpo.getGlobalBounds().getCenter().x;
    const float dx = centroAlvo - centroCavetron;
    const float velocidadeBase = 1.8f + nivelMaldade * 0.25f;
    constexpr float distanciaParada = 45.f;

    if (std::abs(dx) > distanciaParada) {
        velocidade.x = dx > 0.f ? velocidadeBase : -velocidadeBase;
    } else {
        velocidade.x = 0.f;
    }

    moverHorizontal(velocidade.x);
}

void Cavetron::executar()
{
    if (!isAtivo()) return;

    atualizarGravidade();
    if (!ataqueDesbloqueado()) {
        velocidade.x = 0.f;
        ataqueIniciado = false;
        tempoAtaque = 0.f;
        return;
    }

    mover();

    if (!ataqueIniciado) {
        arremessar(getJogadorMaisProximo());
        ataqueIniciado = true;
        tempoAtaque = 0.f;
        return;
    }

    tempoAtaque += pGG ? pGG->getDeltaTime() : 0.f;
    if (tempoAtaque >= 2.f) {
        arremessar(getJogadorMaisProximo());
        tempoAtaque = 0.f;
    }
}

void Cavetron::salvar()
{
    salvarEstadoBase("CAVETRON");
    if (buffer) {
        *buffer << tempoAtaque << " " << ataqueIniciado;
    }
}

void Cavetron::restaurarEstado(float tempo, bool iniciado)
{
    tempoAtaque = std::max(0.f, tempo);
    ataqueIniciado = iniciado;
}

}
