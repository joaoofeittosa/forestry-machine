#include "Jogo.hpp"
#include "Chao.hpp"
#include "Fase.hpp"
#include "FaseCaverna.hpp"
#include "FaseFloresta.hpp"
#include "menu.hpp"
#include <cmath>
#include <fstream>
#include <filesystem>
#include <iostream>

namespace forestry {

Jogo::Jogo() :
    GG(),
    pMenu(nullptr),
    pChao(nullptr),
    pFase(nullptr),
    pJog1(nullptr),
    pJog2(nullptr),
    jogando(false),
    pausado(false),
    antPausa(false)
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
    pausado = false;
}

void Jogo::iniciarPartida(bool doisJogadores, bool faseCaverna)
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
    pFase = faseCaverna
        ? static_cast<Fase*>(new FaseCaverna(pJog1, pJog2))
        : static_cast<Fase*>(new FaseFloresta(pJog1, pJog2));
    pFase->setChao(pChao);
    jogando = true;
    pausado = false;
    GG.solicitarFoco();
}

void Jogo::iniciarFaseCaverna()
{
    pFase = new FaseCaverna(pJog1, pJog2);
    pFase->setChao(pChao);
    jogando = true;
    pausado = false;
    GG.solicitarFoco();
}

void Jogo::sair()
{
    GG.fechar();
}

bool Jogo::temPartidaSalva() const
{
    std::error_code erro;
    const bool existe =
        std::filesystem::exists("jogo.salvo/partida.txt", erro);
    if (erro) {
        std::cerr << "Jogo: nao foi possivel verificar o arquivo de save: "
                  << erro.message() << std::endl;
        return false;
    }
    return existe;
}

bool Jogo::carregarPartida()
{
    struct EstadoJogador {
        sf::Vector2f posicao;
        int vidas;
        int pontos;
        sf::Vector2f velocidade;
        bool noChao;
        bool cimaPressionada;
        float yAnterior;
        float xAnterior;
        float invulnerabilidade;
    };

    std::ifstream entrada("jogo.salvo/partida.txt");
    if (!entrada.is_open()) {
        std::cerr << "Jogo: nao foi possivel abrir jogo.salvo/partida.txt."
                  << std::endl;
        return false;
    }

    std::string cabecalho;
    int versao = 0;
    std::string rotulo;
    int quantidadeJogadores = 0;
    if (!(entrada >> cabecalho >> versao)
        || cabecalho != "FORESTRY_SAVE" || versao != 1
        || !(entrada >> rotulo >> quantidadeJogadores)
        || rotulo != "JOGADORES"
        || quantidadeJogadores < 1 || quantidadeJogadores > 2) {
        std::cerr << "Jogo: cabecalho de save invalido." << std::endl;
        return false;
    }

    EstadoJogador estados[2] = {};
    for (int i = 0; i < quantidadeJogadores; ++i) {
        std::string tipo;
        EstadoJogador& estado = estados[i];
        if (!(entrada >> tipo
              >> estado.posicao.x >> estado.posicao.y
              >> estado.vidas >> estado.pontos
              >> estado.velocidade.x >> estado.velocidade.y
              >> estado.noChao >> estado.cimaPressionada
              >> estado.yAnterior >> estado.xAnterior
              >> estado.invulnerabilidade)
            || tipo != "JOGADOR"
            || !std::isfinite(estado.posicao.x)
            || !std::isfinite(estado.posicao.y)
            || !std::isfinite(estado.velocidade.x)
            || !std::isfinite(estado.velocidade.y)
            || !std::isfinite(estado.invulnerabilidade)) {
            std::cerr << "Jogo: estado de jogador invalido no save."
                      << std::endl;
            return false;
        }
    }

    const std::streampos inicioFase = entrada.tellg();
    std::string rotuloFase;
    std::string nomeFase;
    if (!(entrada >> rotuloFase >> nomeFase) || rotuloFase != "FASE") {
        std::cerr << "Jogo: fase ausente no arquivo de save." << std::endl;
        return false;
    }

    Jogador* jogador1 = new Jogador(estados[0].posicao, false);
    jogador1->restaurarEstado(
        estados[0].vidas, estados[0].pontos, estados[0].velocidade,
        estados[0].noChao, estados[0].cimaPressionada,
        estados[0].yAnterior, estados[0].xAnterior,
        estados[0].invulnerabilidade);
    Jogador* jogador2 = nullptr;
    if (quantidadeJogadores == 2) {
        jogador2 = new Jogador(estados[1].posicao, true);
        jogador2->restaurarEstado(
            estados[1].vidas, estados[1].pontos, estados[1].velocidade,
            estados[1].noChao, estados[1].cimaPressionada,
            estados[1].yAnterior, estados[1].xAnterior,
            estados[1].invulnerabilidade);
    }

    Fase* fase = nullptr;
    if (nomeFase == "Floresta") {
        fase = new FaseFloresta(jogador1, jogador2, false);
    } else if (nomeFase == "Caverna") {
        fase = new FaseCaverna(jogador1, jogador2, false);
    } else {
        std::cerr << "Jogo: fase desconhecida no arquivo de save: "
                  << nomeFase << std::endl;
        delete jogador1;
        delete jogador2;
        return false;
    }

    Chao* chao = new Chao(
        0.f, 0.f,
        static_cast<float>(GG.getTamanhoJanela().x),
        static_cast<float>(GG.getTamanhoJanela().y));
    fase->setChao(chao);
    entrada.clear();
    entrada.seekg(inicioFase);
    if (!entrada || !fase->restaurar(entrada)) {
        std::cerr << "Jogo: falha ao restaurar as entidades salvas."
                  << std::endl;
        delete fase;
        delete chao;
        delete jogador1;
        delete jogador2;
        return false;
    }

    limparPartida();
    pJog1 = jogador1;
    pJog2 = jogador2;
    pFase = fase;
    pChao = chao;
    jogando = true;
    pausado = false;
    antPausa = false;
    GG.solicitarFoco();
    return true;
}

bool Jogo::salvarPartida()
{
    if (!jogando || !pausado || !pFase || !pJog1) {
        std::cerr << "Jogo: so e possivel salvar uma partida pausada."
                  << std::endl;
        return false;
    }

    std::error_code erro;
    std::filesystem::create_directories("jogo.salvo", erro);
    if (erro) {
        std::cerr << "Jogo: nao foi possivel criar jogo.salvo: "
                  << erro.message() << std::endl;
        return false;
    }

    std::ofstream saida("jogo.salvo/partida.txt", std::ios::trunc);
    if (!saida.is_open()) {
        std::cerr << "Jogo: nao foi possivel abrir o arquivo de save."
                  << std::endl;
        return false;
    }

    saida << "FORESTRY_SAVE 1\n";
    saida << "JOGADORES " << (pJog2 ? 2 : 1) << '\n';
    pJog1->setBuffer(&saida);
    pJog1->salvar();
    pJog1->setBuffer(nullptr);
    saida << '\n';
    if (pJog2) {
        pJog2->setBuffer(&saida);
        pJog2->salvar();
        pJog2->setBuffer(nullptr);
        saida << '\n';
    }
    if (!pFase->serializar(saida)) {
        std::cerr << "Jogo: falha ao serializar a fase."
                  << std::endl;
        return false;
    }
    saida.flush();
    if (!saida) {
        std::cerr << "Jogo: erro ao gravar o arquivo de save."
                  << std::endl;
        return false;
    }
    return true;
}

void Jogo::retomarPartida()
{
    pausado = false;
}

void Jogo::reiniciarPartida()
{
    if (!jogando || !pFase || !pJog1) {
        std::cerr << "Jogo: nao ha uma partida para reiniciar."
                  << std::endl;
        return;
    }

    const bool doisJogadores = pJog2 != nullptr;
    const bool faseCaverna =
        dynamic_cast<FaseCaverna*>(pFase) != nullptr;
    iniciarPartida(doisJogadores, faseCaverna);
}

void Jogo::retornarMenu()
{
    limparPartida();
}

void Jogo::executar()
{
    while (GG.janelaAberta()) {
        GG.processarEventos();
        GG.limpar();

        if (!jogando) {
            pMenu->executar();
            antPausa =
                sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter);
        } else {
            const sf::Vector2u tamanhoJanela = GG.getTamanhoJanela();
            pChao->definirLimites(
                0.f,
                0.f,
                static_cast<float>(tamanhoJanela.x),
                static_cast<float>(tamanhoJanela.y));

            const bool teclaPausa =
                sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter);
            if (!pausado && teclaPausa && !antPausa) {
                pausado = true;
                pMenu->mostrarPausa();
            }
            antPausa = teclaPausa;

            if (!pausado) {
                pJog1->executar();
                if (pJog2) {
                    pJog2->executar();
                }
                pFase->executar();
            }

            if (!pausado && (pJog1->geVidas() <= 0
                || (pJog2 && pJog2->geVidas() <= 0))) {
                const bool perdeuNaCaverna =
                    dynamic_cast<FaseCaverna*>(pFase) != nullptr;
                const int pontuacaoEquipe = pJog1->getPontos()
                    + (pJog2 ? pJog2->getPontos() : 0);
                limparPartida();
                pMenu->iniciarRegistroPontuacao(
                    pontuacaoEquipe, perdeuNaCaverna, false);
                pMenu->executar();
            } else if (!pausado && pFase->foiConcluida()) {
                if (dynamic_cast<FaseFloresta*>(pFase)) {
                    delete pFase;
                    pFase = nullptr;
                    jogando = false;
                    pMenu->mostrarVitoriaFaseFloresta();
                    pMenu->executar();
                } else if (dynamic_cast<FaseCaverna*>(pFase)) {
                    const int pontuacaoEquipe = pJog1->getPontos()
                        + (pJog2 ? pJog2->getPontos() : 0);
                    limparPartida();
                    pMenu->iniciarRegistroPontuacao(
                        pontuacaoEquipe, true, true);
                    pMenu->executar();
                } else {
                    limparPartida();
                    pMenu->executar();
                }
            } else {
                pFase->desenharFase();
                pJog1->desenhar();
                if (pJog2) {
                    pJog2->desenhar();
                }
                pMenu->desenharPontuacao(
                    pJog1->getPontos()
                    + (pJog2 ? pJog2->getPontos() : 0));
                if (pausado) {
                    pMenu->executar();
                }
            }
        }

        GG.mostrar();
    }
}

}

