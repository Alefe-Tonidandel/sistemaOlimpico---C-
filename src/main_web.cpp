#include "Server.h"
#include <iostream>

int main() {
    Server server;
    
    std::cout << "🚀 Iniciando Servidor Web Olímpico..." << std::endl;
    std::cout << "📱 Servidor rodando na porta 8080" << std::endl;
    std::cout << "🌐 Acesse: http://localhost:8080" << std::endl;
    
    if (!server.start()) {
        std::cerr << "❌ Falha ao iniciar o servidor" << std::endl;
        return -1;
    }
    
    server.run();
    return 0;
}
