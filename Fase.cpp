#include "Fase.hpp"
#include "Chao.hpp"
#include "Inimigo.hpp"
#include "Obstaculo.hpp"
#include "Projetil.hpp"
#include "Espinhos.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>

namespace forestry {
Fase::Fase(const std::string& nome, Jogador* jogador1, Jogador* jogador2)
    : Ente(),
      listaEntidades(),
      nomeFase(nome),
      pJogador1(jogador1),
      pJogador2(jogador2)
{
    gerenciadorColisoes.setJogador1(pJogador1);
    gerenciadorColisoes.setJogador2(pJogador2);
}

Fase::~Fase()
{
    listaEntidades.limpar();
    delete pFig;
    pFig = nullptr;
}

int Fase::sortearQuantidadeEntidades()
{
    static std::mt19937 gerador(std::random_device{}());
    return std::uniform_int_distribution<int>(
        QUANTIDADE_MINIMA_ENTIDADES,
        QUANTIDADE_MAXIMA_ENTIDADES)(gerador);
}

void Fase::executar()
{
    Elemento<Entidade>* pEl = listaEntidades.getPrimeiro();
    while (pEl) {
        Elemento<Entidade>* pProx = pEl->getProx();
        Entidade* pE = pEl->getInfo();
        if (pE) {
            pE->executar();
        }
        pEl = pProx;
    }
    gerenciadorColisoes.executar();
}

void Fase::desenharFase()
{
    desenhar();
    listaEntidades.desenharTudo();
}

bool Fase::foiConcluida() const
{
    return gerenciadorColisoes.todosInimigosDerrotados();
}

void Fase::setChao(Chao* chao)
{
    gerenciadorColisoes.setChao(chao);
}

void Fase::salvar()
{
    std::error_code ec;
    std::filesystem::create_directories("jogo.salvo", ec);
    if (ec) {
        std::cerr << "[Fase] Falha ao criar diretorio de save: "
                   << ec.message() << '\n';
         return;
    }
    const std::string percurso = "jogo.salvo/" + nomeFase + ".txt";
    std::ofstream saida(percurso);
    if (!saida.is_open()) {
         std::cerr << "[Fase] Falha ao abrir " << percurso << " para escrita.\n";
         return;
    }
    if (!serializar(saida)) {
         std::cerr << "[Fase] Falha ao serializar " << nomeFase << ".\n";
    }
}

bool Fase::serializar(std::ostream& saida)
{
    std::size_t quantidade = 0;
    for (Elemento<Entidade>* elemento = listaEntidades.getPrimeiro();
         elemento;
         elemento = elemento->getProx()) {
         if (elemento->getInfo()) {
             ++quantidade;
         }
    }
    saida << "FASE " << nomeFase << '\n';
    saida << "ENTIDADES " << quantidade << '\n';
    for (Elemento<Entidade>* elemento = listaEntidades.getPrimeiro();
         elemento;
         elemento = elemento->getProx()) {
        Entidade* entidade = elemento->getInfo();
        if (!entidade) {
            continue;
        }
        entidade->setBuffer(&saida);
        entidade->salvar();
        entidade->setBuffer(nullptr);
        if (!saida) {
            return false;
        }
        saida << '\n';
    }
    return static_cast<bool>(saida);
}

bool Fase::restaurar(std::istream& entrada)
{
    std::string rotulo;
    std::string faseSalva;
    std::size_t quantidade = 0;
    if (!(entrada >> rotulo >> faseSalva) || rotulo != "FASE"
        || faseSalva != nomeFase
        || !(entrada >> rotulo >> quantidade)
        || rotulo != "ENTIDADES"
        || quantidade > 512) {
        std::cerr << "[Fase] Cabecalho de save invalido.\n";
        return false;
    }
    for (std::size_t i = 0; i < quantidade; ++i) {
        std::string tipo;
        if (!(entrada >> tipo) || !restaurarEntidade(tipo, entrada))
{
            std::cerr << "[Fase] Nao foi possivel restaurar entidade "
                       << i + 1 << ".\n";
            return false;
        }
    }
    return true;
}

bool Fase::restaurarEntidade(
    const std::string& tipo, std::istream& entrada)
{
    sf::Vector2f posicao;
    if (tipo == "ESPINHOS") {
        int dano = 0;
        if (!(entrada >> posicao.x >> posicao.y >> dano)) return false;
        incluirEntidade(new Espinhos(posicao, dano));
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

std::string Fase::getNome() const
{
    return nomeFase;
}

void Fase::incluirEntidade(Entidade* pE)
{
    if (!pE) return;
    listaEntidades.incluir(pE);
    if (Inimigo* pInimigo = dynamic_cast<Inimigo*>(pE)) {
        gerenciadorColisoes.incluirInimigo(pInimigo);
    }
    if (Obstaculo* pObstaculo = dynamic_cast<Obstaculo*>(pE)) {
        gerenciadorColisoes.incluirObstaculo(pObstaculo);
    }
    if (Projetil* pProjetil = dynamic_cast<Projetil*>(pE)) {
        gerenciadorColisoes.incluirProjetil(pProjetil);
    }
}

void Fase::removerEntidade(Entidade* pE)
{
    if (!pE) return;
    if (Inimigo* pInimigo = dynamic_cast<Inimigo*>(pE)) {
           gerenciadorColisoes.removerInimigo(pInimigo);
      }
      if (Obstaculo* pObstaculo = dynamic_cast<Obstaculo*>(pE)) {
           gerenciadorColisoes.removerObstaculo(pObstaculo);
      }
      if (Projetil* pProjetil = dynamic_cast<Projetil*>(pE)) {
           gerenciadorColisoes.removerProjetil(pProjetil);
      }
      listaEntidades.remover(pE);
}
}
