#include "../include/Treinador.h"
#include "../include/Atleta.h"
#include "../include/Pais.h"       
#include "../include/Modalidade.h" 
#include <iostream>

Treinador::Treinador(std::string n, std::string g, int an, std::shared_ptr<Pais> p)
    : Pessoa(n, g, an, p) {}

void Treinador::adicionarAtleta(std::shared_ptr<Atleta> atleta) {
    atletas.push_back(atleta);
}

std::vector<std::shared_ptr<Atleta>> Treinador::getAtletas() const { return atletas; }

void Treinador::exibirDados() const {
    std::cout << "👨‍🏫 TREINADOR: " << nome << " (" << genero << ")" << std::endl;
    std::cout << "   📅 Nascimento: " << anoNascimento << std::endl;
    std::cout << "   🏁 País: " << pais->getNome() << std::endl;
    std::cout << "   👥 Atletas: " << atletas.size() << std::endl;
    if (!modalidades.empty()) {
        std::cout << "   🎯 Modalidades: ";
        for (const auto& mod : modalidades) {
            std::cout << mod->getNome() << " ";
        }
        std::cout << std::endl;
    }
}

std::string Treinador::getTipo() const { return "Treinador"; }
