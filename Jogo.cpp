#include "Jogo.hpp"
#include "Chao.hpp"
#include "Fase.hpp"
#include "FaseCaverna.hpp"
#include "FaseFloresta.hpp"
#include "menu.hpp"

namespace forestry {

Jogo::Jogo() :
    GG(),
    pMenu(nullptr),
    pChao(nullptr),
    pFase(nullptr),
    pJog1(nullptr),
    pJog2(nullptr),
    jogando(false)
{
    Ente::setGG(&GG);
    pMenu = new Menu(this);
}

Jogo::Jogo(bool doisJogadores) :
    Jogo()
{
    iniciarPartida(doisJogadores);
}

Jogo::~Jogo()
{
    limparPartida();
    delete pMenu;
    pMenu = nullptr;
    Ente::setGG(nullptr);
}

void Jogo::limparPartida()
{
    delete pFase;
    pFase = nullptr;

    delete pChao;
    pChao = nullptr;

    delete pJog1;
    delete pJog2;
    pJog1 = nullptr;
    pJog2 = nullptr;
    jogando = false;
}

void Jogo::iniciarPartida(bool doisJogadores)
{
    limparPartida();

    const sf::Vector2u tamanhoJanela = GG.getTamanhoJanela();
    pChao = new Chao(0.f, 0.f,
                     static_cast<float>(tamanhoJanela.x),
                     static_cast<float>(tamanhoJanela.y));
    pJog1 = new Jogador(sf::Vector2f(100.f, 100.f), false);
    if (doisJogadores) {
        pJog2 = new Jogador(sf::Vector2f(200.f, 100.f), true);
    }
    pFase = new FaseFloresta(pJog1, pJog2);
    pFase->setChao(pChao);
    jogando = true;
    GG.solicitarFoco();
}

void Jogo::iniciarFaseCaverna()
{
    pFase = new FaseCaverna(pJog1, pJog2);
    pFase->setChao(pChao);
    jogando = true;
    GG.solicitarFoco();
}

void Jogo::sair()
{
    GG.fechar();
}

void Jogo::executar()
{
    while (GG.janelaAberta()) {
        GG.processarEventos();
        GG.limpar();

        if (!jogando) {
            pMenu->executar();
        } else {
            const sf::Vector2u tamanhoJanela = GG.getTamanhoJanela();
            pChao->definirLimites(
                0.f,
                0.f,
                static_cast<float>(tamanhoJanela.x),
                static_cast<float>(tamanhoJanela.y));

            pJog1->executar();
            if (pJog2) {
                pJog2->executar();
            }

            pFase->executar();

            if (pJog1->geVidas() <= 0
                || (pJog2 && pJog2->geVidas() <= 0)) {
                limparPartida();
                pMenu->executar();
            } else if (pFase->foiConcluida()) {
                if (dynamic_cast<FaseFloresta*>(pFase)) {
                    delete pFase;
                    pFase = nullptr;
                    jogando = false;
                    pMenu->mostrarVitoriaFaseFloresta();
                    pMenu->executar();
                } else if (dynamic_cast<FaseCaverna*>(pFase)) {
                    limparPartida();
                    pMenu->mostrarVitoriaFaseCaverna();
                    pMenu->executar();
                } else {
                    limparPartida();
                    pMenu->executar();
                }
            } else {
                pJog1->desenhar();
                if (pJog2) {
                    pJog2->desenhar();
                }
            }
        }

        GG.mostrar();
    }
}

}

