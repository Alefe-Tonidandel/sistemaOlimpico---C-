#include "../include/Medalha.h"
#include "../include/Modalidade.h" 

Medalha::Medalha(TipoMedalha t, std::shared_ptr<Modalidade> m, int a) 
    : tipo(t), modalidade(m), ano(a) {}

TipoMedalha Medalha::getTipo() const { return tipo; }

std::string Medalha::getTipoString() const {
    switch(tipo) {
        case TipoMedalha::OURO: return "Ouro";
        case TipoMedalha::PRATA: return "Prata";
        case TipoMedalha::BRONZE: return "Bronze";
        default: return "Desconhecido";
    }
}

std::shared_ptr<Modalidade> Medalha::getModalidade() const { return modalidade; }

int Medalha::getAno() const { return ano; }
