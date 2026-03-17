#include "../include/Modalidade.h"

Modalidade::Modalidade(std::string c, std::string n, Evento e) 
    : codigo(c), nome(n), evento(e) {}

std::string Modalidade::getCodigo() const { return codigo; }
std::string Modalidade::getNome() const { return nome; }
Evento Modalidade::getEvento() const { return evento; }

std::string Modalidade::getEventoString() const {
    switch(evento) {
        case Evento::OLIMPIADAS: return "Olimpíadas";
        case Evento::OLIMPIADAS_INVERNO: return "Olimpíadas de Inverno";
        case Evento::PARALIMPIADAS: return "Paralimpíadas";
        default: return "Desconhecido";
    }
}
