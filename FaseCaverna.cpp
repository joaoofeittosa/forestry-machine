#include "FaseCaverna.hpp"

#include "Cavetron.hpp"
#include "Estalactites.hpp"
#include "Jogador.hpp"
#include "Mineiro.hpp"
#include "Rocha.hpp"

#include <algorithm>
#include <iostream>

namespace forestry {

FaseCaverna::FaseCaverna(Jogador* jogador1, Jogador* jogador2)
    : Fase("Caverna"),
      pJogador1(jogador1),
      pJogador2(jogador2),
      mineiro1(nullptr),
      mineiro2(nullptr)
{
    gerenciadorColisoes.setJogador1(pJogador1);
    gerenciadorColisoes.setJogador2(pJogador2);
    criarCenario();
    criarObstaculo();
    criarInimigos();
}

FaseCaverna::~FaseCaverna()
{
    delete pFig;
    pFig = nullptr;
}

void FaseCaverna::executar()
{
    desenhar();
    Fase::executar();
}

void FaseCaverna::criarCenario()
{
    const sf::Vector2u janela = pGG->getTamanhoJanela();
    sf::RectangleShape* fundo = new sf::RectangleShape(
        sf::Vector2f(static_cast<float>(janela.x),
                     static_cast<float>(janela.y)));
    if (texturaFundo.loadFromFile("Assets/Background_Caverna.png")) {
        texturaFundo.setSmooth(false);
        fundo->setTexture(&texturaFundo, true);
        fundo->setFillColor(sf::Color::White);
    } else {
        std::cerr << "FaseCaverna: nao foi possivel carregar "
                     "Assets/Background_Caverna.png."
                  << std::endl;
        fundo->setFillColor(sf::Color(28, 25, 34));
    }
    pFig = fundo;
}

void FaseCaverna::criarObstaculo()
{
    const sf::Vector2u janela = pGG->getTamanhoJanela();
    const float escalaX = static_cast<float>(janela.x) / 1250.f;
    const float escalaY = static_cast<float>(janela.y) / 700.f;
    const sf::Vector2f plataformas[] = {
        sf::Vector2f(250.f, 500.f),
        sf::Vector2f(520.f, 390.f),
        sf::Vector2f(850.f, 300.f),
        sf::Vector2f(1080.f, 460.f)
    };

    for (const sf::Vector2f& referencia : plataformas) {
        incluirEntidade(new Rocha(
            sf::Vector2f(referencia.x * escalaX,
                         referencia.y * escalaY),
            50,
            "Assets/Rocha_Caverna.png"));
    }

    const float posicoesEstalactites[] = {320.f, 700.f, 1050.f};
    for (const float x : posicoesEstalactites) {
        Estalactites* estalactite = new Estalactites(
            sf::Vector2f(x * escalaX, 0.f), 15);
        estalactite->setJogadores(pJogador1, pJogador2);
        incluirEntidade(estalactite);
    }
}

void FaseCaverna::criarInimigos()
{
    const sf::Vector2u janela = pGG->getTamanhoJanela();
    const float escalaX = static_cast<float>(janela.x) / 1250.f;
    const float linhaDosPes = static_cast<float>(janela.y) - 40.f;
    const float alturaMineiro = 120.f;

    mineiro1 = new Mineiro(
        sf::Vector2f(180.f * escalaX,
                     std::max(0.f, linhaDosPes - alturaMineiro)),
        this);
    mineiro1->setJogadores(pJogador1, pJogador2);
    incluirEntidade(mineiro1);

    mineiro2 = new Mineiro(
        sf::Vector2f(1050.f * escalaX,
                     std::max(0.f, linhaDosPes - alturaMineiro)),
        this);
    mineiro2->setJogadores(pJogador1, pJogador2);
    incluirEntidade(mineiro2);

    Cavetron* cavetron = new Cavetron(
        sf::Vector2f(600.f * escalaX,
                     std::max(0.f, linhaDosPes - 140.f)),
        this);
    cavetron->setJogadores(pJogador1, pJogador2);
    incluirEntidade(cavetron);
}

bool FaseCaverna::todosMineirosDerrotados() const
{
    return mineiro1 && mineiro2
        && !mineiro1->isAtivo()
        && !mineiro2->isAtivo();
}

}