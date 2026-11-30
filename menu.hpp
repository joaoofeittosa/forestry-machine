#ifndef MENU_HPP
#define MENU_HPP
#include "Ente.hpp"
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace forestry {

class Jogo;

class Menu : public Ente {
private:
    enum class Estado {
        Principal,
        SelecionarJogadores,
        SelecionarFase,
        Ranking,
        NomeEquipe,
        Resultado,
        Pausa
    };

    Jogo* pJogo;

    sf::Font fonte;
    bool temFonte;

    sf::Texture texFundo;
    bool temFundo;
    sf::Texture texFundoVitoria;
    bool temFundoVitoria;
    sf::Texture texPlaca;
    sf::Texture texPlay;
    sf::Texture texX;
    bool texturasOk;

    sf::RectangleShape fundo;
    sf::RectangleShape fundoVitoria;
    std::optional<sf::Sprite> placa;
    std::optional<sf::Sprite> botoes[4];
    std::optional<sf::Text> titulo;
    std::optional<sf::Text> rotulos[4];

    int selecionada;
    bool doisJogadoresSelecionado;
    bool antEsq, antDir, antEnter, antClique;
    sf::Vector2i antMouse;
    Estado estado;
    bool resultadoFaseCaverna;
    bool resultadoVitoria;
    int pontosPendentes;
    std::string nomeEquipe;
    std::string erroPersistencia;
    std::vector<std::pair<std::string, int> > pontuacoes;

    void posicionar(float largura, float altura);
    void ajustarTexto(sf::Text& t, float larguraMax);
    void estilizarTexto(sf::Text& t, sf::Color cor, float contorno);
    void centralizarTexto(sf::Text& t, float cx, float cy);
    void desenharPlaca(float largura, float altura);
    void desenharPainel(float largura, float altura, bool fundoCaverna);
    void desenharResultado(float largura, float altura);
    void desenharLista(
        float largura, float altura,
        const std::vector<std::string>& opcoes,
        bool sobreJogo = false);
    void confirmarPrincipal();
    void confirmarSelecao();
    void confirmarPausa();
    void carregarPontuacoes();
    bool salvarPontuacao();
    void confirmarNome();

public:
    explicit Menu(Jogo* pJ = nullptr);
    ~Menu();

    void mostrarVitoriaFaseFloresta();
    void mostrarVitoriaFaseCaverna();
    void mostrarDerrotaFaseFloresta();
    void mostrarDerrotaFaseCaverna();
    void iniciarRegistroPontuacao(
        int pontos, bool faseCaverna, bool venceu);
    void mostrarPausa();
    void desenharPontuacao(int pontos);
    void executar();
};

}

/*#include "Ente.hpp"
#include <vector>
#include <string>

class Jogo;

class Menu : public Ente {
private:
    Jogo* pJogo;
    sf::Font fonte;
    std::vector<sf::Text> opcoes;
    int selecionado;
    bool emRanking;
    std::vector<std::string> linhasRanking;

    void carregarRanking();

public:
    Menu(Jogo* pJ);
    ~Menu();

    void executar() override;
    void desenhar() override;
    void moverCima();
    void moverBaixo();
    void selecionarOpcao();
};*/
#endif