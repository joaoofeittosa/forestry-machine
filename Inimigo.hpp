#ifndef INIMIGO_HPP
#define INIMIGO_HPP

#include "Personagem.hpp"
#include <iosfwd>

namespace forestry {

class Jogador;
class Fase;

class Inimigo : public Personagem {
protected:
    int nivelMaldade;
    bool ativo;
    Jogador* pJogador1;
    Jogador* pJogador2;
    Fase* pFase;                 // <- subiu de Mineiro (pFase) e Cavetron (pFaseCaverna)
    Jogador* getJogadorMaisProximo() const;
    void moverHorizontal(float deslocamento);
    void atualizarGravidade();
    void salvarEstadoBase(const char* tipo);
    // <- subiu de Mineiro::arremessar e Cavetron::arremessar
    void arremessar(Jogador* alvo, float velocidadeProjetil,
                    int danoProjetil, float alturaProjetil, bool usarPedra);

public:
    Inimigo(sf::Vector2f pos = sf::Vector2f(0.f, 0.f), int maldade = 1,
            Fase* fase = nullptr);
    virtual ~Inimigo();
    void setJogadores(Jogador* pJ1, Jogador* pJ2 = nullptr);
    void setFase(Fase* fase);
    int getNivelMaldade() const;
    virtual void danificar(Jogador* pJ) = 0;
    virtual void mover() = 0;
    virtual void executar() override;
    virtual void salvar() override;
    bool isAtivo() const;
    void restaurarEstadoBase(
        int vidas, bool ativo, sf::Vector2f velocidade,
        float yAnterior, bool noChao);
    virtual void receberDano(int dano);
    virtual int getDanoPisao() const;
};

}
#endif