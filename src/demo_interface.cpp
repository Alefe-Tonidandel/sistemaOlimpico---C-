#include "include/InterfaceManager.h"
#include <iostream>
#include <chrono>
#include <thread>

using namespace std;

int main() {
    InterfaceManager ui;
    
    // Demonstração dos temas
    vector<InterfaceManager::Theme> themes = {
        InterfaceManager::THEME_OLYMPIC,
        InterfaceManager::THEME_MODERN, 
        InterfaceManager::THEME_RETRO,
        InterfaceManager::THEME_FUTURISTIC
    };
    
    for (auto theme : themes) {
        ui.setTheme(theme);
        ui.showAnimatedHeader("SISTEMA OLÍMPICO - " + ui.getThemeName());
        
        // Cards de features
        cout << "🌟 FUNCIONALIDADES PRINCIPAIS:" << endl;
        ui.showFeatureCard("🏃", "Gestão de Atletas", "Cadastro completo de atletas e seus dados");
        ui.showFeatureCard("🏅", "Sistema de Medalhas", "Controle de medalhas por modalidade");
        ui.showFeatureCard("📊", "Dashboard Interativo", "Estatísticas em tempo real");
        ui.showFeatureCard("🎯", "Relatórios Avançados", "Análises detalhadas e gráficos");
        
        // Card de estatísticas
        vector<pair<string, string>> stats = {
            {"Países Cadastrados", "15"},
            {"Atletas Registrados", "127"}, 
            {"Modalidades", "8"},
            {"Medalhas Distribuídas", "45"},
            {"Próxima Olimpíada", "2024"}
        };
        ui.showStatsCard("ESTATÍSTICAS GLOBAIS", stats);
        
        // Navegação
        vector<string> menuOptions = {
            "📝 Cadastrar Novo Atleta",
            "🏆 Visualizar Quadro de Medalhas", 
            "📈 Gerar Relatórios",
            "⚙️  Configurações do Sistema",
            "🚪 Sair"
        };
        ui.showNavigation(menuOptions, 1);
        
        // Barra de progresso
        cout << "🔄 INICIALIZANDO SISTEMA:" << endl;
        for (int i = 0; i <= 100; i += 10) {
            ui.showProgress("Carregando módulos olímpicos...", i / 100.0f);
            this_thread::sleep_for(chrono::milliseconds(100));
        }
        cout << endl;
        
        ui.pause();
    }
    
    // Celebração final
    ui.showCelebration();
    ui.showConfetti();
    
    cout << "🎉 Demonstração concluída! O sistema está pronto para uso." << endl;
    
    return 0;
}
