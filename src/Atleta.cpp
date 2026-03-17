#include "../include/Atleta.h"
#include <iostream>

Atleta::Atleta(std::string n, std::string g, int an, std::shared_ptr<Pais> p, int part)
    : Pessoa(n, g, an, p), participacoes(part) {}

int Atleta::getParticipacoes() const { return participacoes; }
void Atleta::setParticipacoes(int p) { participacoes = p; }

void Atleta::adicionarMedalha(std::shared_ptr<Medalha> medalha) {
    medalhas.push_back(medalha);
    // Atualiza também o país
    pais->adicionarMedalha(medalha);
}

std::vector<std::shared_ptr<Medalha>> Atleta::getMedalhas() const { return medalhas; }

void Atleta::exibirDados() const {
    std::cout << "🏅 ATLETA: " << nome << " (" << genero << ")" << std::endl;
    std::cout << "   📅 Nascimento: " << anoNascimento << std::endl;
    std::cout << "   🏁 País: " << pais->getNome() << std::endl;
    std::cout << "   🏆 Participações: " << participacoes << std::endl;
    std::cout << "   💰 Medalhas: " << medalhas.size() << std::endl;
    if (!modalidades.empty()) {
        std::cout << "   🎯 Modalidades: ";
        for (const auto& mod : modalidades) {
            std::cout << mod->getNome() << " ";
        }
        std::cout << std::endl;
    }
}

std::string Atleta::getTipo() const { return "Atleta"; }
