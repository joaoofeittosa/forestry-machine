#include "FaseFloresta.hpp"

#include "Gnomo.hpp"
#include "Mineiro.hpp"
#include "Rocha.hpp"
#include "Espinhos.hpp"
#include <algorithm>
#include <iostream>

namespace forestry {

FaseFloresta::FaseFloresta(Jogador* jogador1, Jogador* jogador2)
    : Fase("Floresta"),
      pJogador1(jogador1),
      pJogador2(jogador2)
{
    gerenciadorColisoes.setJogador1(pJogador1);
    gerenciadorColisoes.setJogador2(pJogador2);
    criarCenario();
    criarObstaculo();
    criarInimigos();
}

FaseFloresta::~FaseFloresta() {
    delete pFig;
    pFig = nullptr;
}

void FaseFloresta::executar() {
    desenhar();
    Fase::executar();
}

void FaseFloresta::criarCenario() {
    const sf::Vector2u janela = pGG->getTamanhoJanela();
    sf::RectangleShape* fundo = new sf::RectangleShape(
        sf::Vector2f(static_cast<float>(janela.x), static_cast<float>(janela.y)));

    if (texturaFundo.loadFromFile("Assets/Background_Floresta.png")) {
        fundo->setTexture(&texturaFundo, true);
        fundo->setFillColor(sf::Color::White);
    } else {
        std::cerr << "FaseFloresta: nao foi possivel carregar o fundo." << std::endl;
        fundo->setFillColor(sf::Color(25, 35, 25));
    }

    pFig = fundo;   
}

void FaseFloresta::criarObstaculo() {
    const sf::Vector2u tamanhoJanela = pGG->getTamanhoJanela();
    const float escalaX = static_cast<float>(tamanhoJanela.x) / 1250.f;
    const float escalaY = static_cast<float>(tamanhoJanela.y) / 700.f;
    const sf::Vector2f posicoesReferencia[] = {
        sf::Vector2f(50.f, 450.f),
        sf::Vector2f(450.f, 325.f),
        sf::Vector2f(750.f, 150.f),
        sf::Vector2f(1000.f, 200.f)
    };

    for (const sf::Vector2f& referencia : posicoesReferencia) {
        const sf::Vector2f posicao(
            referencia.x * escalaX,
            referencia.y * escalaY);
        incluirEntidade(new Rocha(
            posicao, 50, "Assets/Rocha_Floresta.PNG"));
    }

    const float linhaDoChao = static_cast<float>(tamanhoJanela.y) - 40.f;
    const float alturaEspinhos = 97.f;
    const float posicoesEspinhos[] = {400.f, 650.f, 1000.f};
    for (const float x : posicoesEspinhos) {
        incluirEntidade(new Espinhos(
            sf::Vector2f(x * escalaX, linhaDoChao - alturaEspinhos)));
    }
}

void FaseFloresta::criarInimigos() {
    const sf::Vector2u tamanhoJanela = pGG->getTamanhoJanela();
    const float escalaX = static_cast<float>(tamanhoJanela.x) / 1250.f;
    const float linhaDosPes = static_cast<float>(tamanhoJanela.y) - 40.f;
    const float larguraInimigo = 65.f;
    const float alturaInimigo = 106.f;

    Gnomo* gnomo = new Gnomo(sf::Vector2f(
        500.f * escalaX, std::max(0.f, linhaDosPes - alturaInimigo)));
    gnomo->setJogadores(pJogador1, pJogador2);
    incluirEntidade(gnomo);

    Gnomo* segundoGnomo = new Gnomo(sf::Vector2f(
        800.f * escalaX, std::max(0.f, linhaDosPes - alturaInimigo)));
    segundoGnomo->setJogadores(pJogador1, pJogador2);
    incluirEntidade(segundoGnomo);

    Mineiro* mineiro = new Mineiro(
        sf::Vector2f(
            1050.f * escalaX,
            std::max(0.f, linhaDosPes - alturaInimigo)),
        this);
    mineiro->setJogadores(pJogador1, pJogador2);
    incluirEntidade(mineiro);
}

}
