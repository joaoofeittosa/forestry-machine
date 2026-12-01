#ifndef ESPINHOS_HPP
#define ESPINHOS_HPP

#include "Obstaculo.hpp"

namespace forestry {

class Espinhos : public Obstaculo {
private:
    int danoEspinhos;

public:
    Espinhos(sf::Vector2f pos = sf::Vector2f(0.f, 0.f), int danoEspinhos = 25);
    virtual ~Espinhos();
    void obstaculizar(Jogador* p) override;
    void executar() override;
    void salvar() override;
};

}
#endif
