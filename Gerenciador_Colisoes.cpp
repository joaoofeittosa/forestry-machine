#include "Gerenciador_Colisoes.hpp"

#include "Chao.hpp"
#include "Entidade.hpp"
#include "Inimigo.hpp"
#include "Jogador.hpp"
#include "Obstaculo.hpp"
#include "Projetil.hpp"

#include <algorithm>
#include <optional>

namespace forestry {

GerenciadorColisoes::GerenciadorColisoes()
    : pJog1(nullptr),
      pJog2(nullptr),
      pChao(nullptr)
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

void GerenciadorColisoes::setChao(Chao* chao)
{
    pChao = chao;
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
    pChao = nullptr;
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

        const bool cruzouObstaculo = cruzouTopo || cruzouBase
            || cruzouLadoEsquerdo || cruzouLadoDireito;
        if (obstaculo->getDano()) {
            return atual.findIntersection(limites2).has_value()
                || cruzouObstaculo;
        }

        return cruzouObstaculo;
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
        if (!pJ || !pJ->getFigura()) continue;

        for (Inimigo* pI : LIs) {
            if (!pI || !pI->isAtivo() || !pI->getFigura()
                || !verificarColisao(pJ, pI)) {
                continue;
            }

            const sf::FloatRect limitesJogador =
                pJ->getFigura()->getGlobalBounds();
            const sf::FloatRect limitesInimigo =
                pI->getFigura()->getGlobalBounds();
            const float topoInimigo = limitesInimigo.position.y;
            const float baseAnteriorJogador =
                pJ->getYAnterior() + limitesJogador.size.y;
            const float baseAtualJogador =
                limitesJogador.position.y + limitesJogador.size.y;
            const bool caiuSobreInimigo =
                pJ->getVelocidade().y > 0.f
                && baseAnteriorJogador <= topoInimigo + 1.f
                && baseAtualJogador >= topoInimigo;

            if (!caiuSobreInimigo) {
                pI->danificar(pJ);
                continue;
            }

            sf::Vector2f posicaoJogador = pJ->getPosicao();
            posicaoJogador.y = topoInimigo - limitesJogador.size.y;
            pJ->setPosicao(posicaoJogador);
            pJ->getFigura()->setPosition(posicaoJogador);
            pJ->setNoChao(false);

            sf::Vector2f velocidadeJogador = pJ->getVelocidade();
            velocidadeJogador.y = -400.f;
            pJ->setVelocidade(velocidadeJogador);

            pI->receberDano(pI->getDanoPisao());
            if (!pI->isAtivo()) {
                pJ->adicionarPontos(pI->getNivelMaldade() * 100);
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
            if (pP && pP->isAtivo() && verificarColisao(pJ, pP)) {
                pP->danificar(pJ);
            }
        }
    }
}

void GerenciadorColisoes::tratarColisoesProjeteisObstacs()
{
    for (Projetil* pP : LPs) {
        if (!pP || !pP->isAtivo() || pP->deveAtravessarObstaculos()) {
            continue;
        }

        for (Obstaculo* pO : LOs) {
            if (pO && verificarColisao(pP, pO)) {
                pP->colidirObstaculo();
            }
        }
    }
}

void GerenciadorColisoes::tratarColisoesJogsChao()
{
    if (!pChao) {
        return;
    }

    Jogador* jogadores[] = {pJog1, pJog2};
    for (Jogador* jogador : jogadores) {
        pChao->resolverColisao(jogador);
    }
}

void GerenciadorColisoes::tratarColisoesInimsObstacs()
{
    for (Inimigo* inimigo : LIs) {
        if (!inimigo || !inimigo->isAtivo() || !inimigo->getFigura()
            || inimigo->getVelocidade().y < 0.f) {
            continue;
        }

        const sf::FloatRect limitesInimigo =
            inimigo->getFigura()->getGlobalBounds();
        const float peAnterior =
            inimigo->getYAnterior() + limitesInimigo.size.y;
        const float peAtual =
            limitesInimigo.position.y + limitesInimigo.size.y;

        for (Obstaculo* obstaculo : LOs) {
            if (!obstaculo || obstaculo->getDano()
                || !obstaculo->getFigura()) {
                continue;
            }

            const sf::FloatRect limitesObstaculo =
                obstaculo->getFigura()->getGlobalBounds();
            const bool sobrepoeHorizontalmente =
                limitesInimigo.position.x
                    < limitesObstaculo.position.x + limitesObstaculo.size.x
                && limitesInimigo.position.x + limitesInimigo.size.x
                    > limitesObstaculo.position.x;
            const bool cruzouTopo =
                peAnterior <= limitesObstaculo.position.y + 1.f
                && peAtual >= limitesObstaculo.position.y
                && sobrepoeHorizontalmente;
            if (!cruzouTopo) {
                continue;
            }

            sf::Vector2f posicao = inimigo->getPosicao();
            posicao.y = limitesObstaculo.position.y - limitesInimigo.size.y;
            inimigo->setPosicao(posicao);
            inimigo->getFigura()->setPosition(posicao);
            inimigo->setNoChao(true);
            break;
        }
    }
}

void GerenciadorColisoes::tratarColisoesInimsChao()
{
    if (!pChao) {
        return;
    }
    for (Inimigo* inimigo : LIs) {
        pChao->resolverColisao(inimigo);
    }
}

void GerenciadorColisoes::executar()
{
    tratarColisoesInimsObstacs();
    tratarColisoesInimsChao();
    tratarColisoesJogsObstacs();
    tratarColisoesJogsInims();
    tratarColisoesJogsProjeteis();
    tratarColisoesProjeteisObstacs();
    tratarColisoesJogsChao();
}

bool GerenciadorColisoes::todosInimigosDerrotados() const
{
    return std::all_of(
        LIs.begin(),
        LIs.end(),
        [](const Inimigo* pI) {
            return !pI || !pI->isAtivo();
        });
}

}
