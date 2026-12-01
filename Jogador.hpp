#ifndef JOGADOR_HPP
#define JOGADOR_HPP

#include "Personagem.hpp"
#include <SFML/Graphics.hpp>

namespace forestry {

class Jogador : public Personagem {
private:
    int pontos;
    bool segundo;
    bool cimaPressionada;
    float xAnterior;
    float tempoInvulnerabilidade;
    static const int VIDA_MAXIMA;
    static const float DESLOCAMENTO_VISUAL_X;
    static const float DESLOCAMENTO_VISUAL_Y;
    static const float DURACAO_INVULNERABILIDADE;
    sf::Texture texturaBarraVida;
    static const float VELOCIDADE;
    static const float GRAVIDADE;
    static const float IMPULSO_PULO;
    static const float VELOCIDADE_MAX_QUEDA;

public:
    explicit Jogador(sf::Vector2f posicao = sf::Vector2f(0.f, 0.f),
                     bool segundo = false);
    ~Jogador();
    void executar();
    void desenhar() override;
    void salvar();
    void mover() override;
    void receberDano();
    void receberDano(int dano);
    void recuperarVida(int vida);
    void adicionarPontos(int pts);
    int getPontos() const;
    void restaurarEstado(
        int vidas, int pontuacao, sf::Vector2f velocidade,
        bool noChao, bool cimaPressionada,
        float yAnterior, float xAnterior,
        float tempoInvulnerabilidade);
    sf::FloatRect getLimitesVisuais() const;
    sf::FloatRect getLimitesVisuaisAnteriores() const;
};

}
#endif
