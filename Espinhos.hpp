/*#ifndef ESPINHOS_HPP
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

#endif*/
#ifndef ESPINHOS_HPP
#define ESPINHOS_HPP

#include "Obstaculo.hpp"

namespace forestry {

    class Espinhos : public Obstaculo {
    private:
        sf::Texture textura;
        sf::RectangleShape corpo;
        int danoEspinhos;

    public:
        Espinhos(sf::Vector2f pos = sf::Vector2f(0.f, 0.f), int danoEspinhos = 25);
        virtual ~Espinhos();

        sf::FloatRect getLimitesDano() const;
        void obstaculizar(Jogador* p) override;
        void executar() override;
        void salvar() override;
    };

}

#endif
