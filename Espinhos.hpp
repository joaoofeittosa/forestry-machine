#ifndef ESPINHOS_HPP
#define ESPINHOS_HPP

#include "Obstaculo.hpp"

namespace forestry {

class Espinhos : public Obstaculo {
private:
    sf::Texture textura;

public:
    explicit Espinhos(sf::Vector2f baseEsquerda = sf::Vector2f(0.f, 0.f));
    ~Espinhos() override;

    void executar() override;
    void obstaculizar(Jogador* p) override;
    void salvar() override;
};

}

#endif
