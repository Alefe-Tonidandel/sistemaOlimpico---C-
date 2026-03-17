#include "../include/SistemaOlimpico.h"
#include "../include/ConsoleUtils.h"
#include "../include/Pais.h"
#include "../include/Atleta.h"
#include "../include/Treinador.h"
#include "../include/Modalidade.h"
#include "../include/Medalha.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <map>
#include <random>
#include <chrono>
#include <thread>
#include <set>

using namespace std;

// Construtor
SistemaOlimpico::SistemaOlimpico() {
    carregarDados();
}

// ============================================================================
// SISTEMA DE RELATÓRIOS ESTATÍSTICOS COMPLETO (PONTO EXTRA)
// ============================================================================

void SistemaOlimpico::mostrarRelatorios() {
    while (true) {
        ConsoleUtils::clearScreen();
        ConsoleUtils::showHeader("📊 RELATÓRIOS E ESTATÍSTICAS - PONTO EXTRA");

        cout << ConsoleUtils::BOLD << "Escolha o tipo de relatório:" << ConsoleUtils::RESET << endl;
        cout << "1. 📈 Número total de medalhas por país (todos anos/eventos)" << endl;
        cout << "2. 🏆 Classificação dos países com mais medalhas" << endl;
        cout << "3. 👑 Atletas que ganharam mais medalhas" << endl;
        cout << "4. 🏃 Atletas que mais participaram das competições" << endl;
        cout << "5. 🎯 Modalidades com maior quantidade de atletas" << endl;
        cout << "6. 📅 Anos em que países mais ganharam medalhas" << endl;
        cout << "7. 💾 Salvar todos relatórios em arquivos" << endl;
        cout << "8. ↩️ Voltar ao Menu Principal" << endl;

        cout << ConsoleUtils::BOLD << "\nEscolha uma opção: " << ConsoleUtils::RESET;
        int opcao;
        cin >> opcao;
        cin.ignore();

        switch (opcao) {
            case 1: relatorioTotalMedalhasPais(); break;
            case 2: relatorioPaisesMaisMedalhas(); break;
            case 3: relatorioAtletasMaisMedalhas(); break;
            case 4: relatorioAtletasMaisParticipacoes(); break;
            case 5: relatorioModalidadesPopulares(); break;
            case 6: relatorioAnosPaisesMaisMedalhas(); break;
            case 7: {
                // Salvar todos os relatórios
                stringstream todosRelatorios;
                todosRelatorios << "RELATÓRIO COMPLETO DO SISTEMA OLÍMPICO\n";
                todosRelatorios << "Gerado em: " << __DATE__ << " " << __TIME__ << "\n\n";
                
                // Chamar cada relatório e capturar sua saída
                streambuf* oldCout = cout.rdbuf();
                cout.rdbuf(todosRelatorios.rdbuf());
                
                relatorioTotalMedalhasPais();
                relatorioPaisesMaisMedalhas();
                relatorioAtletasMaisMedalhas();
                relatorioAtletasMaisParticipacoes();
                relatorioModalidadesPopulares();
                relatorioAnosPaisesMaisMedalhas();
                
                cout.rdbuf(oldCout);
                salvarRelatorioEmArquivo(todosRelatorios.str(), "Relatorio_Completo");
                break;
            }
            case 8: return;
            default: ConsoleUtils::showError("Opção inválida!");
        }

        if (opcao >= 1 && opcao <= 6) {
            cout << "\n" << ConsoleUtils::CYAN << "💾 Deseja salvar este relatório em arquivo? (s/n): " << ConsoleUtils::RESET;
            char salvar;
            cin >> salvar;
            if (salvar == 's' || salvar == 'S') {
                // Para salvar relatório individual, precisamos capturar a saída
                stringstream relatorioStream;
                streambuf* oldCout = cout.rdbuf();
                cout.rdbuf(relatorioStream.rdbuf());
                
                switch (opcao) {
                    case 1: relatorioTotalMedalhasPais(); break;
                    case 2: relatorioPaisesMaisMedalhas(); break;
                    case 3: relatorioAtletasMaisMedalhas(); break;
                    case 4: relatorioAtletasMaisParticipacoes(); break;
                    case 5: relatorioModalidadesPopulares(); break;
                    case 6: relatorioAnosPaisesMaisMedalhas(); break;
                }
                
                cout.rdbuf(oldCout);
                
                string titulo;
                switch (opcao) {
                    case 1: titulo = "Total_Medalhas_Pais"; break;
                    case 2: titulo = "Classificacao_Paises"; break;
                    case 3: titulo = "Atletas_Mais_Medalhas"; break;
                    case 4: titulo = "Atletas_Mais_Participacoes"; break;
                    case 5: titulo = "Modalidades_Mais_Populares"; break;
                    case 6: titulo = "Anos_Paises_Mais_Medalhas"; break;
                }
                
                salvarRelatorioEmArquivo(relatorioStream.str(), titulo);
            }
        }

        cout << "\nPressione Enter para continuar...";
        cin.get();
    }
}

// NOVO: Relatório de classificação dos países com mais medalhas (REQUISITO 2)
void SistemaOlimpico::relatorioPaisesMaisMedalhas() {
    ConsoleUtils::clearScreen();
    ConsoleUtils::showHeader("🏆 CLASSIFICAÇÃO DOS PAÍSES COM MAIS MEDALHAS");

    if (paises.empty()) {
        ConsoleUtils::showError("Nenhum país cadastrado!");
        return;
    }

    // Ordenar países por total de medalhas (decrescente)
    vector<shared_ptr<Pais>> paisesOrdenados = paises;
    sort(paisesOrdenados.begin(), paisesOrdenados.end(),
        [](const shared_ptr<Pais>& a, const shared_ptr<Pais>& b) {
            return a->getTotalMedalhas() > b->getTotalMedalhas();
        });

    cout << "Classificação dos Países por Total de Medalhas:\n";
    cout << "==============================================\n";

    int posicao = 1;
    for (const auto& pais : paisesOrdenados) {
        if (pais->getTotalMedalhas() > 0) {
            cout << posicao << ". " << pais->getNome() 
                 << " - " << pais->getTotalMedalhas() << " medalhas"
                 << " (🥇" << pais->getMedalhasPorTipo(TipoMedalha::OURO)
                 << " 🥈" << pais->getMedalhasPorTipo(TipoMedalha::PRATA)
                 << " 🥉" << pais->getMedalhasPorTipo(TipoMedalha::BRONZE) << ")\n";
            posicao++;
        }
    }

    if (posicao == 1) {
        cout << "Nenhum país com medalhas ainda.\n";
    }
}

// NOVO: Relatório de anos em que países mais ganharam medalhas (REQUISITO 6)
void SistemaOlimpico::relatorioAnosPaisesMaisMedalhas() {
    ConsoleUtils::clearScreen();
    ConsoleUtils::showHeader("📅 ANOS EM QUE PAÍSES MAIS GANHARAM MEDALHAS");

    if (paises.empty() || medalhas.empty()) {
        ConsoleUtils::showError("Nenhum dado disponível para análise!");
        return;
    }

    // Estrutura para armazenar medalhas por país e ano
    map<string, map<int, int>> medalhasPaisAno;

    // Coletar dados de medalhas por país e ano - CORREÇÃO: percorrer pessoas em vez de país->getAtletas()
    for (const auto& pessoa : pessoas) {
        if (pessoa->getTipo() == "Atleta") {
            auto atleta = dynamic_pointer_cast<Atleta>(pessoa);
            string codigoPais = atleta->getPais()->getCodigo();
            for (const auto& medalha : atleta->getMedalhas()) {
                medalhasPaisAno[codigoPais][medalha->getAno()]++;
            }
        }
    }

    cout << "Ano de Maior Sucesso por País:\n";
    cout << "==============================\n";

    for (const auto& paisEntry : medalhasPaisAno) {
        string codigoPais = paisEntry.first;
        const auto& anos = paisEntry.second;

        if (!anos.empty()) {
            // Encontrar ano com mais medalhas para este país
            auto melhorAno = max_element(anos.begin(), anos.end(),
                [](const auto& a, const auto& b) { 
                    return a.second < b.second; 
                });

            auto pais = encontrarPais(codigoPais);
            if (pais) {
                cout << "🏆 " << pais->getNome() << ": " << melhorAno->second 
                     << " medalhas em " << melhorAno->first << "\n";

                // Detalhar medalhas por tipo no ano de maior sucesso - CORREÇÃO: percorrer pessoas
                int ouro = 0, prata = 0, bronze = 0;
                for (const auto& pessoa : pessoas) {
                    if (pessoa->getTipo() == "Atleta") {
                        auto atleta = dynamic_pointer_cast<Atleta>(pessoa);
                        if (atleta->getPais()->getCodigo() == codigoPais) {
                            for (const auto& medalha : atleta->getMedalhas()) {
                                if (medalha->getAno() == melhorAno->first) {
                                    switch (medalha->getTipo()) {
                                        case TipoMedalha::OURO: ouro++; break;
                                        case TipoMedalha::PRATA: prata++; break;
                                        case TipoMedalha::BRONZE: bronze++; break;
                                    }
                                }
                            }
                        }
                    }
                }
                cout << "   Detalhe: " << ouro << "🥇 " << prata << "🥈 " << bronze << "🥉\n\n";
            }
        }
    }

    // Análise adicional: países com medalhas em múltiplos anos
    cout << "\nPaíses com Medalhas em Múltiplos Anos:\n";
    cout << "=====================================\n";

    for (const auto& paisEntry : medalhasPaisAno) {
        if (paisEntry.second.size() > 1) {
            auto pais = encontrarPais(paisEntry.first);
            if (pais) {
                cout << "📅 " << pais->getNome() << ": " 
                     << paisEntry.second.size() << " anos diferentes\n";
                
                cout << "   Anos: ";
                for (const auto& anoEntry : paisEntry.second) {
                    cout << anoEntry.first << "(" << anoEntry.second << ") ";
                }
                cout << "\n\n";
            }
        }
    }
}

// MÉTODO AUXILIAR PARA SALVAR RELATÓRIOS EM ARQUIVO
void SistemaOlimpico::salvarRelatorioEmArquivo(const string& conteudo, const string& titulo) {
    string nomeArquivo = titulo + "_" + to_string(time(nullptr)) + ".txt";
    
    ofstream arquivo(nomeArquivo);
    if (arquivo.is_open()) {
        arquivo << "RELATÓRIO DO SISTEMA OLÍMPICO - " << titulo << endl;
        arquivo << "Gerado em: " << __DATE__ << " " << __TIME__ << endl;
        arquivo << "==========================================" << endl << endl;
        arquivo << conteudo;
        arquivo.close();
        ConsoleUtils::showSuccess("Relatório salvo em: " + nomeArquivo);
    } else {
        ConsoleUtils::showError("Erro ao salvar arquivo!");
    }
}

// ============================================================================
// MÉTODOS EXISTENTES (MANTIDOS EXATAMENTE COMO ESTAVAM)
// ============================================================================

// Métodos auxiliares
shared_ptr<Pais> SistemaOlimpico::encontrarPais(const string& codigo) {
    for (const auto& pais : paises) {
        if (pais->getCodigo() == codigo) {
            return pais;
        }
    }
    return nullptr;
}

shared_ptr<Modalidade> SistemaOlimpico::encontrarModalidade(const string& codigo) {
    for (const auto& mod : modalidades) {
        if (mod->getCodigo() == codigo) {
            return mod;
        }
    }
    return nullptr;
}

shared_ptr<Atleta> SistemaOlimpico::encontrarAtleta(const string& nome) {
    for (const auto& pessoa : pessoas) {
        if (pessoa->getTipo() == "Atleta" && pessoa->getNome() == nome) {
            return dynamic_pointer_cast<Atleta>(pessoa);
        }
    }
    return nullptr;
}

void SistemaOlimpico::mostrarMenu() {
    while (true) {
        ConsoleUtils::clearScreen();
        ConsoleUtils::showHeader("SISTEMA DE GESTÃO OLÍMPICA");
        
        cout << ConsoleUtils::BOLD << ConsoleUtils::CYAN << "📊 DASHBOARD: " 
             << getTotalPaises() << " países | " 
             << getTotalAtletas() << " atletas | " 
             << getTotalMedalhas() << " medalhas" 
             << ConsoleUtils::RESET << endl << endl;

        cout << ConsoleUtils::GREEN << "1.  📍 Cadastrar País" << ConsoleUtils::RESET << endl;
        cout << ConsoleUtils::GREEN << "2.  🏃 Cadastrar Atleta" << ConsoleUtils::RESET << endl;
        cout << ConsoleUtils::GREEN << "3.  👨‍🏫 Cadastrar Treinador" << ConsoleUtils::RESET << endl;
        cout << ConsoleUtils::GREEN << "4.  🎯 Criar Modalidade" << ConsoleUtils::RESET << endl;
        cout << ConsoleUtils::GREEN << "5.  🏅 Criar Medalha" << ConsoleUtils::RESET << endl;
        cout << ConsoleUtils::GREEN << "6.  💰 Premiar Atleta" << ConsoleUtils::RESET << endl;
        cout << ConsoleUtils::GREEN << "7.  📊 Quadro de Medalhas" << ConsoleUtils::RESET << endl;
        cout << ConsoleUtils::GREEN << "8.  👥 Listar Atletas por Modalidade" << ConsoleUtils::RESET << endl;
        cout << ConsoleUtils::GREEN << "9.  📈 Relatórios e Estatísticas" << ConsoleUtils::RESET << endl;
        cout << ConsoleUtils::YELLOW << "10. 🎮 Dashboard Interativo" << ConsoleUtils::RESET << endl;
        cout << ConsoleUtils::YELLOW << "11. 🔍 Buscar Informações" << ConsoleUtils::RESET << endl;
        cout << ConsoleUtils::YELLOW << "12. ⚡ Simular Competição" << ConsoleUtils::RESET << endl;
        cout << ConsoleUtils::YELLOW << "13. 🏆 Sistema de Conquistas" << ConsoleUtils::RESET << endl;
        cout << ConsoleUtils::RED << "14. 💾 Salvar e Sair" << ConsoleUtils::RESET << endl;
        
        cout << endl << ConsoleUtils::BOLD << "Escolha uma opção: " << ConsoleUtils::RESET;

        int opcao;
        cin >> opcao;
        cin.ignore();

        switch (opcao) {
            case 1: cadastrarPais(); break;
            case 2: cadastrarAtleta(); break;
            case 3: cadastrarTreinador(); break;
            case 4: criarModalidade(); break;
            case 5: criarMedalha(); break;
            case 6: premiarAtleta(); break;
            case 7: exibirQuadroMedalhas(); break;
            case 8: listarAtletasModalidade(); break;
            case 9: mostrarRelatorios(); break;
            case 10: mostrarDashboard(); break;
            case 11: buscarInformacoes(); break;
            case 12: simularCompeticao(); break;
            case 13: mostrarConquistas(); break;
            case 14: salvarDados(); return;
            default: ConsoleUtils::showError("Opção inválida!");
        }
        cout << "\nPressione Enter para continuar...";
        cin.get();
    }
}

void SistemaOlimpico::cadastrarPais() {
    string codigo, nome;
    cout << "🌍 CADASTRO DE PAÍS" << endl;
    cout << "Código (3 letras): ";
    cin >> codigo;
    
    // Validar código
    if (codigo.length() != 3) {
        cout << "❌ O código deve ter exatamente 3 letras!" << endl;
        return;
    }
    
    cout << "Nome: ";
    cin.ignore();
    getline(cin, nome);

    if (encontrarPais(codigo)) {
        cout << "❌ País já cadastrado!" << endl;
        return;
    }

    paises.push_back(make_shared<Pais>(codigo, nome));
    cout << "✅ País cadastrado com sucesso!" << endl;
}

void SistemaOlimpico::cadastrarAtleta() {
    if (paises.empty()) {
        cout << "❌ Cadastre países primeiro!" << endl;
        return;
    }

    string nome, genero, codigoPais;
    int anoNascimento, participacoes;

    cout << "🏃 CADASTRO DE ATLETA" << endl;
    cout << "Nome: ";
    getline(cin, nome);
    cout << "Gênero: ";
    getline(cin, genero);
    cout << "Ano de Nascimento: ";
    cin >> anoNascimento;
    cout << "Número de Participações: ";
    cin >> participacoes;
    cout << "Código do País: ";
    cin >> codigoPais;

    auto pais = encontrarPais(codigoPais);
    if (!pais) {
        cout << "❌ País não encontrado!" << endl;
        return;
    }

    auto atleta = make_shared<Atleta>(nome, genero, anoNascimento, pais, participacoes);
    
    // Associar modalidades
    if (!modalidades.empty()) {
        char associarModalidades;
        cout << "Deseja associar modalidades ao atleta? (s/n): ";
        cin >> associarModalidades;
        if (associarModalidades == 's' || associarModalidades == 'S') {
            cout << "Modalidades disponíveis:" << endl;
            for (const auto& mod : modalidades) {
                cout << " - " << mod->getCodigo() << ": " << mod->getNome() << endl;
            }
            string codigoModalidade;
            cout << "Digite o código da modalidade (ou 'fim' para terminar): ";
            while (cin >> codigoModalidade && codigoModalidade != "fim") {
                auto modalidade = encontrarModalidade(codigoModalidade);
                if (modalidade) {
                    atleta->adicionarModalidade(modalidade);
                    cout << "Modalidade " << modalidade->getNome() << " associada com sucesso!" << endl;
                } else {
                    cout << "❌ Modalidade não encontrada!" << endl;
                }
                cout << "Digite o código da modalidade (ou 'fim' para terminar): ";
            }
        }
    }
    
    pessoas.push_back(atleta);
    cout << "✅ Atleta cadastrado com sucesso!" << endl;
}

void SistemaOlimpico::cadastrarTreinador() {
    if (paises.empty()) {
        cout << "❌ Cadastre países primeiro!" << endl;
        return;
    }

    string nome, genero, codigoPais;
    int anoNascimento;

    cout << "👨‍🏫 CADASTRO DE TREINADOR" << endl;
    cout << "Nome: ";
    getline(cin, nome);
    cout << "Gênero: ";
    getline(cin, genero);
    cout << "Ano de Nascimento: ";
    cin >> anoNascimento;
    cout << "Código do País: ";
    cin >> codigoPais;

    auto pais = encontrarPais(codigoPais);
    if (!pais) {
        cout << "❌ País não encontrado!" << endl;
        return;
    }

    auto treinador = make_shared<Treinador>(nome, genero, anoNascimento, pais);
    pessoas.push_back(treinador);
    cout << "✅ Treinador cadastrado com sucesso!" << endl;
}

void SistemaOlimpico::criarModalidade() {
    string codigo, nome;
    int evento;

    cout << "🎯 CRIAR MODALIDADE" << endl;
    cout << "Código: ";
    cin >> codigo;
    cout << "Nome: ";
    cin.ignore();
    getline(cin, nome);
    cout << "Evento (1-Olimpíadas, 2-Olimpíadas Inverno, 3-Paralimpíadas): ";
    cin >> evento;

    Evento tipoEvento;
    switch (evento) {
        case 1: tipoEvento = Evento::OLIMPIADAS; break;
        case 2: tipoEvento = Evento::OLIMPIADAS_INVERNO; break;
        case 3: tipoEvento = Evento::PARALIMPIADAS; break;
        default: 
            cout << "❌ Evento inválido!" << endl;
            return;
    }

    modalidades.push_back(make_shared<Modalidade>(codigo, nome, tipoEvento));
    cout << "✅ Modalidade criada com sucesso!" << endl;
}

void SistemaOlimpico::criarMedalha() {
    if (modalidades.empty()) {
        cout << "❌ Cadastre modalidades primeiro!" << endl;
        return;
    }

    int tipo, ano;
    string codigoModalidade;

    cout << "🏅 CRIAR MEDALHA" << endl;
    cout << "Tipo (1-Ouro, 2-Prata, 3-Bronze): ";
    cin >> tipo;
    cout << "Ano: ";
    cin >> ano;
    cout << "Código da Modalidade: ";
    cin >> codigoModalidade;

    auto modalidade = encontrarModalidade(codigoModalidade);
    if (!modalidade) {
        cout << "❌ Modalidade não encontrada!" << endl;
        return;
    }

    TipoMedalha tipoMedalha;
    switch (tipo) {
        case 1: tipoMedalha = TipoMedalha::OURO; break;
        case 2: tipoMedalha = TipoMedalha::PRATA; break;
        case 3: tipoMedalha = TipoMedalha::BRONZE; break;
        default: 
            cout << "❌ Tipo de medalha inválido!" << endl;
            return;
    }

    medalhas.push_back(make_shared<Medalha>(tipoMedalha, modalidade, ano));
    cout << "✅ Medalha criada com sucesso!" << endl;
}

void SistemaOlimpico::premiarAtleta() {
    if (pessoas.empty() || medalhas.empty()) {
        cout << "❌ Cadastre atletas e medalhas primeiro!" << endl;
        return;
    }

    string nomeAtleta;
    int indiceMedalha;

    cout << "💰 PREMIAR ATLETA" << endl;
    cout << "Nome do Atleta: ";
    cin.ignore(); // Limpar o buffer
    getline(cin, nomeAtleta);

    auto atleta = encontrarAtleta(nomeAtleta);
    if (!atleta) {
        cout << "❌ Atleta não encontrado!" << endl;
        return;
    }

    cout << "Medalhas disponíveis:" << endl;
    for (size_t i = 0; i < medalhas.size(); i++) {
        auto medalha = medalhas[i];
        cout << i + 1 << ". " << medalha->getTipoString() 
             << " - " << medalha->getModalidade()->getNome()
             << " (" << medalha->getAno() << ")" << endl;
    }

    cout << "Escolha a medalha (número): ";
    cin >> indiceMedalha;

    if (indiceMedalha < 1 || indiceMedalha > static_cast<int>(medalhas.size())) {
        cout << "❌ Medalha inválida!" << endl;
        return;
    }

    auto medalha = medalhas[indiceMedalha - 1];
    atleta->adicionarMedalha(medalha);
    
    // Associar a modalidade da medalha ao atleta, se ainda não estiver associada
    bool modalidadeJaAssociada = false;
    for (const auto& mod : atleta->getModalidades()) {
        if (mod->getCodigo() == medalha->getModalidade()->getCodigo()) {
            modalidadeJaAssociada = true;
            break;
        }
    }
    if (!modalidadeJaAssociada) {
        atleta->adicionarModalidade(medalha->getModalidade());
        cout << "Modalidade " << medalha->getModalidade()->getNome() << " associada ao atleta." << endl;
    }
    
    cout << "✅ Atleta premiado com sucesso!" << endl;
}

void SistemaOlimpico::exibirQuadroMedalhas() {
    if (paises.empty()) {
        cout << "❌ Nenhum país cadastrado!" << endl;
        return;
    }

    // Ordenar países por pontuação
    vector<shared_ptr<Pais>> paisesOrdenados = paises;
    sort(paisesOrdenados.begin(), paisesOrdenados.end(),
        [](const shared_ptr<Pais>& a, const shared_ptr<Pais>& b) {
            return a->getPontuacao() > b->getPontuacao();
        });

    cout << "📊 QUADRO DE MEDALHAS" << endl;
    cout << "==================================================================" << endl;
    cout << setw(3) << "Pos" << setw(8) << "Código" << setw(20) << "País"
         << setw(6) << "🥇" << setw(6) << "🥈" << setw(6) << "🥉" 
         << setw(8) << "Total" << setw(10) << "Pontos" << endl;
    cout << "==================================================================" << endl;

    int posicao = 1;
    for (const auto& pais : paisesOrdenados) {
        if (pais->getTotalMedalhas() > 0) {
            cout << setw(3) << posicao++
                 << setw(8) << pais->getCodigo()
                 << setw(20) << pais->getNome()
                 << setw(6) << pais->getMedalhasPorTipo(TipoMedalha::OURO)
                 << setw(6) << pais->getMedalhasPorTipo(TipoMedalha::PRATA)
                 << setw(6) << pais->getMedalhasPorTipo(TipoMedalha::BRONZE)
                 << setw(8) << pais->getTotalMedalhas()
                 << setw(10) << pais->getPontuacao() << endl;
        }
    }
    
    if (posicao == 1) {
        cout << "Nenhum país com medalhas ainda." << endl;
    }
}

void SistemaOlimpico::listarAtletasModalidade() {
    ConsoleUtils::clearScreen();
    ConsoleUtils::showHeader("LISTAR ATLETAS POR MODALIDADE");

    if (modalidades.empty()) {
        ConsoleUtils::showError("Nenhuma modalidade cadastrada!");
        return;
    }

    // Mostrar modalidades disponíveis
    cout << "Modalidades disponíveis:" << endl;
    for (const auto& mod : modalidades) {
        cout << " - " << mod->getCodigo() << ": " << mod->getNome() << endl;
    }

    string codigoModalidade;
    cout << "Digite o código da modalidade: ";
    cin >> codigoModalidade;

    auto modalidade = encontrarModalidade(codigoModalidade);
    if (!modalidade) {
        ConsoleUtils::showError("Modalidade não encontrada!");
        return;
    }

    cout << endl << "Atletas da modalidade " << modalidade->getNome() << ":" << endl;
    cout << "==================================" << endl;

    bool encontrou = false;
    for (const auto& pessoa : pessoas) {
        if (pessoa->getTipo() == "Atleta") {
            auto atleta = dynamic_pointer_cast<Atleta>(pessoa);
            for (const auto& mod : atleta->getModalidades()) {
                if (mod->getCodigo() == codigoModalidade) {
                    atleta->exibirDados();
                    cout << "----------------------------------" << endl;
                    encontrou = true;
                    break;
                }
            }
        }
    }

    if (!encontrou) {
        ConsoleUtils::showInfo("Nenhum atleta encontrado para esta modalidade.");
    }
}

void SistemaOlimpico::mostrarDashboard() {
    ConsoleUtils::clearScreen();
    ConsoleUtils::showHeader("DASHBOARD INTERATIVO");
    
    // Estatísticas rápidas
    cout << ConsoleUtils::BOLD << "📈 ESTATÍSTICAS GERAIS:" << ConsoleUtils::RESET << endl;
    cout << "🏁 Países participantes: " << ConsoleUtils::GREEN << getTotalPaises() << ConsoleUtils::RESET << endl;
    cout << "🏃 Atletas cadastrados: " << ConsoleUtils::GREEN << getTotalAtletas() << ConsoleUtils::RESET << endl;
    cout << "🎯 Modalidades: " << ConsoleUtils::GREEN << modalidades.size() << ConsoleUtils::RESET << endl;
    cout << "🏅 Medalhas distribuídas: " << ConsoleUtils::GREEN << getTotalMedalhas() << ConsoleUtils::RESET << endl;
    cout << "👑 País líder: " << ConsoleUtils::GREEN << getPaisLider() << ConsoleUtils::RESET << endl;
    
    cout << endl << ConsoleUtils::BOLD << "📊 TOP 5 PAÍSES:" << ConsoleUtils::RESET << endl;
    // Ordenar países por pontuação
    vector<shared_ptr<Pais>> paisesOrdenados = paises;
    sort(paisesOrdenados.begin(), paisesOrdenados.end(),
        [](const shared_ptr<Pais>& a, const shared_ptr<Pais>& b) {
            return a->getPontuacao() > b->getPontuacao();
        });

    int count = 0;
    for (const auto& pais : paisesOrdenados) {
        if (pais->getTotalMedalhas() > 0) {
            cout << count+1 << ". " << pais->getNome() << " - " << pais->getPontuacao() << " pontos" << endl;
            count++;
            if (count >= 5) break;
        }
    }
    if (count == 0) {
        cout << "Nenhum país com medalhas ainda." << endl;
    }
    
    cout << endl << ConsoleUtils::BOLD << "⭐ ATLETAS DESTAQUE:" << ConsoleUtils::RESET << endl;
    vector<shared_ptr<Atleta>> atletas;
    for (const auto& pessoa : pessoas) {
        if (pessoa->getTipo() == "Atleta") {
            atletas.push_back(dynamic_pointer_cast<Atleta>(pessoa));
        }
    }

    // Ordenar por medalhas
    sort(atletas.begin(), atletas.end(),
        [](const shared_ptr<Atleta>& a, const shared_ptr<Atleta>& b) {
            return a->getMedalhas().size() > b->getMedalhas().size();
        });

    count = 0;
    for (const auto& atleta : atletas) {
        if (atleta->getMedalhas().size() > 0) {
            cout << count+1 << ". " << atleta->getNome() << " - " << atleta->getMedalhas().size() << " medalhas" << endl;
            count++;
            if (count >= 5) break;
        }
    }
    if (count == 0) {
        cout << "Nenhum atleta com medalhas ainda." << endl;
    }
}

void SistemaOlimpico::simularCompeticao() {
    ConsoleUtils::clearScreen();
    ConsoleUtils::showHeader("SIMULAÇÃO DE COMPETIÇÃO");
    
    if (modalidades.empty() || paises.empty()) {
        ConsoleUtils::showError("Cadastre modalidades e países primeiro!");
        return;
    }
    
    ConsoleUtils::showLoading("Iniciando simulação olímpica", 3);
    
    // Simulação criativa - distribui medalhas aleatoriamente
    random_device rd;
    mt19937 gen(rd());
    
    for (const auto& modalidade : modalidades) {
        cout << endl << ConsoleUtils::BOLD << "🎯 Competição: " << modalidade->getNome() << ConsoleUtils::RESET << endl;
        
        // Simular podio
        vector<shared_ptr<Pais>> participantes = paises;
        shuffle(participantes.begin(), participantes.end(), gen);
        
        if (participantes.size() >= 3) {
            // Distribuir medalhas
            auto ouro = make_shared<Medalha>(TipoMedalha::OURO, modalidade, 2024);
            auto prata = make_shared<Medalha>(TipoMedalha::PRATA, modalidade, 2024);
            auto bronze = make_shared<Medalha>(TipoMedalha::BRONZE, modalidade, 2024);
            
            medalhas.push_back(ouro);
            medalhas.push_back(prata);
            medalhas.push_back(bronze);
            
            participantes[0]->adicionarMedalha(ouro);
            participantes[1]->adicionarMedalha(prata);
            participantes[2]->adicionarMedalha(bronze);
            
            cout << ConsoleUtils::GREEN << "🥇 " << participantes[0]->getNome() << ConsoleUtils::RESET << endl;
            cout << ConsoleUtils::YELLOW << "🥈 " << participantes[1]->getNome() << ConsoleUtils::RESET << endl;
            cout << ConsoleUtils::RED << "🥉 " << participantes[2]->getNome() << ConsoleUtils::RESET << endl;
        }
    }
    
    ConsoleUtils::showSuccess("Simulação completada! Medalhas distribuídas.");
}

void SistemaOlimpico::buscarInformacoes() {
    ConsoleUtils::clearScreen();
    ConsoleUtils::showHeader("SISTEMA DE BUSCA AVANÇADA");
    
    cout << "1. 🔍 Buscar Atleta por Nome" << endl;
    cout << "2. 🌍 Buscar Países" << endl;
    cout << "3. 🎯 Buscar Modalidades" << endl;
    cout << "4. 🏅 Buscar Medalhas por Ano" << endl;
    cout << "Escolha: ";
    
    int opcao;
    cin >> opcao;
    cin.ignore();
    
    switch (opcao) {
        case 1: {
            string nome;
            cout << "Digite o nome do atleta: ";
            getline(cin, nome);
            
            bool encontrou = false;
            for (const auto& pessoa : pessoas) {
                if (pessoa->getTipo() == "Atleta" && 
                    pessoa->getNome().find(nome) != string::npos) {
                    pessoa->exibirDados();
                    encontrou = true;
                }
            }
            if (!encontrou) ConsoleUtils::showError("Nenhum atleta encontrado!");
            break;
        }
        case 2: {
            string codigo;
            cout << "Digite o código do país: ";
            cin >> codigo;
            auto pais = encontrarPais(codigo);
            if (pais) {
                cout << "País encontrado: " << pais->getNome() << endl;
                cout << "Medalhas: " << pais->getTotalMedalhas() << endl;
            } else {
                ConsoleUtils::showError("País não encontrado!");
            }
            break;
        }
        case 3: {
            string codigo;
            cout << "Digite o código da modalidade: ";
            cin >> codigo;
            auto modalidade = encontrarModalidade(codigo);
            if (modalidade) {
                cout << "Modalidade encontrada: " << modalidade->getNome() << endl;
                cout << "Evento: " << modalidade->getEventoString() << endl;
            } else {
                ConsoleUtils::showError("Modalidade não encontrada!");
            }
            break;
        }
        case 4: {
            int ano;
            cout << "Digite o ano: ";
            cin >> ano;
            int count = 0;
            for (const auto& medalha : medalhas) {
                if (medalha->getAno() == ano) {
                    count++;
                }
            }
            cout << "Em " << ano << " foram distribuídas " << count << " medalhas." << endl;
            break;
        }
        default: ConsoleUtils::showError("Opção inválida!");
    }
}

void SistemaOlimpico::mostrarConquistas() {
    ConsoleUtils::clearScreen();
    ConsoleUtils::showHeader("🏆 SISTEMA DE CONQUISTAS");
    
    cout << "🎖️  Conquistas Desbloqueadas:" << endl;
    cout << "==============================" << endl;
    
    if (getTotalPaises() >= 5) {
        cout << "✅ 🌍 Diplomata Olímpico - 5+ países cadastrados" << endl;
    } else {
        cout << "🔒 🌍 Diplomata Olímpico - Cadastre 5 países" << endl;
    }
    
    if (getTotalAtletas() >= 10) {
        cout << "✅ 🏃 Mestre do Esporte - 10+ atletas cadastrados" << endl;
    } else {
        cout << "🔒 🏃 Mestre do Esporte - Cadastre 10 atletas" << endl;
    }
    
    if (getTotalMedalhas() >= 15) {
        cout << "✅ 💰 Rico em Medalhas - 15+ medalhas distribuídas" << endl;
    } else {
        cout << "🔒 💰 Rico em Medalhas - Distribua 15 medalhas" << endl;
    }
    
    if (!modalidades.empty()) {
        cout << "✅ 🎯 Especialista - Pelo menos 1 modalidade criada" << endl;
    } else {
        cout << "🔒 🎯 Especialista - Crie uma modalidade" << endl;
    }
    
    // Verificar se há um país com medalhas de todos os tipos
    bool temTodosTipos = false;
    for (const auto& pais : paises) {
        if (pais->getMedalhasPorTipo(TipoMedalha::OURO) > 0 &&
            pais->getMedalhasPorTipo(TipoMedalha::PRATA) > 0 &&
            pais->getMedalhasPorTipo(TipoMedalha::BRONZE) > 0) {
            temTodosTipos = true;
            break;
        }
    }
    
    if (temTodosTipos) {
        cout << "✅ 🥇🥈🥉 Tríplice Coroa - País com ouro, prata e bronze" << endl;
    } else {
        cout << "🔒 🥇🥈🥉 Tríplice Coroa - Tenha um país com todos os tipos de medalha" << endl;
    }
}

// Implementações dos getters para estatísticas
int SistemaOlimpico::getTotalAtletas() const {
    return count_if(pessoas.begin(), pessoas.end(),
        [](const shared_ptr<Pessoa>& p) { return p->getTipo() == "Atleta"; });
}

int SistemaOlimpico::getTotalMedalhas() const {
    int total = 0;
    for (const auto& pais : paises) {
        total += pais->getTotalMedalhas();
    }
    return total;
}

int SistemaOlimpico::getTotalPaises() const {
    return paises.size();
}

string SistemaOlimpico::getPaisLider() const {
    if (paises.empty()) return "Nenhum";
    
    auto lider = *max_element(paises.begin(), paises.end(),
        [](const shared_ptr<Pais>& a, const shared_ptr<Pais>& b) {
            return a->getPontuacao() < b->getPontuacao();
        });
    
    return lider->getNome() + " (" + to_string(lider->getPontuacao()) + " pts)";
}

void SistemaOlimpico::relatorioTotalMedalhasPais() {
    ConsoleUtils::clearScreen();
    ConsoleUtils::showHeader("RELATÓRIO - TOTAL DE MEDALHAS POR PAÍS");
    
    for (const auto& pais : paises) {
        if (pais->getTotalMedalhas() > 0) {
            cout << pais->getNome() << ": " << pais->getTotalMedalhas() 
                 << " medalhas (" << pais->getMedalhasPorTipo(TipoMedalha::OURO) << "🥇, "
                 << pais->getMedalhasPorTipo(TipoMedalha::PRATA) << "🥈, "
                 << pais->getMedalhasPorTipo(TipoMedalha::BRONZE) << "🥉)" << endl;
        }
    }
}

void SistemaOlimpico::relatorioAtletasMaisMedalhas() {
    ConsoleUtils::clearScreen();
    ConsoleUtils::showHeader("RELATÓRIO - ATLETAS COM MAIS MEDALHAS");
    
    vector<shared_ptr<Atleta>> atletas;
    for (const auto& pessoa : pessoas) {
        if (pessoa->getTipo() == "Atleta") {
            atletas.push_back(dynamic_pointer_cast<Atleta>(pessoa));
        }
    }

    sort(atletas.begin(), atletas.end(),
        [](const shared_ptr<Atleta>& a, const shared_ptr<Atleta>& b) {
            return a->getMedalhas().size() > b->getMedalhas().size();
        });

    int posicao = 1;
    for (const auto& atleta : atletas) {
        if (atleta->getMedalhas().size() > 0) {
            cout << posicao++ << ". " << atleta->getNome() 
                 << " - " << atleta->getMedalhas().size() << " medalhas" << endl;
        }
    }
    
    if (posicao == 1) {
        ConsoleUtils::showInfo("Nenhum atleta com medalhas encontrado.");
    }
}

void SistemaOlimpico::relatorioAtletasMaisParticipacoes() {
    ConsoleUtils::clearScreen();
    ConsoleUtils::showHeader("RELATÓRIO - ATLETAS COM MAIS PARTICIPAÇÕES");
    
    vector<shared_ptr<Atleta>> atletas;
    for (const auto& pessoa : pessoas) {
        if (pessoa->getTipo() == "Atleta") {
            atletas.push_back(dynamic_pointer_cast<Atleta>(pessoa));
        }
    }

    sort(atletas.begin(), atletas.end(),
        [](const shared_ptr<Atleta>& a, const shared_ptr<Atleta>& b) {
            return a->getParticipacoes() > b->getParticipacoes();
        });

    int posicao = 1;
    for (const auto& atleta : atletas) {
        cout << posicao++ << ". " << atleta->getNome() 
             << " - " << atleta->getParticipacoes() << " participações" << endl;
    }
}

void SistemaOlimpico::relatorioModalidadesPopulares() {
    ConsoleUtils::clearScreen();
    ConsoleUtils::showHeader("RELATÓRIO - MODALIDADES MAIS POPULARES");
    
    map<string, int> contagemModalidades;
    for (const auto& pessoa : pessoas) {
        for (const auto& mod : pessoa->getModalidades()) {
            contagemModalidades[mod->getNome()]++;
        }
    }

    for (const auto& entry : contagemModalidades) {
        cout << entry.first << ": " << entry.second << " participantes" << endl;
    }
    
    if (contagemModalidades.empty()) {
        ConsoleUtils::showInfo("Nenhuma modalidade com participantes encontrada.");
    }
}

void SistemaOlimpico::salvarDados() {
    ConsoleUtils::showLoading("Salvando dados...", 2);

    // Salvar países
    ofstream arquivoPaises("paises.csv");
    for (const auto& pais : paises) {
        arquivoPaises << pais->getCodigo() << "," << pais->getNome() << endl;
    }
    arquivoPaises.close();

    // Salvar modalidades
    ofstream arquivoModalidades("modalidades.csv");
    for (const auto& mod : modalidades) {
        arquivoModalidades << mod->getCodigo() << "," << mod->getNome() << "," 
                          << static_cast<int>(mod->getEvento()) << endl;
    }
    arquivoModalidades.close();

    // Salvar pessoas (atletas e treinadores)
    ofstream arquivoPessoas("pessoas.csv");
    for (const auto& pessoa : pessoas) {
        arquivoPessoas << pessoa->getTipo() << ","
                      << pessoa->getNome() << ","
                      << pessoa->getGenero() << ","
                      << pessoa->getAnoNascimento() << ","
                      << pessoa->getPais()->getCodigo();
        
        if (pessoa->getTipo() == "Atleta") {
            auto atleta = dynamic_pointer_cast<Atleta>(pessoa);
            arquivoPessoas << "," << atleta->getParticipacoes();
        }
        arquivoPessoas << endl;
    }
    arquivoPessoas.close();

    // Salvar medalhas
    ofstream arquivoMedalhas("medalhas.csv");
    for (const auto& medalha : medalhas) {
        arquivoMedalhas << static_cast<int>(medalha->getTipo()) << ","
                       << medalha->getAno() << ","
                       << medalha->getModalidade()->getCodigo() << endl;
    }
    arquivoMedalhas.close();

    ConsoleUtils::showSuccess("Dados salvos com sucesso em paises.csv, modalidades.csv, pessoas.csv e medalhas.csv!");
}

// ============================================================================
// MÉTODOS JSON PARA A API WEB
// ============================================================================

std::string SistemaOlimpico::obterPaisesJSON() {
    std::stringstream json;
    json << "{\"paises\": [";
    
    bool primeiro = true;
    for (const auto& pais : paises) {
        if (!primeiro) json << ",";
        json << "{";
        json << "\"codigo\": \"" << pais->getCodigo() << "\",";
        json << "\"nome\": \"" << pais->getNome() << "\",";
        json << "\"ouro\": " << pais->getMedalhasPorTipo(TipoMedalha::OURO) << ",";
        json << "\"prata\": " << pais->getMedalhasPorTipo(TipoMedalha::PRATA) << ",";
        json << "\"bronze\": " << pais->getMedalhasPorTipo(TipoMedalha::BRONZE) << ",";
        json << "\"total\": " << pais->getTotalMedalhas() << ",";
        json << "\"pontuacao\": " << pais->getPontuacao();
        json << "}";
        primeiro = false;
    }
    
    json << "]}";
    return json.str();
}

std::string SistemaOlimpico::obterAtletasJSON() {
    std::stringstream json;
    json << "{\"atletas\": [";
    
    bool primeiro = true;
    for (const auto& pessoa : pessoas) {
        if (pessoa->getTipo() == "Atleta") {
            auto atleta = dynamic_pointer_cast<Atleta>(pessoa);
            if (!primeiro) json << ",";
            json << "{";
            json << "\"nome\": \"" << atleta->getNome() << "\",";
            json << "\"genero\": \"" << atleta->getGenero() << "\",";
            json << "\"anoNascimento\": " << atleta->getAnoNascimento() << ",";
            json << "\"pais\": \"" << atleta->getPais()->getNome() << "\",";
            json << "\"participacoes\": " << atleta->getParticipacoes() << ",";
            
            // Medalhas
            json << "\"totalMedalhas\": " << atleta->getMedalhas().size() << ",";
            json << "\"medalhas\": [";
            bool primeiraMedalha = true;
            for (const auto& medalha : atleta->getMedalhas()) {
                if (!primeiraMedalha) json << ",";
                json << "{";
                json << "\"tipo\": \"" << medalha->getTipoString() << "\",";
                json << "\"modalidade\": \"" << medalha->getModalidade()->getNome() << "\",";
                json << "\"ano\": " << medalha->getAno();
                json << "}";
                primeiraMedalha = false;
            }
            json << "],";
            
            // Modalidades
            json << "\"modalidades\": [";
            bool primeiraModalidade = true;
            for (const auto& modalidade : atleta->getModalidades()) {
                if (!primeiraModalidade) json << ",";
                json << "\"" << modalidade->getNome() << "\"";
                primeiraModalidade = false;
            }
            json << "]";
            
            json << "}";
            primeiro = false;
        }
    }
    
    json << "]}";
    return json.str();
}

std::string SistemaOlimpico::obterModalidadesJSON() {
    std::stringstream json;
    json << "{\"modalidades\": [";
    
    bool primeiro = true;
    for (const auto& modalidade : modalidades) {
        if (!primeiro) json << ",";
        json << "{";
        json << "\"codigo\": \"" << modalidade->getCodigo() << "\",";
        json << "\"nome\": \"" << modalidade->getNome() << "\",";
        json << "\"evento\": \"" << modalidade->getEventoString() << "\"";
        json << "}";
        primeiro = false;
    }
    
    json << "]}";
    return json.str();
}

std::string SistemaOlimpico::obterQuadroMedalhasJSON() {
    std::stringstream json;
    
    // Ordenar países por pontuação
    vector<shared_ptr<Pais>> paisesOrdenados = paises;
    sort(paisesOrdenados.begin(), paisesOrdenados.end(),
        [](const shared_ptr<Pais>& a, const shared_ptr<Pais>& b) {
            return a->getPontuacao() > b->getPontuacao();
        });

    json << "{\"ranking\": [";
    
    bool primeiro = true;
    int posicao = 1;
    for (const auto& pais : paisesOrdenados) {
        if (pais->getTotalMedalhas() > 0) {
            if (!primeiro) json << ",";
            json << "{";
            json << "\"posicao\": " << posicao++ << ",";
            json << "\"pais\": \"" << pais->getNome() << "\",";
            json << "\"codigo\": \"" << pais->getCodigo() << "\",";
            json << "\"ouro\": " << pais->getMedalhasPorTipo(TipoMedalha::OURO) << ",";
            json << "\"prata\": " << pais->getMedalhasPorTipo(TipoMedalha::PRATA) << ",";
            json << "\"bronze\": " << pais->getMedalhasPorTipo(TipoMedalha::BRONZE) << ",";
            json << "\"total\": " << pais->getTotalMedalhas() << ",";
            json << "\"pontuacao\": " << pais->getPontuacao();
            json << "}";
            primeiro = false;
        }
    }
    
    json << "]}";
    return json.str();
}

std::string SistemaOlimpico::obterEstatisticasJSON() {
    std::stringstream json;
    
    // Calcular estatísticas
    int totalAtletas = getTotalAtletas();
    int totalMedalhas = getTotalMedalhas();
    int totalPaises = getTotalPaises();
    int totalModalidades = modalidades.size();
    
    // Encontrar país líder
    string paisLider = "Nenhum";
    int pontuacaoLider = 0;
    for (const auto& pais : paises) {
        if (pais->getPontuacao() > pontuacaoLider) {
            pontuacaoLider = pais->getPontuacao();
            paisLider = pais->getNome();
        }
    }
    
    json << "{";
    json << "\"totalPaises\": " << totalPaises << ",";
    json << "\"totalAtletas\": " << totalAtletas << ",";
    json << "\"totalMedalhas\": " << totalMedalhas << ",";
    json << "\"totalModalidades\": " << totalModalidades << ",";
    json << "\"paisLider\": \"" << paisLider << "\",";
    json << "\"pontuacaoLider\": " << pontuacaoLider;
    json << "}";
    
    return json.str();
}

void SistemaOlimpico::carregarDados() {
    ConsoleUtils::showLoading("Carregando dados do sistema...", 2);
    
    // Carregar países
    ifstream arquivoPaises("paises.csv");
    if (arquivoPaises.is_open()) {
        string linha;
        while (getline(arquivoPaises, linha)) {
            stringstream ss(linha);
            string codigo, nome;
            getline(ss, codigo, ',');
            getline(ss, nome, ',');
            paises.push_back(make_shared<Pais>(codigo, nome));
        }
        arquivoPaises.close();
        ConsoleUtils::showSuccess("Países carregados com sucesso!");
    }

    // Carregar modalidades
    ifstream arquivoModalidades("modalidades.csv");
    if (arquivoModalidades.is_open()) {
        string linha;
        while (getline(arquivoModalidades, linha)) {
            stringstream ss(linha);
            string codigo, nome, eventoStr;
            getline(ss, codigo, ',');
            getline(ss, nome, ',');
            getline(ss, eventoStr, ',');
            Evento evento = static_cast<Evento>(stoi(eventoStr));
            modalidades.push_back(make_shared<Modalidade>(codigo, nome, evento));
        }
        arquivoModalidades.close();
        ConsoleUtils::showSuccess("Modalidades carregadas com sucesso!");
    }

    // Carregar pessoas
    ifstream arquivoPessoas("pessoas.csv");
    if (arquivoPessoas.is_open()) {
        string linha;
        while (getline(arquivoPessoas, linha)) {
            stringstream ss(linha);
            string tipo, nome, genero, anoStr, codigoPais, participacoesStr;
            
            getline(ss, tipo, ',');
            getline(ss, nome, ',');
            getline(ss, genero, ',');
            getline(ss, anoStr, ',');
            getline(ss, codigoPais, ',');
            
            auto pais = encontrarPais(codigoPais);
            if (pais) {
                if (tipo == "Atleta") {
                    getline(ss, participacoesStr, ',');
                    int participacoes = stoi(participacoesStr);
                    auto atleta = make_shared<Atleta>(nome, genero, stoi(anoStr), pais, participacoes);
                    pessoas.push_back(atleta);
                } else if (tipo == "Treinador") {
                    auto treinador = make_shared<Treinador>(nome, genero, stoi(anoStr), pais);
                    pessoas.push_back(treinador);
                }
            }
        }
        arquivoPessoas.close();
        ConsoleUtils::showSuccess("Pessoas carregadas com sucesso!");
    }

    // Carregar medalhas
    ifstream arquivoMedalhas("medalhas.csv");
    if (arquivoMedalhas.is_open()) {
        string linha;
        while (getline(arquivoMedalhas, linha)) {
            stringstream ss(linha);
            string tipoStr, anoStr, codigoModalidade;
            
            getline(ss, tipoStr, ',');
            getline(ss, anoStr, ',');
            getline(ss, codigoModalidade, ',');
            
            auto modalidade = encontrarModalidade(codigoModalidade);
            if (modalidade) {
                TipoMedalha tipo = static_cast<TipoMedalha>(stoi(tipoStr));
                medalhas.push_back(make_shared<Medalha>(tipo, modalidade, stoi(anoStr)));
            }
        }
        arquivoMedalhas.close();
        ConsoleUtils::showSuccess("Medalhas carregadas com sucesso!");
    }
    
}

// Métodos para cadastro via Web
std::string SistemaOlimpico::cadastrarPaisWeb(const std::string& dadosJson) {
    size_t posCodigo = dadosJson.find("\"codigo\":\"");
    size_t posNome = dadosJson.find("\"nome\":\"");
    
    if (posCodigo == std::string::npos || posNome == std::string::npos) {
        return "{\"success\": false, \"message\": \"Dados inválidos\"}";
    }
    
    // Extrair código
    posCodigo += 10; // Tamanho de "\"codigo\":\""
    size_t fimCodigo = dadosJson.find("\"", posCodigo);
    std::string codigo = dadosJson.substr(posCodigo, fimCodigo - posCodigo);
    
    // Extrair nome
    posNome += 7; // Tamanho de "\"nome\":\""
    size_t fimNome = dadosJson.find("\"", posNome);
    std::string nome = dadosJson.substr(posNome, fimNome - posNome);
    
    // Validar e cadastrar
    if (codigo.length() != 3) {
        return "{\"success\": false, \"message\": \"Código deve ter 3 letras\"}";
    }
    
    if (encontrarPais(codigo)) {
        return "{\"success\": false, \"message\": \"País já cadastrado\"}";
    }
    
    paises.push_back(std::make_shared<Pais>(codigo, nome));
    return "{\"success\": true, \"message\": \"País cadastrado com sucesso\"}";
}

std::string SistemaOlimpico::cadastrarAtletaWeb(const std::string& dadosJson) {    
    size_t posNome = dadosJson.find("\"nome\":\"");
    size_t posGenero = dadosJson.find("\"genero\":\"");
    size_t posAno = dadosJson.find("\"anoNascimento\":");
    size_t posPais = dadosJson.find("\"pais\":\"");
    size_t posParticipacoes = dadosJson.find("\"participacoes\":");
    
    if (posNome == std::string::npos || posGenero == std::string::npos || 
        posAno == std::string::npos || posPais == std::string::npos || 
        posParticipacoes == std::string::npos) {
        return "{\"success\": false, \"message\": \"Dados inválidos\"}";
    }
    
    // Extrair dados
    posNome += 8;
    size_t fimNome = dadosJson.find("\"", posNome);
    std::string nome = dadosJson.substr(posNome, fimNome - posNome);
    
    posGenero += 10;
    size_t fimGenero = dadosJson.find("\"", posGenero);
    std::string genero = dadosJson.substr(posGenero, fimGenero - posGenero);
    
    posAno += 15;
    size_t fimAno = dadosJson.find(",", posAno);
    if (fimAno == std::string::npos) fimAno = dadosJson.find("}", posAno);
    int anoNascimento = std::stoi(dadosJson.substr(posAno, fimAno - posAno));
    
    posPais += 8;
    size_t fimPais = dadosJson.find("\"", posPais);
    std::string codigoPais = dadosJson.substr(posPais, fimPais - posPais);
    
    posParticipacoes += 16;
    size_t fimParticipacoes = dadosJson.find("}", posParticipacoes);
    int participacoes = std::stoi(dadosJson.substr(posParticipacoes, fimParticipacoes - posParticipacoes));
    
    // Validar país
    auto pais = encontrarPais(codigoPais);
    if (!pais) {
        return "{\"success\": false, \"message\": \"País não encontrado\"}";
    }
    
    // Cadastrar atleta
    auto atleta = std::make_shared<Atleta>(nome, genero, anoNascimento, pais, participacoes);
    pessoas.push_back(atleta);
    
    return "{\"success\": true, \"message\": \"Atleta cadastrado com sucesso\"}";
}

std::string SistemaOlimpico::cadastrarModalidadeWeb(const std::string& dadosJson) {
    // Parse do JSON
    
    size_t posCodigo = dadosJson.find("\"codigo\":\"");
    size_t posNome = dadosJson.find("\"nome\":\"");
    size_t posEvento = dadosJson.find("\"evento\":");
    
    if (posCodigo == std::string::npos || posNome == std::string::npos || posEvento == std::string::npos) {
        return "{\"success\": false, \"message\": \"Dados inválidos\"}";
    }
    
    // Extrair dados
    posCodigo += 10;
    size_t fimCodigo = dadosJson.find("\"", posCodigo);
    std::string codigo = dadosJson.substr(posCodigo, fimCodigo - posCodigo);
    
    posNome += 7;
    size_t fimNome = dadosJson.find("\"", posNome);
    std::string nome = dadosJson.substr(posNome, fimNome - posNome);
    
    posEvento += 9;
    size_t fimEvento = dadosJson.find("}", posEvento);
    int eventoInt = std::stoi(dadosJson.substr(posEvento, fimEvento - posEvento));
    
    Evento evento;
    switch (eventoInt) {
        case 1: evento = Evento::OLIMPIADAS; break;
        case 2: evento = Evento::OLIMPIADAS_INVERNO; break;
        case 3: evento = Evento::PARALIMPIADAS; break;
        default: 
            return "{\"success\": false, \"message\": \"Evento inválido\"}";
    }
    
    // Cadastrar modalidade
    modalidades.push_back(std::make_shared<Modalidade>(codigo, nome, evento));
    
    return "{\"success\": true, \"message\": \"Modalidade cadastrada com sucesso\"}";
}