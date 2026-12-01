#include "FaseFloresta.hpp"

#include "Gnomo.hpp"
#include "Mineiro.hpp"
#include "Rocha.hpp"
#include "Espinhos.hpp"
#include "Projetil.hpp"
#include <algorithm>
#include <iostream>
#include <random>
#include <sstream>
#include <vector>

namespace forestry {

namespace {

std::mt19937& geradorAleatorio()
{
    static std::mt19937 gerador(std::random_device{}());
    return gerador;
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
        criarPlataformas();
        criarObstaculos();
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

void FaseFloresta::criarObstaculos() {
    const sf::Vector2u tamanhoJanela = pGG->getTamanhoJanela();
    const float escalaX = static_cast<float>(tamanhoJanela.x) / 1250.f;
    const float escalaY = static_cast<float>(tamanhoJanela.y) / 700.f;
    const float linhaDoChao = static_cast<float>(tamanhoJanela.y) - 40.f;
    const float alturaEspinhos = 97.f;
    struct PosicaoObstaculo {
        sf::Vector2f posicao;
        bool espinhos;
    };

    std::vector<PosicaoObstaculo> candidatos = {
        {{650.f * escalaX, linhaDoChao - alturaEspinhos}, true},
        {{850.f * escalaX, linhaDoChao - alturaEspinhos}, true},
        {{1010.f * escalaX, linhaDoChao - alturaEspinhos}, true},
        {{470.f * escalaX, linhaDoChao - alturaEspinhos}, true},
        {{960.f * escalaX, linhaDoChao - alturaEspinhos}, true}
    };
    std::shuffle(candidatos.begin(), candidatos.end(), geradorAleatorio());

    const int quantidade = sortearQuantidadeEntidades();
    for (int i = 0; i < quantidade; ++i) {
        const PosicaoObstaculo& candidato = candidatos[i];
        if (candidato.espinhos) {
            incluirEntidade(new Espinhos(candidato.posicao));
        } else {
            incluirEntidade(new Rocha(
                candidato.posicao, 50, "Assets/Rocha_Floresta.PNG"));
        }
    }
}

void FaseFloresta::criarPlataformas() {
    const sf::Vector2u tamanhoJanela = pGG->getTamanhoJanela();
    const float escalaX = static_cast<float>(tamanhoJanela.x) / 1250.f;
    const float escalaY = static_cast<float>(tamanhoJanela.y) / 700.f;
    const std::vector<sf::Vector2f> plataformas = {
        sf::Vector2f(40.f, 555.f),
        sf::Vector2f(180.f, 485.f),
        sf::Vector2f(345.f, 555.f),
        sf::Vector2f(1150.f, 555.f)
    };

    for (const sf::Vector2f& referencia : plataformas) {
        incluirEntidade(new Rocha(
            sf::Vector2f(referencia.x * escalaX, referencia.y * escalaY),
            50,
            "Assets/Rocha_Floresta.PNG"));
    }
}

void FaseFloresta::criarInimigos() {
    const sf::Vector2u tamanhoJanela = pGG->getTamanhoJanela();
    const float linhaDosPes = static_cast<float>(tamanhoJanela.y) - 40.f;
    const float alturaInimigo = 120.f;
    const int totalInimigos = sortearQuantidadeEntidades();
    std::uniform_int_distribution<int> distribuir(0, totalInimigos);
    const int quantidadeGnomos = distribuir(geradorAleatorio());
    const int quantidadeMineiros = totalInimigos - quantidadeGnomos;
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
        std::string dadosAdicionais;
        std::getline(entrada, dadosAdicionais);
        bool ehPedra = false;
        if (dadosAdicionais.find_first_not_of(" \t\r")
            != std::string::npos) {
            std::istringstream campos(dadosAdicionais);
            if (!(campos >> ehPedra)) return false;
            std::string campoExtra;
            if (campos >> campoExtra) return false;
        }
        Projetil* projetil = new Projetil(
            posicao, velocidade, dano, atravessaObstaculos, ehPedra);
        if (!ativo) {
            projetil->desativar();
        }
        incluirEntidade(projetil);
        return true;
    }

    return false;
}

}
