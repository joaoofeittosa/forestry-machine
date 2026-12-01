#include "Obstaculo.hpp"
#include "Jogador.hpp"

namespace forestry {
Obstaculo::Obstaculo(sf::Vector2f posicao, bool causaDano)
    : Entidade(posicao),
      dano(causaDano)
{
    corpo.setPosition(posicao);
    pFig = &corpo;
}

Obstaculo::~Obstaculo() = default;
bool Obstaculo::getDano() const
{
      return dano;
}

sf::FloatRect Obstaculo::getLimitesDano() const
{
    const sf::FloatRect limites = corpo.getGlobalBounds();
    const float margemHorizontal = limites.size.x * 0.10f;
    return sf::FloatRect(
        sf::Vector2f(limites.position.x + margemHorizontal,
                     limites.position.y),
        sf::Vector2f(limites.size.x - 2.f * margemHorizontal,
                     limites.size.y));
}

void Obstaculo::resolverColisaoPlataforma(Jogador* p)
{
      if (!p || !p->getFigura() || !pFig) {
            return;
    }
    const sf::FloatRect jogador = p->getLimitesVisuais();
    const sf::FloatRect jogadorAnterior = p->getLimitesVisuaisAnteriores();
    const sf::FloatRect limitesColisao = p->getFigura()->getGlobalBounds();
    const sf::FloatRect plataforma = pFig->getGlobalBounds();
    const sf::Vector2f velocidade = p->getVelocidade();
    const float esquerda = plataforma.position.x;
    const float direita = esquerda + plataforma.size.x;
    const float topo = plataforma.position.y;
    const float base = topo + plataforma.size.y;
    const bool sobrepoeHorizontalmente =
        jogador.position.x < direita
        && jogador.position.x + jogador.size.x > esquerda;
    const float peAnterior =
        jogadorAnterior.position.y + jogadorAnterior.size.y;
    const float peAtual = jogador.position.y + jogador.size.y;
    const bool sobrepoeVerticalmente =
        jogador.position.y < base
        && jogador.position.y + jogador.size.y >= topo - 1.f;
    const bool cruzouTopo =
        velocidade.y > 0.f
        && peAnterior <= topo + 1.f
        && peAtual >= topo - 1.f
        && sobrepoeHorizontalmente;
    const bool cruzouBase =
        velocidade.y < 0.f
        && jogadorAnterior.position.y >= base
        && jogador.position.y <= base
        && sobrepoeHorizontalmente;
    const bool cruzouLadoEsquerdo =
        velocidade.x > 0.f
           && jogadorAnterior.position.x + jogadorAnterior.size.x <= esquerda
           && jogador.position.x + jogador.size.x >= esquerda
           && sobrepoeVerticalmente;
    const bool cruzouLadoDireito =
           velocidade.x < 0.f
           && jogadorAnterior.position.x >= direita
           && jogador.position.x <= direita
           && sobrepoeVerticalmente;
    const bool contatoTopo =
           velocidade.y >= 0.f
           && peAnterior <= topo + 1.f
           && peAtual >= topo - 1.f
           && sobrepoeHorizontalmente;
    sf::Vector2f posicao = p->getPosicao();
    if (cruzouTopo) {
           posicao.y = topo - limitesColisao.size.y;
           p->setPosicao(posicao);
           p->getFigura()->setPosition(posicao);
           p->setNoChao(true);
    } else if (cruzouBase) {
           posicao.y += base - jogador.position.y;
           p->setPosicao(posicao);
           p->getFigura()->setPosition(posicao);
           p->setNoChao(false);
           sf::Vector2f novaVelocidade = velocidade;
           novaVelocidade.y = 0.f;
           p->setVelocidade(novaVelocidade);
    } else if (cruzouLadoEsquerdo) {
           const float deslocamentoDireita =
               jogador.position.x + jogador.size.x - posicao.x;
           posicao.x = esquerda - deslocamentoDireita;
           p->setPosicao(posicao);
          p->getFigura()->setPosition(posicao);
          sf::Vector2f novaVelocidade = velocidade;
          novaVelocidade.x = 0.f;
          p->setVelocidade(novaVelocidade);
      } else if (cruzouLadoDireito) {
          const float deslocamentoEsquerda =
                jogador.position.x - posicao.x;
          posicao.x = direita - deslocamentoEsquerda;
          p->setPosicao(posicao);
          p->getFigura()->setPosition(posicao);
          sf::Vector2f novaVelocidade = velocidade;
          novaVelocidade.x = 0.f;
          p->setVelocidade(novaVelocidade);
      } else if (contatoTopo) {
          posicao.y = topo - limitesColisao.size.y;
          p->setPosicao(posicao);
          p->getFigura()->setPosition(posicao);
          p->setNoChao(true);
      }
}
}