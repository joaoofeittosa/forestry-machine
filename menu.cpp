/*#include "Menu.hpp"
#include "Jogo.hpp"
#include <fstream>
#include <iostream>

Menu::Menu(Jogo* pJ) : Ente(200), pJogo(pJ), selecionado(0), emRanking(false) {
    // Carregue uma fonte .ttf válida no seu diretório (ex: arial.ttf)
    if (!fonte.loadFromFile("arial.ttf")) {
        std::cerr << "Aviso: fonte arial.ttf nao encontrada. Coloque um arquivo .ttf na pasta do executavel.\n";
    }

    std::vector<std::string> textos = {
        "1 - Jogar Fase 1 (1 Jogador)",
        "2 - Jogar Fase 1 (2 Jogadores)",
        "3 - Jogar Fase 2 (1 Jogador)",
        "4 - Carregar Jogo Salvo",
        "5 - Ranking",
        "6 - Sair"
    };

    for (size_t i = 0; i < textos.size(); i++) {
        sf::Text t;
        t.setFont(fonte);
        t.setString(textos[i]);
        t.setCharacterSize(30);
        t.setPosition(420.f, 200.f + i * 55.f);
        t.setFillColor(i == 0 ? sf::Color::Yellow : sf::Color::White);
        opcoes.push_back(t);
    }
}

Menu::~Menu() {}

void Menu::moverCima() {
    if (selecionado > 0) {
        opcoes[selecionado].setFillColor(sf::Color::White);
        selecionado--;
        opcoes[selecionado].setFillColor(sf::Color::Yellow);
    }
}

void Menu::moverBaixo() {
    if (selecionado < static_cast<int>(opcoes.size()) - 1) {
        opcoes[selecionado].setFillColor(sf::Color::White);
        selecionado++;
        opcoes[selecionado].setFillColor(sf::Color::Yellow);
    }
}

void Menu::carregarRanking() {
    linhasRanking.clear();
    std::ifstream arq("ranking.txt");
    std::string linha;
    while (std::getline(arq, linha)) {
        linhasRanking.push_back(linha);
    }
    arq.close();
}

void Menu::selecionarOpcao() {
    if (emRanking) {
        emRanking = false;
        return;
    }

    switch (selecionado) {
        case 0: pJogo->iniciarFase(1, false); break;
        case 1: pJogo->iniciarFase(1, true); break;
        case 2: pJogo->iniciarFase(2, false); break;
        case 3: pJogo->carregarJogo(); break;
        case 4:
            carregarRanking();
            emRanking = true;
            break;
        case 5: pGG->fecharJanela(); break;
    }
}

void Menu::executar() {
    // Controle via eventos no Jogo::executar()
}

void Menu::desenhar() {
    sf::RenderWindow* win = pGG->getWindow();
    if (!win) return;

    if (emRanking) {
        sf::Text titulo("RANKING (Pressione Enter para voltar)", fonte, 32);
        titulo.setPosition(350.f, 100.f);
        titulo.setFillColor(sf::Color::Cyan);
        win->draw(titulo);

        for (size_t i = 0; i < linhasRanking.size() && i < 10; i++) {
            sf::Text item(linhasRanking[i], fonte, 26);
            item.setPosition(420.f, 180.f + i * 40.f);
            win->draw(item);
        }
    } else {
        for (auto& op : opcoes) {
            win->draw(op);
        }
    }
}*/
#include "menu.hpp"
#include "Jogo.hpp"
#include "Gerenciador_grafico.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

namespace forestry {

Menu::Menu(Jogo* pJ) :
    Ente(),
    pJogo(pJ),
    temFonte(false),
    temFundo(false),
    temFundoVitoria(false),
    texturasOk(false),
    selecionada(0),
    doisJogadoresSelecionado(false),
    antEsq(false),
    antDir(false),
    antEnter(true),
    antClique(true),
    antMouse(-1, -1),
    estado(Estado::Principal),
    resultadoFaseCaverna(false),
    resultadoVitoria(false),
    pontosPendentes(0),
    nomeEquipe(),
    erroPersistencia(),
    pontuacoes()
{
    const char* fontes[] = {
        "Assets/fonte.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    };
    for (const char* caminho : fontes) {
        if (fonte.openFromFile(caminho)) {
            temFonte = true;
            break;
        }
    }
    if (!temFonte) {
        std::cerr << "Menu: nao foi possivel carregar uma fonte." << std::endl;
    }

    temFundo = texFundo.loadFromFile("Assets/Background_Floresta.png");
    if (temFundo) {
        texFundo.setSmooth(false);
        fundo.setTexture(&texFundo, true);
        fundo.setFillColor(sf::Color::White);
    } else {
        std::cerr << "Menu: nao foi possivel carregar Assets/Background_Floresta.png."
                  << std::endl;
        fundo.setFillColor(sf::Color(25, 35, 25));
    }

    temFundoVitoria =
        texFundoVitoria.loadFromFile("Assets/Background_Caverna.png");
    if (temFundoVitoria) {
        texFundoVitoria.setSmooth(false);
        fundoVitoria.setTexture(&texFundoVitoria, true);
        fundoVitoria.setFillColor(sf::Color::White);
    } else {
        std::cerr << "Menu: nao foi possivel carregar Assets/Background_Caverna.png."
                  << std::endl;
        fundoVitoria.setFillColor(sf::Color(28, 25, 34));
    }

    texturasOk = texPlaca.loadFromFile("Assets/placa_pendurada.png") &&
                 texPlay.loadFromFile("Assets/botao_laranja_play_normal.png") &&
                 texX.loadFromFile("Assets/botao_laranja_x_normal.png");
    if (!texturasOk) {
        std::cerr << "Menu: nao foi possivel carregar as imagens de Assets/." << std::endl;
    } else {
        placa.emplace(texPlaca);
        botoes[0].emplace(texPlay);
        botoes[1].emplace(texPlay);
        botoes[2].emplace(texPlay);
        botoes[3].emplace(texX);
    }

    if (temFonte) {
        const sf::Color creme(255, 240, 200);
        const sf::Color contorno(60, 30, 10);

        titulo.emplace(fonte, "FORESTRY MACHINE", 40);
        titulo->setFillColor(creme);
        titulo->setOutlineColor(contorno);
        titulo->setOutlineThickness(3.f);

        const char* nomes[] = {"Jogar", "Ranking", "Carregar", "Sair"};
        for (int i = 0; i < 4; i++) {
            rotulos[i].emplace(fonte, nomes[i], 24);
            rotulos[i]->setOutlineColor(contorno);
            rotulos[i]->setOutlineThickness(2.f);
        }
    }
}

Menu::~Menu()
{
    pJogo = nullptr;
}

void Menu::ajustarTexto(sf::Text& t, float larguraMax)
{
    t.setScale(sf::Vector2f(1.f, 1.f));
    float w = t.getLocalBounds().size.x;
    if (w > larguraMax && w > 0.f) {
        float s = larguraMax / w;
        t.setScale(sf::Vector2f(s, s));
    }
}

void Menu::estilizarTexto(sf::Text& t, sf::Color cor, float contorno)
{
    t.setFillColor(cor);
    t.setOutlineColor(sf::Color(60, 30, 10));
    t.setOutlineThickness(contorno);
}

void Menu::centralizarTexto(sf::Text& t, float cx, float cy)
{
    sf::FloatRect b = t.getLocalBounds();
    t.setOrigin(sf::Vector2f(b.position.x + b.size.x / 2.f,
                             b.position.y + b.size.y / 2.f));
    t.setPosition(sf::Vector2f(cx, cy));
}

void Menu::posicionar(float largura, float altura)
{
    float cx = largura / 2.f;

    float pw = largura * 0.5f;
    float ph = altura * 0.92f;

    if (texturasOk) {
        sf::Vector2u tp = texPlaca.getSize();
        float esc = ph / static_cast<float>(tp.y);
        pw = tp.x * esc;
        placa->setScale(sf::Vector2f(esc, esc));
        placa->setOrigin(sf::Vector2f(tp.x / 2.f, tp.y / 2.f));
        placa->setPosition(sf::Vector2f(cx, altura / 2.f));
    }

    float topo = altura / 2.f - ph / 2.f;
    float tamBotao = std::min(pw * 0.22f, ph * 0.085f);
    float primeiroBotaoY = topo + ph * 0.44f;
    float espacamentoVertical = ph * 0.13f;

    if (temFonte) {
        ajustarTexto(*titulo, pw * 0.70f);
        centralizarTexto(*titulo, cx, topo + ph * 0.30f);
    }

    if (temFonte && pJogo && !pJogo->temPartidaSalva()) {
        rotulos[2]->setString("Carregar (indisponivel)");
    } else if (temFonte) {
        rotulos[2]->setString("Carregar");
    }

    for (int i = 0; i < 4; i++) {
        float yBotao = primeiroBotaoY + i * espacamentoVertical;

        if (texturasOk) {
            sf::Vector2u ts = botoes[i]->getTexture().getSize();
            float esc = tamBotao / static_cast<float>(ts.x);
            if (i == selecionada) {
                esc *= 1.12f;
                botoes[i]->setColor(sf::Color::White);
            } else {
                botoes[i]->setColor(sf::Color(190, 190, 190));
            }
            botoes[i]->setScale(sf::Vector2f(esc, esc));
            botoes[i]->setOrigin(sf::Vector2f(ts.x / 2.f, ts.y / 2.f));
            botoes[i]->setPosition(sf::Vector2f(cx, yBotao));
        }

        if (temFonte) {
            rotulos[i]->setFillColor(i == selecionada ? sf::Color(255, 220, 60)
                                                      : sf::Color(255, 240, 200));
            ajustarTexto(*rotulos[i], pw * 0.48f);
            centralizarTexto(*rotulos[i], cx,
                             yBotao + tamBotao * 0.56f + ph * 0.02f);
        }
    }
}

void Menu::confirmarPrincipal()
{
    if (!pJogo) {
        return;
    }
    switch (selecionada) {
        case 0:
            erroPersistencia.clear();
            estado = Estado::SelecionarJogadores;
            selecionada = 0;
            break;
        case 1:
            carregarPontuacoes();
            estado = Estado::Ranking;
            selecionada = 0;
            break;
        case 2:
            if (pJogo->temPartidaSalva()) {
                if (pJogo->carregarPartida()) {
                    erroPersistencia.clear();
                } else {
                    erroPersistencia = "Falha ao carregar o save.";
                }
            }
            break;
        case 3:
            pJogo->sair();
            break;
    }
}

void Menu::confirmarSelecao()
{
    if (!pJogo) {
        return;
    }

    if (estado == Estado::SelecionarJogadores) {
        if (selecionada == 2) {
            estado = Estado::Principal;
            selecionada = 0;
            return;
        }

        doisJogadoresSelecionado = selecionada == 1;
        estado = Estado::SelecionarFase;
        selecionada = 0;
        return;
    }

    if (selecionada == 2) {
        estado = Estado::SelecionarJogadores;
        selecionada = doisJogadoresSelecionado ? 1 : 0;
        return;
    }

    const bool faseCaverna = selecionada == 1;
    estado = Estado::Principal;
    pJogo->iniciarPartida(doisJogadoresSelecionado, faseCaverna);
}

void Menu::carregarPontuacoes()
{
    pontuacoes.clear();
    erroPersistencia.clear();

    std::error_code erro;
    const bool existe = std::filesystem::exists("ranking.txt", erro);
    if (erro) {
        erroPersistencia = "Nao foi possivel verificar ranking.txt.";
        std::cerr << "Menu: " << erroPersistencia << std::endl;
        return;
    }
    if (!existe) {
        return;
    }

    std::ifstream arquivo("ranking.txt");
    if (!arquivo.is_open()) {
        erroPersistencia = "Nao foi possivel abrir ranking.txt.";
        std::cerr << "Menu: " << erroPersistencia << std::endl;
        return;
    }

    std::string linha;
    while (std::getline(arquivo, linha)) {
        const std::size_t separador = linha.find('\t');
        if (separador == std::string::npos) {
            std::cerr << "Menu: linha invalida ignorada em ranking.txt."
                      << std::endl;
            continue;
        }

        const std::string nome = linha.substr(0, separador);
        std::istringstream dados(linha.substr(separador + 1));
        int pontos = 0;
        if (nome.empty() || !(dados >> pontos) || pontos < 0) {
            std::cerr << "Menu: pontuacao invalida ignorada em ranking.txt."
                      << std::endl;
            continue;
        }
        pontuacoes.push_back(std::make_pair(nome, pontos));
    }

    if (arquivo.bad()) {
        erroPersistencia = "Erro ao ler ranking.txt.";
        std::cerr << "Menu: " << erroPersistencia << std::endl;
        return;
    }

    std::sort(
        pontuacoes.begin(), pontuacoes.end(),
        [](const std::pair<std::string, int>& esquerda,
           const std::pair<std::string, int>& direita) {
            return esquerda.second > direita.second;
        });
    if (pontuacoes.size() > 10) {
        pontuacoes.resize(10);
    }
}

bool Menu::salvarPontuacao()
{
    carregarPontuacoes();
    if (!erroPersistencia.empty()) {
        return false;
    }

    const std::string nome = nomeEquipe.empty() ? "Equipe" : nomeEquipe;
    pontuacoes.push_back(std::make_pair(nome, pontosPendentes));
    std::sort(
        pontuacoes.begin(), pontuacoes.end(),
        [](const std::pair<std::string, int>& esquerda,
           const std::pair<std::string, int>& direita) {
            return esquerda.second > direita.second;
        });
    if (pontuacoes.size() > 10) {
        pontuacoes.resize(10);
    }

    std::ofstream arquivo("ranking.txt", std::ios::trunc);
    if (!arquivo.is_open()) {
        erroPersistencia = "Nao foi possivel salvar ranking.txt.";
        std::cerr << "Menu: " << erroPersistencia << std::endl;
        return false;
    }
    for (const std::pair<std::string, int>& pontuacao : pontuacoes) {
        arquivo << pontuacao.first << '\t' << pontuacao.second << '\n';
    }
    if (!arquivo) {
        erroPersistencia = "Erro ao escrever ranking.txt.";
        std::cerr << "Menu: " << erroPersistencia << std::endl;
        return false;
    }
    return true;
}

void Menu::confirmarNome()
{
    if (salvarPontuacao()) {
        estado = Estado::Resultado;
    }
}

void Menu::iniciarRegistroPontuacao(
    int pontos, bool faseCaverna, bool venceu)
{
    pontosPendentes = std::max(0, pontos);
    resultadoFaseCaverna = faseCaverna;
    resultadoVitoria = venceu;
    nomeEquipe.clear();
    erroPersistencia.clear();
    estado = Estado::NomeEquipe;
    antEnter =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter);
}

void Menu::mostrarVitoriaFaseFloresta()
{
    resultadoFaseCaverna = false;
    resultadoVitoria = true;
    estado = Estado::Resultado;
}

void Menu::mostrarVitoriaFaseCaverna()
{
    resultadoFaseCaverna = true;
    resultadoVitoria = true;
    estado = Estado::Resultado;
}

void Menu::mostrarDerrotaFaseFloresta()
{
    resultadoFaseCaverna = false;
    resultadoVitoria = false;
    estado = Estado::Resultado;
}

void Menu::mostrarDerrotaFaseCaverna()
{
    resultadoFaseCaverna = true;
    resultadoVitoria = false;
    estado = Estado::Resultado;
}

void Menu::mostrarPausa()
{
    estado = Estado::Pausa;
    selecionada = 0;
    antEnter =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter);
}

void Menu::desenharPainel(float largura, float altura, bool fundoCaverna)
{
    sf::RectangleShape& fundoAtual = fundoCaverna ? fundoVitoria : fundo;
    fundoAtual.setSize(sf::Vector2f(largura, altura));
    pGG->desenharObjeto(fundoAtual);

    if (texturasOk) {
        const sf::Vector2u tamanhoPlaca = texPlaca.getSize();
        const float escala = altura * 0.92f
            / static_cast<float>(tamanhoPlaca.y);
        placa->setScale(sf::Vector2f(escala, escala));
        placa->setOrigin(sf::Vector2f(
            static_cast<float>(tamanhoPlaca.x) / 2.f,
            static_cast<float>(tamanhoPlaca.y) / 2.f));
        placa->setPosition(sf::Vector2f(largura / 2.f, altura / 2.f));
        pGG->desenharObjeto(*placa);
    }
}

void Menu::desenharLista(
    float largura, float altura,
    const std::vector<std::string>& opcoes)
{
    desenharPainel(largura, altura, false);
    if (!temFonte) {
        return;
    }

    std::string tituloTela;
    if (estado == Estado::SelecionarJogadores) {
        tituloTela = "Escolha os jogadores";
    } else if (estado == Estado::SelecionarFase) {
        tituloTela = "Escolha a fase";
    } else {
        tituloTela = "Ranking";
    }

    const bool menuDeEscolha =
        estado == Estado::SelecionarJogadores
        || estado == Estado::SelecionarFase;
    const float alturaPainel = altura * 0.92f;
    const float topoPainel = (altura - alturaPainel) / 2.f;
    float larguraPainel = largura * 0.5f;
    if (texturasOk) {
        const sf::Vector2u tamanhoPlaca = texPlaca.getSize();
        larguraPainel = static_cast<float>(tamanhoPlaca.x)
            * alturaPainel / static_cast<float>(tamanhoPlaca.y);
    }

    sf::Text cabecalho(
        fonte,
        sf::String::fromUtf8(tituloTela.begin(), tituloTela.end()),
        40);
    estilizarTexto(cabecalho, sf::Color(255, 240, 200), 3.f);
    ajustarTexto(cabecalho, larguraPainel * 0.7f);
    centralizarTexto(
        cabecalho, largura / 2.f, topoPainel + alturaPainel * 0.30f);
    pGG->desenharObjeto(cabecalho);

    const float tamanhoBotao = std::min(
        larguraPainel * 0.22f, alturaPainel * 0.085f);
    const float primeiroY = topoPainel + alturaPainel * 0.44f;
    const float espacamentoEscolha = alturaPainel * 0.13f;
    const float espacamentoRanking = std::min(
        42.f, altura * 0.48f
            / static_cast<float>(std::max<std::size_t>(1, opcoes.size())));
    const float primeiroRankingY = altura / 2.f
        - espacamentoRanking * static_cast<float>(opcoes.size() - 1) / 2.f;
    for (std::size_t i = 0; i < opcoes.size(); ++i) {
        const float y = menuDeEscolha
            ? primeiroY + espacamentoEscolha * static_cast<float>(i)
            : primeiroRankingY + espacamentoRanking * static_cast<float>(i);
        if (menuDeEscolha && texturasOk) {
            const sf::Texture& texturaBotao =
                i == 2 ? texX : texPlay;
            sf::Sprite botao(texturaBotao);
            const sf::Vector2u tamanhoTextura = texturaBotao.getSize();
            const float escala = tamanhoBotao
                / static_cast<float>(tamanhoTextura.x);
            botao.setScale(sf::Vector2f(escala, escala));
            botao.setOrigin(sf::Vector2f(
                static_cast<float>(tamanhoTextura.x) / 2.f,
                static_cast<float>(tamanhoTextura.y) / 2.f));
            botao.setPosition(sf::Vector2f(largura / 2.f, y));
            botao.setColor(
                static_cast<int>(i) == selecionada
                    ? sf::Color::White
                    : sf::Color(190, 190, 190));
            pGG->desenharObjeto(botao);
        }

        sf::Text linha(fonte, opcoes[i], 24);
        estilizarTexto(
            linha,
            static_cast<int>(i) == selecionada
                ? sf::Color(255, 220, 60)
                : sf::Color(255, 240, 200),
            2.f);
        if (menuDeEscolha) {
            ajustarTexto(linha, larguraPainel * 0.48f);
            centralizarTexto(
                linha,
                largura / 2.f,
                y + tamanhoBotao * 0.56f + alturaPainel * 0.02f);
        } else {
            ajustarTexto(linha, largura * 0.75f);
            centralizarTexto(linha, largura / 2.f, y);
        }
        pGG->desenharObjeto(linha);
    }
}

void Menu::desenharResultado(float largura, float altura)
{
    desenharPainel(largura, altura, true);

    float larguraTexto = largura * 0.8f;
    if (texturasOk) {
        larguraTexto = placa->getGlobalBounds().size.x * 0.74f;
    }

    if (temFonte) {
        const std::string mensagemUtf8 = resultadoVitoria
            ? (resultadoFaseCaverna
                ? u8"Você venceu a fase da Caverna!"
                : u8"Você venceu a fase da Floresta!")
            : u8"Você perdeu =(";
        sf::Text mensagem(
            fonte,
            sf::String::fromUtf8(mensagemUtf8.begin(), mensagemUtf8.end()),
            40);
        estilizarTexto(mensagem, sf::Color(255, 240, 200), 3.f);
        ajustarTexto(mensagem, larguraTexto);
        centralizarTexto(mensagem, largura / 2.f, altura * 0.46f);
        pGG->desenharObjeto(mensagem);

        const char* textoInstrucao = !resultadoVitoria
            || resultadoFaseCaverna
            ? "Pressione enter para voltar ao menu"
            : "Pressione enter para jogar a fase da Caverna";
        sf::Text instrucao(fonte, textoInstrucao, 24);
        estilizarTexto(instrucao, sf::Color(255, 240, 200), 2.f);
        ajustarTexto(instrucao, larguraTexto);
        centralizarTexto(instrucao, largura / 2.f, altura * 0.61f);
        pGG->desenharObjeto(instrucao);
    }
}

void Menu::desenharPontuacao(int pontos)
{
    if (!pGG || !temFonte) {
        return;
    }

    sf::Text texto(
        fonte,
        "Pontuacao da equipe: " + std::to_string(std::max(0, pontos)),
        20);
    texto.setFillColor(sf::Color(255, 240, 200));
    texto.setOutlineColor(sf::Color(60, 30, 10));
    texto.setOutlineThickness(1.f);
    texto.setPosition(sf::Vector2f(20.f, 78.f));
    pGG->desenharObjeto(texto);
}

void Menu::executar()
{
    if (!pGG) {
        return;
    }

    sf::Vector2u tam = pGG->getTamanhoJanela();
    float largura = static_cast<float>(tam.x);
    float altura = static_cast<float>(tam.y);
    const bool cima =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)
        || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)
        || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A);
    const bool baixo =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)
        || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)
        || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D);
    const bool enter =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter);
    const bool espaco =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);
    const bool confirma = enter || espaco;
    const bool clique =
        sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);

    if (estado == Estado::Principal) {
        posicionar(largura, altura);
        if (cima && !antEsq) {
            selecionada = (selecionada + 3) % 4;
        }
        if (baixo && !antDir) {
            selecionada = (selecionada + 1) % 4;
        }

        const sf::Vector2i mouse = pGG->getPosicaoMouse();
        const sf::Vector2f posMouse(
            static_cast<float>(mouse.x),
            static_cast<float>(mouse.y));
        if (texturasOk && mouse != antMouse) {
            for (int i = 0; i < 4; ++i) {
                if (botoes[i]->getGlobalBounds().contains(posMouse)) {
                    selecionada = i;
                }
            }
        }

        bool confirmou = confirma && !antEnter;
        if (texturasOk && clique && !antClique) {
            for (int i = 0; i < 4; ++i) {
                if (botoes[i]->getGlobalBounds().contains(posMouse)) {
                    selecionada = i;
                    confirmou = true;
                }
            }
        }

        antEsq = cima;
        antDir = baixo;
        antEnter = confirma;
        antClique = clique;
        antMouse = mouse;

        if (confirmou) {
            confirmarPrincipal();
            return;
        }

        posicionar(largura, altura);
        fundo.setSize(sf::Vector2f(largura, altura));
        pGG->desenharObjeto(fundo);
        if (texturasOk) {
            pGG->desenharObjeto(*placa);
            for (int i = 0; i < 4; ++i) {
                pGG->desenharObjeto(*botoes[i]);
            }
        }
        if (temFonte) {
            pGG->desenharObjeto(*titulo);
            for (int i = 0; i < 4; ++i) {
                pGG->desenharObjeto(*rotulos[i]);
            }
            if (!erroPersistencia.empty()) {
                sf::Text status(fonte, erroPersistencia, 24);
                estilizarTexto(status, sf::Color(255, 100, 100), 2.f);
                ajustarTexto(status, largura * 0.6f);
                centralizarTexto(status, largura / 2.f, altura * 0.91f);
                pGG->desenharObjeto(status);
            }
        }
        return;
    }

    if (estado == Estado::SelecionarJogadores
        || estado == Estado::SelecionarFase) {
        const std::vector<std::string> opcoes = {
            estado == Estado::SelecionarJogadores
                ? "1 jogador" : "Floresta",
            estado == Estado::SelecionarJogadores
                ? "2 jogadores" : "Caverna",
            "Voltar"
        };
        if (cima && !antEsq) {
            selecionada = (selecionada + 2) % 3;
        }
        if (baixo && !antDir) {
            selecionada = (selecionada + 1) % 3;
        }

        bool confirmouClique = false;
        const sf::Vector2i mouse = pGG->getPosicaoMouse();
        if (texturasOk && clique && !antClique) {
            const float alturaPainel = altura * 0.92f;
            const float topoPainel = (altura - alturaPainel) / 2.f;
            const sf::Vector2u tamanhoPlaca = texPlaca.getSize();
            const float larguraPainel =
                static_cast<float>(tamanhoPlaca.x) * alturaPainel
                / static_cast<float>(tamanhoPlaca.y);
            const float tamanhoBotao = std::min(
                larguraPainel * 0.22f, alturaPainel * 0.085f);
            const float primeiroY = topoPainel + alturaPainel * 0.44f;
            const float espacamento = alturaPainel * 0.13f;
            const sf::Vector2f posMouse(
                static_cast<float>(mouse.x),
                static_cast<float>(mouse.y));
            for (int i = 0; i < static_cast<int>(opcoes.size()); ++i) {
                const sf::FloatRect limites(
                    sf::Vector2f(
                        largura / 2.f - larguraPainel * 0.25f,
                        primeiroY + espacamento * i - tamanhoBotao * 0.5f),
                    sf::Vector2f(
                        larguraPainel * 0.5f, espacamento));
                if (limites.contains(posMouse)) {
                    selecionada = i;
                    confirmouClique = true;
                    break;
                }
            }
        }

        const bool confirmou = confirma && !antEnter;
        antEsq = cima;
        antDir = baixo;
        antEnter = confirma;
        antClique = clique;
        if (confirmou || confirmouClique) {
            confirmarSelecao();
            return;
        }
        desenharLista(largura, altura, opcoes);
        return;
    }

    if (estado == Estado::Ranking) {
        if ((enter || sf::Keyboard::isKeyPressed(
                 sf::Keyboard::Key::Escape)) && !antEnter) {
            estado = Estado::Principal;
            selecionada = 1;
            antEnter = enter || espaco;
            return;
        }
        antEnter = enter || espaco;
        std::vector<std::string> linhas;
        for (std::size_t i = 0; i < pontuacoes.size(); ++i) {
            std::ostringstream linha;
            linha << (i + 1) << ". " << pontuacoes[i].first
                  << " - " << pontuacoes[i].second;
            linhas.push_back(linha.str());
        }
        if (linhas.empty()) {
            linhas.push_back(erroPersistencia.empty()
                ? "Ainda nao ha pontuacoes."
                : erroPersistencia);
        } else if (!erroPersistencia.empty()) {
            linhas.push_back(erroPersistencia);
        }
        linhas.push_back("Pressione Enter para voltar");
        selecionada = -1;
        desenharLista(largura, altura, linhas);
        return;
    }

    if (estado == Estado::NomeEquipe) {
        const std::vector<char32_t> digitados =
            pGG->consumirTextoDigitado();
        for (char32_t caractere : digitados) {
            if (caractere == U'\b' || caractere == 127) {
                if (!nomeEquipe.empty()) {
                    nomeEquipe.pop_back();
                }
            } else if (caractere >= 32 && caractere <= 126
                       && nomeEquipe.size() < 24) {
                nomeEquipe.push_back(static_cast<char>(caractere));
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Backspace)
            && !nomeEquipe.empty()) {
            nomeEquipe.pop_back();
        }
        const bool confirmou = enter && !antEnter;
        antEnter = enter || espaco;
        if (confirmou) {
            confirmarNome();
        }

        desenharPainel(largura, altura, true);
        if (temFonte) {
            sf::Text tituloNome(fonte, "Nome da equipe", 40);
            estilizarTexto(tituloNome, sf::Color(255, 240, 200), 3.f);
            centralizarTexto(tituloNome, largura / 2.f, altura * 0.34f);
            pGG->desenharObjeto(tituloNome);

            sf::Text nome(fonte, nomeEquipe + "_", 24);
            estilizarTexto(nome, sf::Color(255, 220, 60), 2.f);
            ajustarTexto(nome, largura * 0.5f);
            centralizarTexto(nome, largura / 2.f, altura * 0.48f);
            pGG->desenharObjeto(nome);

            sf::Text instrucao(
                fonte, "Digite o nome e pressione Enter para salvar", 24);
            estilizarTexto(instrucao, sf::Color(255, 240, 200), 2.f);
            ajustarTexto(instrucao, largura * 0.58f);
            centralizarTexto(instrucao, largura / 2.f, altura * 0.62f);
            pGG->desenharObjeto(instrucao);

            if (!erroPersistencia.empty()) {
                sf::Text erro(fonte, erroPersistencia, 24);
                estilizarTexto(erro, sf::Color(255, 100, 100), 2.f);
                ajustarTexto(erro, largura * 0.58f);
                centralizarTexto(erro, largura / 2.f, altura * 0.70f);
                pGG->desenharObjeto(erro);
            }
        }
        return;
    }

    if (estado == Estado::Resultado) {
        const bool confirmou = enter && !antEnter;
        antEnter = enter || espaco;
        antClique = clique;
        if (confirmou) {
            if (resultadoVitoria && !resultadoFaseCaverna && pJogo) {
                estado = Estado::Principal;
                pJogo->iniciarFaseCaverna();
            } else {
                estado = Estado::Principal;
                selecionada = 0;
            }
            return;
        }
        desenharResultado(largura, altura);
        return;
    }

    const std::vector<std::string> opcoes = {
        "Continuar",
        "Salvar partida",
        "Voltar ao menu"
    };
    if (cima && !antEsq) {
        selecionada = (selecionada + 2) % 3;
    }
    if (baixo && !antDir) {
        selecionada = (selecionada + 1) % 3;
    }
    const bool confirmou = enter && !antEnter;
    antEsq = cima;
    antDir = baixo;
    antEnter = enter || espaco;
    if (confirmou) {
        if (selecionada == 0) {
            estado = Estado::Principal;
            if (pJogo) {
                pJogo->retomarPartida();
            }
        } else if (selecionada == 1) {
            erroPersistencia = pJogo && pJogo->salvarPartida()
                ? "Partida salva."
                : "Falha ao salvar a partida.";
        } else {
            estado = Estado::Principal;
            if (pJogo) {
                pJogo->retornarMenu();
            }
        }
    }

    sf::RectangleShape escurecer(sf::Vector2f(largura, altura));
    escurecer.setFillColor(sf::Color(0, 0, 0, 150));
    pGG->desenharObjeto(escurecer);
    if (texturasOk) {
        const sf::Vector2u tamanhoPlaca = texPlaca.getSize();
        const float escala = altura * 0.7f
            / static_cast<float>(tamanhoPlaca.y);
        placa->setScale(sf::Vector2f(escala, escala));
        placa->setOrigin(sf::Vector2f(
            static_cast<float>(tamanhoPlaca.x) / 2.f,
            static_cast<float>(tamanhoPlaca.y) / 2.f));
        placa->setPosition(sf::Vector2f(largura / 2.f, altura / 2.f));
        pGG->desenharObjeto(*placa);
    }
    if (temFonte) {
        sf::Text cabecalho(fonte, "Jogo pausado", 40);
        estilizarTexto(cabecalho, sf::Color(255, 240, 200), 3.f);
        centralizarTexto(cabecalho, largura / 2.f, altura * 0.34f);
        pGG->desenharObjeto(cabecalho);

        for (std::size_t i = 0; i < opcoes.size(); ++i) {
            sf::Text linha(fonte, opcoes[i], 24);
            estilizarTexto(
                linha,
                static_cast<int>(i) == selecionada
                    ? sf::Color(255, 220, 60)
                    : sf::Color(255, 240, 200),
                2.f);
            centralizarTexto(
                linha,
                largura / 2.f,
                altura * 0.46f + static_cast<float>(i) * 46.f);
            pGG->desenharObjeto(linha);
        }
        if (!erroPersistencia.empty()) {
            sf::Text status(fonte, erroPersistencia, 24);
            estilizarTexto(status, sf::Color(255, 240, 200), 2.f);
            ajustarTexto(status, largura * 0.55f);
            centralizarTexto(status, largura / 2.f, altura * 0.68f);
            pGG->desenharObjeto(status);
        }
    }
}

}