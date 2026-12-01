#include "FaseCaverna.hpp"

#include "Cavetron.hpp"
#include "Estalactites.hpp"
#include "Espinhos.hpp"
#include "Jogador.hpp"
#include "Mineiro.hpp"
#include "Rocha.hpp"
#include "Projetil.hpp"

#include <algorithm>
#include <cmath>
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

FaseCaverna::FaseCaverna(
    Jogador* jogador1, Jogador* jogador2, bool criarConteudo)
    : Fase("Caverna"),
      pJogador1(jogador1),
      pJogador2(jogador2),
      mineiros()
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

FaseCaverna::~FaseCaverna()
{
    delete pFig;
    pFig = nullptr;
}

void FaseCaverna::executar()
{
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

void FaseCaverna::criarObstaculos()
{
    const sf::Vector2u janela = pGG->getTamanhoJanela();
    const float escalaX = static_cast<float>(janela.x) / 1250.f;
    const float escalaY = static_cast<float>(janela.y) / 700.f;
    const float linhaDoChao = static_cast<float>(janela.y) - 40.f;
    const float alturaEspinhos = 97.f * escalaY;
    struct PosicaoObstaculo {
        sf::Vector2f posicao;
        int tipo;
    };
    std::vector<PosicaoObstaculo> candidatos = {
        {{185.f * escalaX, linhaDoChao - alturaEspinhos}, 1},
        {{397.f * escalaX, linhaDoChao - alturaEspinhos}, 1},
        {{230.f * escalaX, 0.f}, 2},
        {{520.f * escalaX, 0.f}, 2},
        {{840.f * escalaX, 0.f}, 2}
    };
    std::shuffle(candidatos.begin(), candidatos.end(), geradorAleatorio());

    const int quantidade = sortearQuantidadeEntidades();
    for (int i = 0; i < quantidade; ++i) {
        const PosicaoObstaculo& candidato = candidatos[i];
        if (candidato.tipo == 0) {
            incluirEntidade(new Rocha(
                candidato.posicao, 50, "Assets/Rocha_Caverna.png"));
        } else if (candidato.tipo == 1) {
            incluirEntidade(new Espinhos(candidato.posicao));
        } else {
            Estalactites* estalactite = new Estalactites(
                candidato.posicao, 15);
            estalactite->setJogadores(pJogador1, pJogador2);
            incluirEntidade(estalactite);
        }
    }
}

void FaseCaverna::criarPlataformas()
{
    const sf::Vector2u janela = pGG->getTamanhoJanela();
    const float escalaX = static_cast<float>(janela.x) / 1250.f;
    const float escalaY = static_cast<float>(janela.y) / 700.f;
    const std::vector<sf::Vector2f> plataformas = {
        sf::Vector2f(550.f, 560.f),
        sf::Vector2f(710.f, 500.f),
        sf::Vector2f(840.f, 560.f)
    };

    for (const sf::Vector2f& referencia : plataformas) {
        incluirEntidade(new Rocha(
            sf::Vector2f(referencia.x * escalaX,
                         referencia.y * escalaY),
            50,
            "Assets/Rocha_Caverna.png"));
    }
}

void FaseCaverna::criarInimigos()
{
    const sf::Vector2u janela = pGG->getTamanhoJanela();
    const float linhaDosPes = static_cast<float>(janela.y) - 40.f;
    const float larguraInimigo = 120.f;
    const float larguraCavetron = 225.f;
    const float alturaCavetron = 210.f;
    const float margemCavetron = 40.f;
    const float margem = 16.f;
    const float centroCavetron = static_cast<float>(janela.x) / 2.f;
    const float posicaoCavetronX = std::max(
        0.f, static_cast<float>(janela.x)
            - larguraCavetron - margemCavetron);
    const int quantidadeMineiros = sortearQuantidadeEntidades();
    const float espaco = (static_cast<float>(janela.x)
        - 2.f * margem - larguraInimigo) / 9.f;
    std::vector<float> posicoesX;
    for (int i = 0; i < 10; ++i) {
        const float x = margem + static_cast<float>(i) * espaco;
        if (std::abs(x + larguraInimigo / 2.f - centroCavetron) > 140.f) {
            posicoesX.push_back(x);
        }
    }
    std::shuffle(posicoesX.begin(), posicoesX.end(), geradorAleatorio());

    for (int i = 0; i < quantidadeMineiros; ++i) {
        Mineiro* mineiro = new Mineiro(
            sf::Vector2f(
                posicoesX[i],
                std::max(0.f, linhaDosPes - larguraInimigo)),
            this);
        mineiro->setJogadores(pJogador1, pJogador2);
        incluirMineiro(mineiro);
    }

    Cavetron* cavetron = new Cavetron(
        sf::Vector2f(posicaoCavetronX,
                     std::max(0.f, linhaDosPes - alturaCavetron)),
        this);
    cavetron->setJogadores(pJogador1, pJogador2);
    incluirEntidade(cavetron);
}

void FaseCaverna::incluirMineiro(Mineiro* mineiro)
{
    if (!mineiro) {
        return;
    }
    mineiros.push_back(mineiro);
    incluirEntidade(mineiro);
}

bool FaseCaverna::todosMineirosDerrotados() const
{
    return !mineiros.empty()
        && std::all_of(
            mineiros.begin(),
            mineiros.end(),
            [](const Mineiro* mineiro) {
                return mineiro && !mineiro->isAtivo();
            });
}

bool FaseCaverna::restaurarEntidade(
    const std::string& tipo, std::istream& entrada)
{
    sf::Vector2f posicao;
    if (tipo == "ROCHA") {
        int altura = 0;
        if (!(entrada >> posicao.x >> posicao.y >> altura)) return false;
        incluirEntidade(new Rocha(
            posicao, altura, "Assets/Rocha_Caverna.png"));
        return true;
    }

    if (tipo == "ESTALACTITE") {
        int dano = 0;
        int estado = 0;
        float velocidadeQueda = 0.f;
        sf::Vector2f posicaoAnterior;
        if (!(entrada >> posicao.x >> posicao.y >> dano >> estado
              >> velocidadeQueda
              >> posicaoAnterior.x >> posicaoAnterior.y)) {
            return false;
        }
        Estalactites* estalactite = new Estalactites(posicao, dano);
        estalactite->setJogadores(pJogador1, pJogador2);
        if (!estalactite->restaurarEstado(
                estado, velocidadeQueda, posicaoAnterior)) {
            delete estalactite;
            return false;
        }
        incluirEntidade(estalactite);
        return true;
    }

    if (tipo == "ESPINHOS") {
        int dano = 0;
        if (!(entrada >> posicao.x >> posicao.y >> dano)) return false;
        incluirEntidade(new Espinhos(posicao, dano));
        return true;
    }

    if (tipo == "MINEIRO") {
        int vidas = 0;
        bool ativo = false;
        sf::Vector2f velocidade;
        float yAnterior = 0.f;
        bool noChao = false;
        float tempoArremesso = 0.f;
        bool primeiroDisparo = false;
        if (!(entrada >> posicao.x >> posicao.y >> vidas >> ativo
              >> velocidade.x >> velocidade.y >> yAnterior >> noChao
              >> tempoArremesso >> primeiroDisparo)) {
            return false;
        }
        Mineiro* mineiro = new Mineiro(posicao, this);
        mineiro->setJogadores(pJogador1, pJogador2);
        mineiro->restaurarEstadoBase(
            vidas, ativo, velocidade, yAnterior, noChao);
        mineiro->restaurarEstado(tempoArremesso, primeiroDisparo);
        incluirMineiro(mineiro);
        return true;
    }

    if (tipo == "CAVETRON") {
        int vidas = 0;
        bool ativo = false;
        sf::Vector2f velocidade;
        float yAnterior = 0.f;
        bool noChao = false;
        float tempoAtaque = 0.f;
        bool ataqueIniciado = false;
        if (!(entrada >> posicao.x >> posicao.y >> vidas >> ativo
              >> velocidade.x >> velocidade.y >> yAnterior >> noChao
              >> tempoAtaque >> ataqueIniciado)) {
            return false;
        }
        Cavetron* cavetron = new Cavetron(posicao, this);
        cavetron->setJogadores(pJogador1, pJogador2);
        cavetron->restaurarEstadoBase(
            vidas, ativo, velocidade, yAnterior, noChao);
        cavetron->restaurarEstado(tempoAtaque, ataqueIniciado);
        incluirEntidade(cavetron);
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