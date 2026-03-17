#include "../include/Pessoa.h"
#include "../include/Pais.h"
#include "../include/Modalidade.h"

Pessoa::Pessoa(std::string n, std::string g, int an, std::shared_ptr<Pais> p)
    : nome(n), genero(g), anoNascimento(an), pais(p) {}

std::string Pessoa::getNome() const { return nome; }
std::string Pessoa::getGenero() const { return genero; }
int Pessoa::getAnoNascimento() const { return anoNascimento; }
std::shared_ptr<Pais> Pessoa::getPais() const { return pais; }

void Pessoa::adicionarModalidade(std::shared_ptr<Modalidade> modalidade) {
    modalidades.push_back(modalidade);
}

std::vector<std::shared_ptr<Modalidade>> Pessoa::getModalidades() const { return modalidades; }
