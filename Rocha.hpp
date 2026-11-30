#ifndef ROCHA_HPP
#define ROCHA_HPP

#include "Obstaculo.hpp"
#include <string>

namespace forestry {

class Rocha : public Obstaculo {
private:
    sf::Texture textura;
    int altura;

public:
    explicit Rocha(
        sf::Vector2f posicao = sf::Vector2f(0.f, 0.f),
        int altura = 50,
        const std::string& caminhoTextura = "Assets/Rocha_Floresta.PNG");
    ~Rocha() override;

    void executar() override;
    void obstaculizar(Jogador* p) override;
    void salvar() override;
};

}

#endif