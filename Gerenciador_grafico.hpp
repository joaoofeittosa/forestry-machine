#ifndef GERENCIADOR_GRAFICO_HPP
#define GERENCIADOR_GRAFICO_HPP

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <string>
#include <vector>


namespace forestry {


class Ente;


class Gerenciador_Grafico {
private:
    sf::RenderWindow obj;
    sf::Clock relogio;
    float dt;


public:
    Gerenciador_Grafico(unsigned int largura = 1280,
                        unsigned int altura = 720,
                         const std::string& titulo = "Forestry-Machine");
    ~Gerenciador_Grafico();


    void desenharEnte(Ente* pE);


    float getDeltaTime() const;
    sf::Vector2u getTamanhoJanela() const;
    sf::Vector2f getTamanhoVista() const;
    void limpar();
    void mostrar();
    void processarEventos();
    bool janelaAberta() const;
    void solicitarFoco();
    void fechar();
    sf::Vector2i getPosicaoMouse() const;
    std::vector<char32_t> consumirTextoDigitado();
    void desenharObjeto(const sf::Drawable& d);

private:
    std::vector<char32_t> textoDigitado;
};


}

#endif
