#include "Gerenciador_Colisoes.hpp"

#include "Entidade.hpp"
#include "Inimigo.hpp"
#include "Jogador.hpp"
#include "Obstaculo.hpp"
#include "Projetil.hpp"

#include <algorithm>

namespace forestry {

GerenciadorColisoes::GerenciadorColisoes()
    : pJog1(nullptr),
      pJog2(nullptr)
{
}

GerenciadorColisoes::~GerenciadorColisoes()
{
    limpar();
}

void GerenciadorColisoes::setJogador1(Jogador* pJ1)
{
    pJog1 = pJ1;
}

void GerenciadorColisoes::setJogador2(Jogador* pJ2)
{
    pJog2 = pJ2;
}

void GerenciadorColisoes::incluirInimigo(Inimigo* pI)
{
    if (pI && std::find(LIs.begin(), LIs.end(), pI) == LIs.end()) {
        LIs.push_back(pI);
    }
}

void GerenciadorColisoes::incluirObstaculo(Obstaculo* pO)
{
    if (pO && std::find(LOs.begin(), LOs.end(), pO) == LOs.end()) {
        LOs.push_back(pO);
    }
}

void GerenciadorColisoes::incluirProjetil(Projetil* pP)
{
    if (pP) {
        LPs.insert(pP);
    }
}

void GerenciadorColisoes::removerInimigo(Inimigo* pI)
{
    LIs.erase(std::remove(LIs.begin(), LIs.end(), pI), LIs.end());
}

void GerenciadorColisoes::removerObstaculo(Obstaculo* pO)
{
    LOs.remove(pO);
}

void GerenciadorColisoes::removerProjetil(Projetil* pP)
{
    LPs.erase(pP);
}

void GerenciadorColisoes::limpar()
{
    LIs.clear();
    LOs.clear();
    LPs.clear();
    pJog1 = nullptr;
    pJog2 = nullptr;
}

bool GerenciadorColisoes::verificarColisao(
    const Entidade* pe1,
    const Entidade* pe2) const
{
    if (!pe1 || !pe2 || !pe1->getFigura() || !pe2->getFigura()) {
        return false;
    }

    const sf::FloatRect limites1 = pe1->getFigura()->getGlobalBounds();
    const sf::FloatRect limites2 = pe2->getFigura()->getGlobalBounds();
    const Jogador* jogador = dynamic_cast<const Jogador*>(pe1);
    const Obstaculo* obstaculo = dynamic_cast<const Obstaculo*>(pe2);
    if (jogador && obstaculo) {
        const sf::FloatRect atual = jogador->getLimitesVisuais();
        const sf::FloatRect anterior = jogador->getLimitesVisuaisAnteriores();
        const float esquerda = limites2.position.x;
        const float direita = esquerda + limites2.size.x;
        const float topo = limites2.position.y;
        const float base = topo + limites2.size.y;
        const float peAnterior = anterior.position.y + anterior.size.y;
        const float peAtual = atual.position.y + atual.size.y;
        const float direitaAnterior = anterior.position.x + anterior.size.x;
        const float direitaAtual = atual.position.x + atual.size.x;
        const bool sobrepoeHorizontalmente =
            atual.position.x < direita && direitaAtual > esquerda;
        const bool sobrepoeVerticalmente =
            atual.position.y < base && peAtual >= topo - 1.f;
        const sf::Vector2f velocidade = jogador->getVelocidade();

        const bool cruzouTopo =
            velocidade.y >= 0.f
            && peAnterior <= topo + 1.f
            && peAtual >= topo - 1.f
            && sobrepoeHorizontalmente;
        const bool cruzouBase =
            velocidade.y < 0.f
            && anterior.position.y >= base
            && atual.position.y <= base
            && sobrepoeHorizontalmente;
        const bool cruzouLadoEsquerdo =
            velocidade.x > 0.f
            && direitaAnterior <= esquerda
            && direitaAtual >= esquerda
            && sobrepoeVerticalmente;
        const bool cruzouLadoDireito =
            velocidade.x < 0.f
            && anterior.position.x >= direita
            && atual.position.x <= direita
            && sobrepoeVerticalmente;

        return cruzouTopo || cruzouBase
            || cruzouLadoEsquerdo || cruzouLadoDireito;
    }

    return limites1.findIntersection(limites2).has_value();
}

void GerenciadorColisoes::tratarColisoesJogsObstacs()
{
    Jogador* jogadores[] = { pJog1, pJog2 };

    for (Jogador* pJ : jogadores) {
        if (!pJ) {
            continue;
        }

        for (Obstaculo* pO : LOs) {
            if (pO && verificarColisao(pJ, pO)) {
                pO->obstaculizar(pJ);
            }
        }
    }
}

void GerenciadorColisoes::tratarColisoesJogsInims()
{
    Jogador* jogadores[] = { pJog1, pJog2 };

    for (Jogador* pJ : jogadores) {
        if (!pJ) {
            continue;
        }

        for (Inimigo* pI : LIs) {
            if (pI && verificarColisao(pJ, pI)) {
                pI->danificar(pJ);
            }
        }
    }
}

void GerenciadorColisoes::tratarColisoesJogsProjeteis()
{
    Jogador* jogadores[] = { pJog1, pJog2 };

    for (Jogador* pJ : jogadores) {
        if (!pJ) {
            continue;
        }

        for (Projetil* pP : LPs) {
            if (pP && verificarColisao(pJ, pP)) {
                pP->danificar(pJ);
            }
        }
    }
}

void GerenciadorColisoes::tratarColisoesProjeteisObstacs()
{
    for (Projetil* pP : LPs) {
        if (!pP) {
            continue;
        }

        for (Obstaculo* pO : LOs) {
            if (pO && verificarColisao(pP, pO)) {
                pP->colidirObstaculo();
            }
        }
    }
}

void GerenciadorColisoes::executar()
{
    tratarColisoesJogsObstacs();
    tratarColisoesJogsInims();
    tratarColisoesJogsProjeteis();
    tratarColisoesProjeteisObstacs();
}

}
