#ifndef JOGO_HPP
#define JOGO_HPP

/*#include "Gerenciador_grafico.hpp"
#include "chao.hpp"
#include "Jogador.hpp"


namespace forestry {


class Jogo {
private:
    Gerenciador_Grafico GG;
    Chao* pChao;
    Jogador* pJog1;
    Jogador* pJog2;
    bool doisJogadores;


public:
    explicit Jogo(bool doisJogadores = true);
    ~Jogo();


    void executar();
};


}*/
#include "Gerenciador_grafico.hpp"
#include "Jogador.hpp"

namespace forestry {

class Menu;
class Chao;
class Fase;

class Jogo {
private:
    Gerenciador_Grafico GG;
    Menu* pMenu;
    Chao* pChao;
    Fase* pFase;
    Jogador* pJog1;
    Jogador* pJog2;
    bool jogando;
    bool pausado;
    bool antPausa;

    void limparPartida();

public:
    Jogo();
    explicit Jogo(bool doisJogadores);
    ~Jogo();

    void iniciarPartida(bool doisJogadores, bool faseCaverna = false);
    bool temPartidaSalva() const;
    bool carregarPartida();
    bool salvarPartida();
    void retomarPartida();
    void reiniciarPartida();
    void retornarMenu();
    void iniciarFaseCaverna();
    void sair();
    void executar();
};

}

#endif
