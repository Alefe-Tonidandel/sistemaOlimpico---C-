#include "../include/Pais.h"
#include "../include/Medalha.h" 
#include <algorithm>

Pais::Pais(std::string c, std::string n) : codigo(c), nome(n) {}

std::string Pais::getCodigo() const { return codigo; }
std::string Pais::getNome() const { return nome; }

void Pais::adicionarMedalha(std::shared_ptr<Medalha> medalha) {
    medalhas.push_back(medalha);
}

int Pais::getTotalMedalhas() const {
    return medalhas.size();
}

int Pais::getMedalhasPorTipo(TipoMedalha tipo) const {
    return std::count_if(medalhas.begin(), medalhas.end(),
        [tipo](const std::shared_ptr<Medalha>& m) {
            return m->getTipo() == tipo;
        });
}

int Pais::getPontuacao() const {
    int pontos = 0;
    for (const auto& medalha : medalhas) {
        switch(medalha->getTipo()) {
            case TipoMedalha::OURO: pontos += 3; break;
            case TipoMedalha::PRATA: pontos += 2; break;
            case TipoMedalha::BRONZE: pontos += 1; break;
        }
    }
    return pontos;
}

std::vector<std::shared_ptr<Medalha>> Pais::getMedalhas() const { return medalhas; }
