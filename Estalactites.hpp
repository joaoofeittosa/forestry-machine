#ifndef ESTALACTITES_HPP
#define ESTALACTITES_HPP

#include "Obstaculo.hpp"

namespace forestry {

class Estalactites : public Obstaculo {
private:
    enum class Estado {
        Aguardando,
        Caindo,
        Inativa
    };

    sf::Texture textura;
    sf::RectangleShape corpo;
    int danoEstalactite;
    Estado estado;
    float velocidadeQueda;
    sf::Vector2f posicaoAnterior;
    Jogador* pJogador1;
    Jogador* pJogador2;

public:
    explicit Estalactites(
        sf::Vector2f posicao = sf::Vector2f(0.f, 0.f),
        int dano = 15);
    ~Estalactites() override;

    void setJogadores(Jogador* jogador1, Jogador* jogador2 = nullptr);
    sf::FloatRect getLimitesDano() const;
    void executar() override;
    void obstaculizar(Jogador* p) override;
    void salvar() override;
    bool restaurarEstado(
        int estado, float velocidade, sf::Vector2f posicaoAnterior);
};

}

#endif
