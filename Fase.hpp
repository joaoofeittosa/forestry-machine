#ifndef FASE_HPP
#define FASE_HPP

#include "Ente.hpp"
#include "ListaEntidades.hpp"
#include "Gerenciador_grafico.hpp"
#include "Gerenciador_Colisoes.hpp"
#include "Entidade.hpp"
#include <iosfwd>

namespace forestry {

    class Chao;

    class Fase : public Ente {
    protected:
        static constexpr int QUANTIDADE_MINIMA_ENTIDADES = 3;
        static constexpr int QUANTIDADE_MAXIMA_ENTIDADES = 5;
        ListaEntidades listaEntidades;
        std::string nomeFase;
        GerenciadorColisoes gerenciadorColisoes;
        virtual bool restaurarEntidade(
            const std::string& tipo, std::istream& entrada) = 0;
        int sortearQuantidadeEntidades();

    public:
        Fase(const std::string& nome);
        virtual ~Fase();

        virtual void executar() override;
        virtual void desenharFase();
        virtual void salvar();
        bool serializar(std::ostream& saida);
        bool restaurar(std::istream& entrada);
        std::string getNome() const;
        bool foiConcluida() const;
        void setChao(Chao* chao);

        virtual void criarInimigos() = 0;
        virtual void criarPlataformas() = 0;
        virtual void criarObstaculos() = 0;
        virtual void criarCenario() = 0;

        void incluirEntidade(Entidade* pE);
        void removerEntidade(Entidade* pE);
    };
}

#endif
