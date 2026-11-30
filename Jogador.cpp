#include "Jogador.hpp"
#include "Gerenciador_grafico.hpp"
#include <algorithm>
#include <iostream>

namespace forestry {

const int Jogador::VIDA_MAXIMA = 100;
const float Jogador::VELOCIDADE = 300.f;
const float Jogador::GRAVIDADE = 1200.f;
const float Jogador::IMPULSO_PULO = 680.f;
const float Jogador::VELOCIDADE_MAX_QUEDA = 900.f;
const float Jogador::DESLOCAMENTO_VISUAL_X = 12.5f;
const float Jogador::DESLOCAMENTO_VISUAL_Y = 66.f;
const float Jogador::DURACAO_INVULNERABILIDADE = 1.f;

Jogador::Jogador(sf::Vector2f posicao, bool segundo) :
    Personagem(posicao, VIDA_MAXIMA),
    pontos(0),
    segundo(segundo),
    noChao(false),
    cimaPressionada(false),
    yAnterior(posicao.y),
    xAnterior(posicao.x),
    tempoInvulnerabilidade(0.f),
    figuraVisual(sf::Vector2f(65.f, 106.f))
{
    sf::RectangleShape* pRet = new sf::RectangleShape(sf::Vector2f(40.f, 40.f));
    if (textura.loadFromFile(segundo
            ? "Assets/Personagem_2.png"
            : "Assets/Personagem_1.png")) {
        textura.setSmooth(false);
        figuraVisual.setTexture(&textura);
        figuraVisual.setTextureRect(
            sf::IntRect(sf::Vector2i(18, 17), sf::Vector2i(12, 26)));
    } else {
        figuraVisual.setFillColor(
            segundo ? sf::Color::Blue : sf::Color::Green);
    }
    if (!texturaBarraVida.loadFromFile("Assets/barra_vida.png")) {
        std::cerr << "Jogador: nao foi possivel carregar Assets/barra_vida.png."
                  << std::endl;
    } else {
        texturaBarraVida.setSmooth(false);
    }
    pRet->setPosition(sf::Vector2f(x, y));
    figuraVisual.setPosition(sf::Vector2f(x, y));
    pFig = pRet;
}

Jogador::~Jogador()
{
    delete pFig;
    pFig = nullptr;
}

void Jogador::executar()
{
    mover();
}

void Jogador::desenhar()
{
    if (pGG && pFig) {
        figuraVisual.setPosition(
            pFig->getPosition()
                + sf::Vector2f(-DESLOCAMENTO_VISUAL_X, -DESLOCAMENTO_VISUAL_Y));
        pGG->desenharObjeto(figuraVisual);

        const float larguraMoldura = 260.f;
        const float alturaMoldura = 54.f;
        const float alturaBarra = 18.f;
        const float margem = 20.f;
        const float larguraJanela =
            static_cast<float>(pGG->getTamanhoJanela().x);
        const float posX = segundo
            ? std::max(margem, larguraJanela - larguraMoldura - margem)
            : margem;
        const float proporcao =
            static_cast<float>(std::clamp(num_vidas, 0, VIDA_MAXIMA))
            / static_cast<float>(VIDA_MAXIMA);

        if (texturaBarraVida.getSize().x > 0
            && texturaBarraVida.getSize().y > 0) {
            sf::Sprite moldura(texturaBarraVida);
            moldura.setScale(sf::Vector2f(
                larguraMoldura / static_cast<float>(
                    texturaBarraVida.getSize().x),
                alturaMoldura / static_cast<float>(
                    texturaBarraVida.getSize().y)));
            moldura.setPosition(sf::Vector2f(posX, margem / 2.f));
            pGG->desenharObjeto(moldura);
        }

        const float larguraInterior = larguraMoldura * 0.85f;
        const float alturaInterior = alturaMoldura * 0.48f;
        const float posInteriorX = posX + larguraMoldura * 0.10f;
        const float posInteriorY =
            margem / 2.f + alturaMoldura * 0.24f;
        sf::RectangleShape fundoVida(
            sf::Vector2f(larguraInterior, alturaInterior));
        fundoVida.setPosition(sf::Vector2f(posInteriorX, posInteriorY));
        fundoVida.setFillColor(sf::Color(40, 20, 25));
        pGG->desenharObjeto(fundoVida);

        const float alturaPreenchimento = std::min(
            alturaBarra, alturaInterior);
        sf::RectangleShape vida(
            sf::Vector2f(larguraInterior * proporcao, alturaPreenchimento));
        vida.setPosition(sf::Vector2f(
            posInteriorX,
            posInteriorY + (alturaInterior - alturaPreenchimento) / 2.f));
        vida.setFillColor(proporcao > 0.5f
            ? sf::Color(40, 190, 70)
            : (proporcao > 0.25f
                ? sf::Color(230, 190, 40)
                : sf::Color(210, 45, 45)));
        pGG->desenharObjeto(vida);
    }
}

void Jogador::mover()
{
    const float dt = std::min(pGG ? pGG->getDeltaTime() : 0.f, 0.05f);
    const bool estavaNoChao = noChao;
    tempoInvulnerabilidade =
        std::max(0.f, tempoInvulnerabilidade - dt);
    yAnterior = y;
    xAnterior = x;

    sf::Keyboard::Key esq   = segundo ? sf::Keyboard::Key::A     : sf::Keyboard::Key::Left;
    sf::Keyboard::Key dir   = segundo ? sf::Keyboard::Key::D     : sf::Keyboard::Key::Right;
    sf::Keyboard::Key cima  = segundo ? sf::Keyboard::Key::W     : sf::Keyboard::Key::Up;
    sf::Keyboard::Key baixo = segundo ? sf::Keyboard::Key::S     : sf::Keyboard::Key::Down;

    const bool teclaPulo = sf::Keyboard::isKeyPressed(cima);
    const bool iniciouPulo = teclaPulo && !cimaPressionada && estavaNoChao;
    if (iniciouPulo) {
        velocidade.y = -IMPULSO_PULO;
    }
    cimaPressionada = teclaPulo;
    noChao = false;

    velocidade.x = 0.f;
    if (sf::Keyboard::isKeyPressed(esq)) {
        velocidade.x -= VELOCIDADE;
    }
    if (sf::Keyboard::isKeyPressed(dir)) {
        velocidade.x += VELOCIDADE;
    }

    if (!estavaNoChao || iniciouPulo) {
        velocidade.y += GRAVIDADE * dt;
    }
    if (sf::Keyboard::isKeyPressed(baixo) && velocidade.y > 0.f) {
        velocidade.y += GRAVIDADE * dt;
    }
    velocidade.y = std::min(velocidade.y, VELOCIDADE_MAX_QUEDA);

    x += velocidade.x * dt;
    y += velocidade.y * dt;

    pFig->setPosition(sf::Vector2f(x, y));
}

void Jogador::setNoChao(bool valor)
{
    noChao = valor;
    if (valor && velocidade.y > 0.f) {
        velocidade.y = 0.f;
    }
}

void Jogador::receberDano()
{
    receberDano(1);
}

void Jogador::receberDano(int dano)
{
    if (dano <= 0 || num_vidas <= 0 || tempoInvulnerabilidade > 0.f) {
        return;
    }

    num_vidas = dano >= num_vidas ? 0 : num_vidas - dano;
    tempoInvulnerabilidade = DURACAO_INVULNERABILIDADE;
}

void Jogador::recuperarVida(int vida)
{
    if (vida > 0 && num_vidas > 0) {
        num_vidas = std::min(VIDA_MAXIMA, num_vidas + vida);
    }
}

void Jogador::adicionarPontos(int pts)
{
    if (pts > 0) {
        pontos += pts;
    }
}

int Jogador::getPontos() const
{
    return pontos;
}

void Jogador::restaurarEstado(
    int vidas, int pontuacao, sf::Vector2f velocidadeRestaurada,
    bool estavaNoChao, bool cima,
    float yAnteriorRestaurado, float xAnteriorRestaurado,
    float invulnerabilidade)
{
    num_vidas = std::clamp(vidas, 0, VIDA_MAXIMA);
    pontos = std::max(0, pontuacao);
    velocidade = velocidadeRestaurada;
    noChao = estavaNoChao;
    cimaPressionada = cima;
    yAnterior = yAnteriorRestaurado;
    xAnterior = xAnteriorRestaurado;
    tempoInvulnerabilidade = std::max(0.f, invulnerabilidade);
    const sf::Vector2f posicao = getPosicao();
    pFig->setPosition(posicao);
    figuraVisual.setPosition(posicao);
}

float Jogador::getYAnterior() const
{
    return yAnterior;
}

sf::FloatRect Jogador::getLimitesVisuais() const
{
    return sf::FloatRect(
        sf::Vector2f(x - DESLOCAMENTO_VISUAL_X, y - DESLOCAMENTO_VISUAL_Y),
        figuraVisual.getSize());
}

sf::FloatRect Jogador::getLimitesVisuaisAnteriores() const
{
    return sf::FloatRect(
        sf::Vector2f(
            xAnterior - DESLOCAMENTO_VISUAL_X,
            yAnterior - DESLOCAMENTO_VISUAL_Y),
        figuraVisual.getSize());
}

void Jogador::salvar()
{
    if (buffer) {
        *buffer << "JOGADOR ";
        salvarDataBuffer();
        *buffer << num_vidas << " " << pontos << " "
                << velocidade.x << " " << velocidade.y << " "
                << noChao << " " << cimaPressionada << " "
                << yAnterior << " " << xAnterior << " "
                << tempoInvulnerabilidade;
    }
}

}

