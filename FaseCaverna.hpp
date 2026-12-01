#ifndef FASE_CAVERNA_HPP
#define FASE_CAVERNA_HPP

#include "Fase.hpp"
#include <vector>

namespace forestry {

class Jogador;
class Mineiro;

class FaseCaverna : public Fase {
private:
    std::vector<Mineiro*> mineiros;

protected:
    bool restaurarEntidade(
        const std::string& tipo, std::istream& entrada) override;

public:
    FaseCaverna(
        Jogador* jogador1, Jogador* jogador2 = nullptr,
        bool criarConteudo = true);
    void criarInimigos() override;
    void criarPlataformas() override;
    void criarObstaculos() override;
    void criarCenario() override;
    void incluirMineiro(Mineiro* mineiro);
    bool todosMineirosDerrotados() const;
};

}
#endif