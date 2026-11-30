#include "Gnomo.hpp"
#include "Jogador.hpp"
#include "Gerenciador_grafico.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>

namespace forestry {

Gnomo::Gnomo(sf::Vector2f pos)
    : Inimigo(pos, 1), // nivelMaldade = 1
      alcancePerseguicao(350.f),
      alcanceAtaque(50.f),
      velocidadePatrulha(1.5f + nivelMaldade * 0.3f),
      tempoRecargaAtaque(60.f), // Começa pronto para atacar
      intervaloAtaque(60.f),    // 1 ataque por segundo (a 60 FPS)
      direcao(1)
{
    num_vidas = 3;
    corpo.setSize(sf::Vector2f(120.f, 120.f));
    corpo.setPosition(pos);

    if (textura.loadFromFile("Assets/Gnomo.png")) {
        textura.setSmooth(false);
        corpo.setTexture(&textura, true);
    } else {
        std::cerr << "Gnomo: nao foi possivel carregar Assets/Gnomo.png."
                  << std::endl;
        corpo.setFillColor(sf::Color(200, 60, 60));
    }
}

Gnomo::~Gnomo()
{
}

void Gnomo::danificar(Jogador* pJ)
{
    if (!pJ) return;

    if (tempoRecargaAtaque >= intervaloAtaque) {
        pJ->receberDano(5);
        tempoRecargaAtaque = 0.f;

        sf::Shape* figuraJogador = pJ->getFigura();
        if (figuraJogador) {
            const float empurrao =
                figuraJogador->getGlobalBounds().getCenter().x
                    >= corpo.getGlobalBounds().getCenter().x
                ? 25.f
                : -25.f;
            sf::Vector2f posicao = pJ->getPosicao();
            posicao.x += empurrao;
            pJ->setPosicao(posicao);
            figuraJogador->setPosition(posicao);
        }
    }
}

void Gnomo::mover()
{
    if (!isAtivo()) return;

    Jogador* alvo = getJogadorMaisProximo();
    if (alvo) {
        sf::Shape* figuraAlvo = alvo->getFigura();
        if (!figuraAlvo) return;
        float centroAlvo = figuraAlvo->getGlobalBounds().getCenter().x;
        float centroInimigo = corpo.getGlobalBounds().getCenter().x;
        float dx = centroAlvo - centroInimigo;

        if (std::abs(dx) < alcancePerseguicao) {
            if (std::abs(dx) > alcanceAtaque) {
                direcao = (dx > 0.f) ? 1 : -1;
                velocidade.x = direcao * velocidadePatrulha;
            } else {
                velocidade.x = 0.f;
            }
            moverHorizontal(velocidade.x);
            return;
        }
    }

    velocidade.x = direcao * velocidadePatrulha;
    moverHorizontal(velocidade.x);

    if (pGG) {
        const float maxX = std::max(
            0.f,
            static_cast<float>(pGG->getTamanhoJanela().x) - corpo.getSize().x);
        if (corpo.getPosition().x <= 0.f) {
            direcao = 1;
        } else if (corpo.getPosition().x >= maxX) {
            direcao = -1;
        }
    }
}

void Gnomo::executar()
{
    if (!isAtivo()) return;

    atualizarGravidade();
    if (tempoRecargaAtaque < intervaloAtaque) {
        tempoRecargaAtaque += 1.f;
    }
    mover();
}

void Gnomo::salvar()
{
    salvarEstadoBase("GNOMO");
    if (buffer) {
        *buffer << tempoRecargaAtaque << " " << direcao;
    }
}

void Gnomo::restaurarEstado(float tempoRecarga, int direcaoRestaurada)
{
    tempoRecargaAtaque = std::clamp(
        tempoRecarga, 0.f, intervaloAtaque);
    direcao = direcaoRestaurada < 0 ? -1 : 1;
}

}
