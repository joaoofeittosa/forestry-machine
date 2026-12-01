#include "Mineiro.hpp"
#include "Jogador.hpp"
#include "Fase.hpp"
#include "Projetil.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>

namespace forestry {
Mineiro::Mineiro(sf::Vector2f pos, Fase* fase)
    : Inimigo(pos, 2, fase), // nivelMaldade = 2
      velocidadeBase(1.8f + nivelMaldade * 0.25f),
      alcanceVisao(550.f),
      tempoArremesso(0.f),
      intervaloArremesso(5.f),
      primeiroDisparo(true)
{
    num_vidas = 5;
    corpo.setSize(sf::Vector2f(120.f, 120.f));
    corpo.setPosition(pos);
    if (textura.loadFromFile("Assets/Minerador.png")) {
          textura.setSmooth(false);
          corpo.setTexture(&textura, true);
    } else {
          std::cerr << "Mineiro: nao foi possivel carregar Assets/Minerador.png."
                    << std::endl;
          corpo.setFillColor(sf::Color(120, 120, 140));
    }
}

Mineiro::~Mineiro()
{
}

void Mineiro::danificar(Jogador* pJ)
{
    if (pJ) {
        pJ->receberDano(10);
    }
}

void Mineiro::mover()
{
    if (!isAtivo()) return;
    Jogador* alvo = getJogadorMaisProximo();
    if (!alvo || !alvo->getFigura()) {
        velocidade.x = 0.f;
        return;
    }
    float centroAlvo = alvo->getFigura()->getGlobalBounds().getCenter().x;
    float centroInimigo = corpo.getGlobalBounds().getCenter().x;
    float dx = centroAlvo - centroInimigo;
    if (std::abs(dx) < alcanceVisao && std::abs(dx) > 45.f) {
        velocidade.x = (dx > 0.f) ? velocidadeBase :
-velocidadeBase;
    } else {
        velocidade.x = 0.f;
    }
    moverHorizontal(velocidade.x);
}

void Mineiro::executar()
{
    if (!isAtivo()) return;
    atualizarGravidade();
    mover();
    Jogador* alvo = getJogadorMaisProximo();
    if (!pFase) {
        return;
    }
    if (!primeiroDisparo) {
        tempoArremesso += pGG ? pGG->getDeltaTime() : 0.f;
    }
    if (primeiroDisparo || tempoArremesso >= intervaloArremesso) {
        arremessar(alvo, 9.f, 15, 16.f, false);
        primeiroDisparo = false;
        tempoArremesso = 0.f;
    }
}

void Mineiro::salvar()
{
    salvarEstadoBase("MINEIRO");
    if (buffer) {
        *buffer << tempoArremesso << " " << primeiroDisparo;
    }
}

void Mineiro::restaurarEstado(float tempo, bool primeiro)
{
    tempoArremesso = std::max(0.f, tempo);
    primeiroDisparo = primeiro;
}
}
