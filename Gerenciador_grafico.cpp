#include "Gerenciador_grafico.hpp"
#include "Ente.hpp"
#include <cmath>
#include <optional>


namespace forestry {


Gerenciador_Grafico::Gerenciador_Grafico(unsigned int largura,
                                         unsigned int altura,
                                         const std::string& titulo) :
    obj(sf::VideoMode(sf::Vector2u(largura, altura)), titulo),
    dt(0.f)
{
    obj.setFramerateLimit(60);
}


Gerenciador_Grafico::~Gerenciador_Grafico() = default;


void Gerenciador_Grafico::desenharEnte(Ente* pE)
{
    if (pE && pE->getFigura()) {
        obj.draw(*pE->getFigura());
    }
}


void Gerenciador_Grafico::limpar()
{
    dt = relogio.restart().asSeconds();
    if (dt > 0.05f) {
        dt = 0.05f;
    }
    obj.clear();
}


void Gerenciador_Grafico::mostrar()
{
    obj.display();
}


void Gerenciador_Grafico::processarEventos()
{
    textoDigitado.clear();
    while (const std::optional<sf::Event> evento = obj.pollEvent()) {
        if (evento->is<sf::Event::Closed>()) {
            obj.close();
        }
        if (const sf::Event::TextEntered* texto =
                evento->getIf<sf::Event::TextEntered>()) {
            textoDigitado.push_back(texto->unicode);
        }
    }
}

float Gerenciador_Grafico::getDeltaTime() const
{
    return dt;
}

sf::Vector2u Gerenciador_Grafico::getTamanhoJanela() const
{
    return obj.getSize();
}

sf::Vector2f Gerenciador_Grafico::getTamanhoVista() const
{
    return obj.getView().getSize();
}

bool Gerenciador_Grafico::janelaAberta() const
{
    return obj.isOpen();
}

void Gerenciador_Grafico::solicitarFoco()
{
    obj.requestFocus();
}

void Gerenciador_Grafico::fechar()
{
    obj.close();
}
void Gerenciador_Grafico::desenharObjeto(const sf::Drawable& d)
{
    obj.draw(d);
}

sf::Vector2i Gerenciador_Grafico::getPosicaoMouse() const
{
    const sf::Vector2i posicaoPixel = sf::Mouse::getPosition(obj);
    const sf::Vector2f posicaoVista = obj.mapPixelToCoords(posicaoPixel);
    return sf::Vector2i(
        static_cast<int>(std::lround(posicaoVista.x)),
        static_cast<int>(std::lround(posicaoVista.y)));
}

std::vector<char32_t> Gerenciador_Grafico::consumirTextoDigitado()
{
    std::vector<char32_t> resultado;
    resultado.swap(textoDigitado);
    return resultado;
}


}

