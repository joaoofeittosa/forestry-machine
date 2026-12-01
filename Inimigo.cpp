#include "Inimigo.hpp"
#include "Jogador.hpp"
#include "Gerenciador_grafico.hpp"
#include "Fase.hpp"
#include "Projetil.hpp"
#include <algorithm>
#include <cmath>

namespace forestry {
Inimigo::Inimigo(sf::Vector2f pos, int maldade, Fase* fase)
    : Personagem(pos),
      nivelMaldade(maldade),
      ativo(true),
      pJogador1(nullptr),
      pJogador2(nullptr),
      pFase(fase)
{
    corpo.setSize(sf::Vector2f(48.f, 64.f));
    corpo.setPosition(pos);
    pFig = &corpo;
}

Inimigo::~Inimigo()
{
    pJogador1 = nullptr;
    pJogador2 = nullptr;
    pFase = nullptr;
}

void Inimigo::setFase(Fase* fase)
{
    pFase = fase;
}

void Inimigo::setJogadores(Jogador* pJ1, Jogador* pJ2)
{
    pJogador1 = pJ1;
    pJogador2 = pJ2;
}

int Inimigo::getNivelMaldade() const
{
    return nivelMaldade;
}

Jogador* Inimigo::getJogadorMaisProximo() const
{
    sf::Shape* figura1 = pJogador1 ? pJogador1->getFigura() :
nullptr;
    sf::Shape* figura2 = pJogador2 ? pJogador2->getFigura() :
nullptr;
    if (!figura1 && !figura2) return nullptr;
    if (figura1 && !figura2) return pJogador1;
    if (!figura1 && figura2) return pJogador2;
    sf::Vector2f posAtual = corpo.getPosition();
    sf::Vector2f d1 = figura1->getPosition() - posAtual;
    sf::Vector2f d2 = figura2->getPosition() - posAtual;
    float dist1 = std::hypot(d1.x, d1.y);
    float dist2 = std::hypot(d2.x, d2.y);
    return (dist1 <= dist2) ? pJogador1 : pJogador2;
}

void Inimigo::moverHorizontal(float deslocamento)
{
    sf::Vector2f posicao = getPosicao();
    posicao.x += deslocamento;
    if (pGG) {
          const sf::Vector2u tamanhoJanela = pGG->getTamanhoJanela();
          const float maxX = std::max(
             0.f, static_cast<float>(tamanhoJanela.x) - corpo.getSize().x);
          posicao.x = std::clamp(posicao.x, 0.f, maxX);
    }
    setPosicao(posicao);
    posicao.x = std::round(posicao.x);
    corpo.setPosition(posicao);
}

void Inimigo::arremessar(Jogador* alvo, float velocidadeProjetil,
                         int danoProjetil, float alturaProjetil, bool usarPedra)
{
    if (!pFase) return;
    const sf::FloatRect limites = corpo.getGlobalBounds();
    float direcaoX = 1.f;
    constexpr float larguraProjetil = 48.f;
    constexpr float margemLancamento = 8.f;
    if (alvo && alvo->getFigura()) {
        const sf::FloatRect limitesAlvo = alvo->getFigura()->getGlobalBounds();
        direcaoX = limitesAlvo.getCenter().x >= limites.getCenter().x
            ? 1.f
            : -1.f;
    }
    const float saidaX = (direcaoX > 0.f)
        ? limites.position.x + limites.size.x + margemLancamento
        : limites.position.x - larguraProjetil - margemLancamento;
    const float saidaY = limites.getCenter().y - alturaProjetil / 2.f;
    pFase->incluirEntidade(new Projetil(
        sf::Vector2f(saidaX, saidaY),
        sf::Vector2f(direcaoX * velocidadeProjetil, 0.f),
        danoProjetil,
        true,
        usarPedra));
}

void Inimigo::atualizarGravidade()
{
    const float dt = std::min(pGG ? pGG->getDeltaTime() : 0.f, 0.05f);
    yAnterior = y;
    if (noChao) {
          velocidade.y = 0.f;
    } else {
          velocidade.y = std::min(velocidade.y + 1200.f * dt, 900.f);
    }
    noChao = false;
    y += velocidade.y * dt;
    corpo.setPosition(sf::Vector2f(x, y));
}

bool Inimigo::isAtivo() const
{
    return ativo;
}

void Inimigo::restaurarEstadoBase(
    int vidas, bool ativoRestaurado, sf::Vector2f velocidadeRestaurada,
    float yAnteriorRestaurado, bool estavaNoChao)
{
    num_vidas = std::max(0, vidas);
    ativo = ativoRestaurado;
    velocidade = velocidadeRestaurada;
    yAnterior = yAnteriorRestaurado;
    noChao = estavaNoChao;
    corpo.setPosition(ativo ? getPosicao() : sf::Vector2f(-2000.f, -2000.f));
    if (!ativo) {
        corpo.setFillColor(sf::Color::Transparent);
    }
}

void Inimigo::salvarEstadoBase(const char* tipo)
{
    if (!buffer) {
        return;
    }
    *buffer << tipo << " ";
    salvarDataBuffer();
    *buffer << num_vidas << " " << ativo << " "
            << velocidade.x << " " << velocidade.y << " "
            << yAnterior << " " << noChao << " ";
}

void Inimigo::receberDano(int dano)
{
    if (!ativo || dano <= 0) return;
    if (dano >= num_vidas) {
        num_vidas = 0;
        ativo = false;
        corpo.setPosition(sf::Vector2f(-2000.f, -2000.f));
        corpo.setFillColor(sf::Color::Transparent);
    } else {
        num_vidas -= dano;
    }
}

int Inimigo::getDanoPisao() const
{
    return 3;
}

void Inimigo::executar()
{
    if (!ativo) return;
    atualizarGravidade();
      mover();
}

void Inimigo::salvar()
{
      // Serialização dos dados base do inimigo (posição, vida, nivelMaldade)
}
}