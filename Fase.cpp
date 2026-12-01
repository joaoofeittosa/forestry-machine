#include "Fase.hpp"

#include "Chao.hpp"
#include "Inimigo.hpp"
#include "Obstaculo.hpp"
#include "Projetil.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>

namespace forestry {

Fase::Fase(const std::string& nome)
    : Ente(),
      listaEntidades(),
      nomeFase(nome)
{
}

Fase::~Fase()
{
    listaEntidades.limpar();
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
        if (!(entrada >> tipo) || !restaurarEntidade(tipo, entrada)) {
            std::cerr << "[Fase] Nao foi possivel restaurar entidade "
                      << i + 1 << ".\n";
            return false;
        }
    }
    return true;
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
