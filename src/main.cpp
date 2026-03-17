#include "../include/SistemaOlimpico.h"
#include <iostream>

int main() {
    SistemaOlimpico sistema;
    
    std::cout << "🏆 BEM-VINDO AO SISTEMA DE GESTÃO OLÍMPICA! 🏆" << std::endl;
    std::cout << "Carregando dados..." << std::endl;
    
    sistema.carregarDados();
    sistema.mostrarMenu();
    
    return 0;
}
