#include "Projetil.hpp"
#include "Jogador.hpp"
#include "Gerenciador_grafico.hpp"
#include <iostream>

namespace forestry {

Projetil::Projetil(
    sf::Vector2f pos,
    sf::Vector2f vel,
    int danoProjetil,
    bool atravessarObstaculos)
    : Entidade(pos),
      velocidade(vel),
      dano(danoProjetil),
      ativo(true),
      atravessarObstaculos(atravessarObstaculos),
      corpo(sf::Vector2f(48.f, 64.f))
{
    corpo.setPosition(pos);
    pFig = &corpo;

    if (textura.loadFromFile("Assets/Machado.png")) {
        textura.setSmooth(false);
        corpo.setTexture(&textura, true);
    } else {
        std::cerr << "Projetil: nao foi possivel carregar Assets/Machado.png."
                  << std::endl;
        corpo.setFillColor(sf::Color(240, 190, 40));
    }
}

Projetil::~Projetil()
{
}

bool Projetil::isAtivo() const
{
    return ativo;
}

bool Projetil::deveAtravessarObstaculos() const
{
    return atravessarObstaculos;
}

void Projetil::desativar()
{
    ativo = false;
    setPosicao(sf::Vector2f(-1000.f, -1000.f));
    corpo.setPosition(getPosicao());
    corpo.setFillColor(sf::Color::Transparent);
}

void Projetil::danificar(Jogador* pJ)
{
    if (!ativo || !pJ) return;

    pJ->receberDano(dano);
    desativar();
}

void Projetil::colidirObstaculo()
{
    if (!ativo) return;

    desativar();
}

void Projetil::executar()
{
    if (!ativo) return;

    corpo.move(velocidade);
    setPosicao(corpo.getPosition());

    if (pGG) {
        const sf::Vector2u tamanhoJanela = pGG->getTamanhoJanela();
        const sf::Vector2f posicao = corpo.getPosition();
        const sf::Vector2f tamanho = corpo.getSize();
        if (posicao.x + tamanho.x < 0.f
            || posicao.x > static_cast<float>(tamanhoJanela.x)
            || posicao.y + tamanho.y < 0.f
            || posicao.y > static_cast<float>(tamanhoJanela.y)) {
            desativar();
        }
    }
}

void Projetil::salvar()
{
    if (buffer) {
        *buffer << "PROJETIL ";
        salvarDataBuffer();
        *buffer << velocidade.x << " " << velocidade.y << " "
                << dano << " " << ativo << " "
                << atravessarObstaculos;
    }
}

}
