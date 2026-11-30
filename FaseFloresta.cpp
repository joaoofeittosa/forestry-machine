#include "FaseFloresta.hpp"

#include "Gnomo.hpp"
#include "Mineiro.hpp"
#include "Rocha.hpp"
#include "Espinhos.hpp"
#include "Projetil.hpp"
#include <algorithm>
#include <iostream>
#include <random>
#include <vector>

namespace forestry {

namespace {

std::mt19937& geradorAleatorio()
{
    static std::mt19937 gerador(std::random_device{}());
    return gerador;
}

int sortearQuantidade()
{
    return std::uniform_int_distribution<int>(3, 5)(geradorAleatorio());
}

}

FaseFloresta::FaseFloresta(
    Jogador* jogador1, Jogador* jogador2, bool criarConteudo)
    : Fase("Floresta"),
      pJogador1(jogador1),
      pJogador2(jogador2)
{
    gerenciadorColisoes.setJogador1(pJogador1);
    gerenciadorColisoes.setJogador2(pJogador2);
    criarCenario();
    if (criarConteudo) {
        criarObstaculo();
        criarInimigos();
    }
}

FaseFloresta::~FaseFloresta() {
    delete pFig;
    pFig = nullptr;
}

void FaseFloresta::executar() {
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
    const std::vector<sf::Vector2f> plataformasCentrais = {
        sf::Vector2f(430.f, 400.f),
        sf::Vector2f(620.f, 400.f)
    };
    std::vector<sf::Vector2f> plataformasLaterais = {
        sf::Vector2f(50.f, 500.f),
        sf::Vector2f(240.f, 500.f),
        sf::Vector2f(810.f, 500.f),
        sf::Vector2f(1000.f, 500.f),
        sf::Vector2f(1120.f, 500.f)
    };
    std::shuffle(plataformasLaterais.begin(), plataformasLaterais.end(),
                 geradorAleatorio());
    const int quantidadeRochas = sortearQuantidade();

    for (const sf::Vector2f& referencia : plataformasCentrais) {
        const sf::Vector2f posicao(
            referencia.x * escalaX,
            referencia.y * escalaY);
        incluirEntidade(new Rocha(
            posicao, 50, "Assets/Rocha_Floresta.PNG"));
    }
    for (int i = 0; i < quantidadeRochas - 2; ++i) {
        const sf::Vector2f& referencia = plataformasLaterais[i];
        incluirEntidade(new Rocha(
            sf::Vector2f(referencia.x * escalaX, referencia.y * escalaY),
            50, "Assets/Rocha_Floresta.PNG"));
    }

    const float linhaDoChao = static_cast<float>(tamanhoJanela.y) - 40.f;
    const float alturaEspinhos = 97.f;
    std::vector<float> posicoesEspinhos = {
        80.f, 230.f, 380.f, 530.f, 680.f, 830.f, 980.f, 1130.f
    };
    std::shuffle(posicoesEspinhos.begin(), posicoesEspinhos.end(),
                 geradorAleatorio());
    const int quantidadeEspinhos = sortearQuantidade();
    for (int i = 0; i < quantidadeEspinhos; ++i) {
        const float x = posicoesEspinhos[i];
        incluirEntidade(new Espinhos(
            sf::Vector2f(x * escalaX, linhaDoChao - alturaEspinhos)));
    }
}

void FaseFloresta::criarInimigos() {
    const sf::Vector2u tamanhoJanela = pGG->getTamanhoJanela();
    const float linhaDosPes = static_cast<float>(tamanhoJanela.y) - 40.f;
    const float alturaInimigo = 120.f;
    const int quantidadeGnomos = sortearQuantidade();
    const int quantidadeMineiros = sortearQuantidade();
    const int totalInimigos = quantidadeGnomos + quantidadeMineiros;
    const float margem = 16.f;
    const float larguraInimigo = 120.f;
    const float espaco = (static_cast<float>(tamanhoJanela.x)
        - 2.f * margem - larguraInimigo)
        / static_cast<float>(totalInimigos - 1);
    std::vector<float> posicoesX;
    for (int i = 0; i < totalInimigos; ++i) {
        posicoesX.push_back(margem + static_cast<float>(i) * espaco);
    }
    std::shuffle(posicoesX.begin(), posicoesX.end(), geradorAleatorio());

    for (int i = 0; i < quantidadeGnomos; ++i) {
        Gnomo* gnomo = new Gnomo(sf::Vector2f(
            posicoesX[i], std::max(0.f, linhaDosPes - alturaInimigo)));
        gnomo->setJogadores(pJogador1, pJogador2);
        incluirEntidade(gnomo);
    }

    for (int i = 0; i < quantidadeMineiros; ++i) {
        Mineiro* mineiro = new Mineiro(
            sf::Vector2f(
                posicoesX[quantidadeGnomos + i],
                std::max(0.f, linhaDosPes - alturaInimigo)),
            this);
        mineiro->setJogadores(pJogador1, pJogador2);
        incluirEntidade(mineiro);
    }
}

bool FaseFloresta::restaurarEntidade(
    const std::string& tipo, std::istream& entrada)
{
    sf::Vector2f posicao;
    if (tipo == "ROCHA") {
        int altura = 0;
        if (!(entrada >> posicao.x >> posicao.y >> altura)) return false;
        incluirEntidade(new Rocha(
            posicao, altura, "Assets/Rocha_Floresta.PNG"));
        return true;
    }

    if (tipo == "ESPINHOS") {
        int dano = 0;
        if (!(entrada >> posicao.x >> posicao.y >> dano)) return false;
        incluirEntidade(new Espinhos(posicao, dano));
        return true;
    }

    if (tipo == "GNOMO" || tipo == "MINEIRO") {
        int vidas = 0;
        bool ativo = false;
        sf::Vector2f velocidade;
        float yAnterior = 0.f;
        bool noChao = false;
        if (!(entrada >> posicao.x >> posicao.y >> vidas >> ativo
              >> velocidade.x >> velocidade.y >> yAnterior >> noChao)) {
            return false;
        }

        Inimigo* inimigo = nullptr;
        if (tipo == "GNOMO") {
            float recarga = 0.f;
            int direcao = 1;
            if (!(entrada >> recarga >> direcao)) return false;
            Gnomo* gnomo = new Gnomo(posicao);
            gnomo->setJogadores(pJogador1, pJogador2);
            gnomo->restaurarEstadoBase(
                vidas, ativo, velocidade, yAnterior, noChao);
            gnomo->restaurarEstado(recarga, direcao);
            inimigo = gnomo;
        } else {
            float tempoArremesso = 0.f;
            bool primeiroDisparo = false;
            if (!(entrada >> tempoArremesso >> primeiroDisparo)) return false;
            Mineiro* mineiro = new Mineiro(posicao, this);
            mineiro->setJogadores(pJogador1, pJogador2);
            mineiro->restaurarEstadoBase(
                vidas, ativo, velocidade, yAnterior, noChao);
            mineiro->restaurarEstado(tempoArremesso, primeiroDisparo);
            inimigo = mineiro;
        }
        incluirEntidade(inimigo);
        return true;
    }

    if (tipo == "PROJETIL") {
        sf::Vector2f velocidade;
        int dano = 0;
        bool ativo = false;
        bool atravessaObstaculos = false;
        if (!(entrada >> posicao.x >> posicao.y
              >> velocidade.x >> velocidade.y >> dano
              >> ativo >> atravessaObstaculos)) {
            return false;
        }
        Projetil* projetil = new Projetil(
            posicao, velocidade, dano, atravessaObstaculos);
        if (!ativo) {
            projetil->desativar();
        }
        incluirEntidade(projetil);
        return true;
    }

    return false;
}

}
