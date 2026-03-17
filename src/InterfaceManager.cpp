#include "../include/InterfaceManager.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <iomanip>
#include <cmath>
#include <cstdlib>

using namespace std;

InterfaceManager::InterfaceManager() : currentTheme(THEME_OLYMPIC), terminalWidth(80) {
    initializeThemes();
}

void InterfaceManager::initializeThemes() {
    // Tema Olímpico (cores das argolas olímpicas)
    olympicTheme = {
        "\033[34m",  // Azul
        "\033[32m",  // Verde  
        "\033[31m",  // Vermelho
        "\033[47m",  // Fundo branco
        "\033[30m",  // Texto preto
        "\033[32m",  // Sucesso verde
        "\033[33m",  // Aviso amarelo
        "\033[31m"   // Erro vermelho
    };

    // Tema Moderno
    modernTheme = {
        "\033[38;5;39m",  // Azul moderno
        "\033[38;5;46m",  // Verde moderno
        "\033[38;5;196m", // Vermelho vibrante
        "\033[48;5;234m", // Fundo escuro
        "\033[38;5;255m", // Texto branco
        "\033[38;5;46m",  // Sucesso
        "\033[38;5;226m", // Aviso
        "\033[38;5;196m"  // Erro
    };

    // Tema Retro
    retroTheme = {
        "\033[35m",  // Magenta
        "\033[36m",  // Ciano  
        "\033[33m",  // Amarelo
        "\033[40m",  // Fundo preto
        "\033[37m",  // Texto branco
        "\033[32m",  // Sucesso
        "\033[33m",  // Aviso
        "\033[31m"   // Erro
    };

    // Tema Futurístico
    futuristicTheme = {
        "\033[38;5;81m",   // Azul ciano
        "\033[38;5;207m",  // Rosa
        "\033[38;5;227m",  // Amarelo neon
        "\033[48;5;17m",   // Fundo azul escuro
        "\033[38;5;255m",  // Texto branco
        "\033[38;5;46m",   // Sucesso
        "\033[38;5;226m",  // Aviso
        "\033[38;5;196m"   // Erro
    };
}

InterfaceManager::ThemeColors InterfaceManager::getCurrentThemeColors() {
    switch(currentTheme) {
        case THEME_OLYMPIC: return olympicTheme;
        case THEME_MODERN: return modernTheme;
        case THEME_RETRO: return retroTheme;
        case THEME_FUTURISTIC: return futuristicTheme;
        default: return olympicTheme;
    }
}

void InterfaceManager::setTheme(Theme theme) {
    currentTheme = theme;
}

void InterfaceManager::cycleTheme() {
    currentTheme = static_cast<Theme>((currentTheme + 1) % 4);
}

string InterfaceManager::getThemeName() const {
    switch(currentTheme) {
        case THEME_OLYMPIC: return "OLÍMPICO";
        case THEME_MODERN: return "MODERNO";
        case THEME_RETRO: return "RETRO";
        case THEME_FUTURISTIC: return "FUTURÍSTICO";
        default: return "DESCONHECIDO";
    }
}

void InterfaceManager::clearScreen() {
    system("clear || cls");
}

void InterfaceManager::pause() {
    cout << "\nPressione Enter para continuar...";
    cin.ignore();
    cin.get();
}

int InterfaceManager::getTerminalWidth() {
    return terminalWidth;
}

void InterfaceManager::centerText(const string& text) {
    int spaces = (terminalWidth - text.length()) / 2;
    if (spaces > 0) cout << string(spaces, ' ');
    cout << text << endl;
}

void InterfaceManager::drawHorizontalLine(char character) {
    cout << string(terminalWidth, character) << endl;
}

void InterfaceManager::showAnimatedHeader(const string& title) {
    auto colors = getCurrentThemeColors();
    
    clearScreen();
    
    // Usar caracteres ASCII simples para evitar problemas
    string headerLine = "+" + string(terminalWidth - 2, '=') + "+";
    string emptyLine = "|" + string(terminalWidth - 2, ' ') + "|";
    
    // Linha superior animada
    for (int i = 0; i < terminalWidth; i += 2) {
        cout << colors.primary << headerLine.substr(0, i) << "\r" << flush;
        this_thread::sleep_for(chrono::milliseconds(20));
    }
    cout << colors.primary << headerLine << colors.text << endl;
    
    // Linhas vazias
    cout << colors.primary << emptyLine << colors.text << endl;
    
    // Título centralizado com efeito typewriter
    string centeredTitle = "|" + string((terminalWidth - title.length() - 2) / 2, ' ') + 
                          title + 
                          string((terminalWidth - title.length() - 2) / 2, ' ') + "|";
    
    typewriterEffect(colors.accent + centeredTitle + colors.text);
    
    // Linhas vazias
    cout << colors.primary << emptyLine << colors.text << endl;
    
    // Linha inferior
    cout << colors.primary << "+" + string(terminalWidth - 2, '=') + "+" << colors.text << endl << endl;
}

void InterfaceManager::showCard(const string& title, const vector<string>& content) {
    auto colors = getCurrentThemeColors();
    
    // Usar caracteres ASCII simples
    string border = colors.primary + "+" + string(terminalWidth - 2, '-') + "+" + colors.text;
    string emptyLine = colors.primary + "|" + colors.text + string(terminalWidth - 2, ' ') + colors.primary + "|" + colors.text;
    string bottomBorder = colors.primary + "+" + string(terminalWidth - 2, '-') + "+" + colors.text;
    
    cout << border << endl;
    cout << emptyLine << endl;
    
    // Título centralizado
    string titleLine = colors.primary + "|" + colors.accent + " " + title + 
                      string(terminalWidth - title.length() - 3, ' ') + colors.primary + "|" + colors.text;
    cout << titleLine << endl;
    cout << emptyLine << endl;
    
    // Conteúdo
    for (const auto& line : content) {
        string contentLine = colors.primary + "|" + colors.text + " " + line + 
                           string(terminalWidth - line.length() - 3, ' ') + colors.primary + "|" + colors.text;
        cout << contentLine << endl;
    }
    
    cout << emptyLine << endl;
    cout << bottomBorder << endl << endl;
}

void InterfaceManager::showFeatureCard(const string& icon, const string& title, const string& description) {
    auto colors = getCurrentThemeColors();
    
    string card = colors.primary + "+-------+" + colors.text + "\n" +
                  colors.primary + "| " + colors.accent + icon + colors.primary + "     |" + colors.text + "\n" +
                  colors.primary + "+-------+" + colors.text + "\n" +
                  colors.accent + " " + title + colors.text + "\n" +
                  colors.text + " " + description + "\n\n";
    
    cout << card;
}

void InterfaceManager::showStatsCard(const string& title, const vector<pair<string, string>>& stats) {
    auto colors = getCurrentThemeColors();
    
    cout << colors.primary << "=== " << colors.accent << title << colors.primary << " ===" << colors.text << endl;
    cout << colors.primary << "+----------------------------+" << colors.text << endl;
    
    for (const auto& stat : stats) {
        string statLine = colors.primary + "| " + colors.text + stat.first + ": " + 
                         colors.accent + stat.second + 
                         string(25 - stat.first.length() - stat.second.length(), ' ') + 
                         colors.primary + "|" + colors.text;
        cout << statLine << endl;
    }
    
    cout << colors.primary << "+----------------------------+" << colors.text << endl << endl;
}

void InterfaceManager::showNavigation(const vector<string>& options, int selected) {
    auto colors = getCurrentThemeColors();
    
    cout << colors.primary << "🛣️  NAVEGAÇÃO:" << colors.text << endl;
    
    for (size_t i = 0; i < options.size(); ++i) {
        if (i == static_cast<size_t>(selected)) {
            cout << colors.accent << " > " << options[i] << colors.text << endl;
        } else {
            cout << "   " << options[i] << endl;
        }
    }
    cout << endl;
}

void InterfaceManager::showProgress(const string& message, float percentage) {
    auto colors = getCurrentThemeColors();
    
    int barWidth = 30;
    int pos = barWidth * percentage;
    
    cout << colors.text << message << endl;
    cout << colors.primary << "[";
    for (int i = 0; i < barWidth; ++i) {
        if (i < pos) cout << colors.accent << "=";
        else if (i == pos) cout << colors.primary << ">";
        else cout << " ";
    }
    cout << colors.primary << "] " << int(percentage * 100.0) << "%" << colors.text << "\r";
    cout.flush();
    
    if (percentage >= 1.0) cout << endl;
}

void InterfaceManager::showCelebration() {
    auto colors = getCurrentThemeColors();
    
    vector<string> fireworks = {"🎆", "🎇", "✨", "🎉", "🥳", "🏆"};
    
    for (int i = 0; i < 3; ++i) {
        clearScreen();
        for (int j = 0; j < 10; ++j) {
            cout << fireworks[rand() % fireworks.size()] << " ";
        }
        cout << colors.accent << "\n    PARABÉNS! 🎊" << colors.text << endl;
        for (int j = 0; j < 10; ++j) {
            cout << fireworks[rand() % fireworks.size()] << " ";
        }
        cout << endl;
        this_thread::sleep_for(chrono::milliseconds(300));
    }
}

void InterfaceManager::showConfetti() {
    auto colors = getCurrentThemeColors();
    vector<string> confetti = {"🎊", "🎉", "✨", "🌟", "💫"};
    
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < terminalWidth / 2; ++j) {
            cout << confetti[rand() % confetti.size()] << " ";
        }
        cout << endl;
        this_thread::sleep_for(chrono::milliseconds(200));
    }
}

void InterfaceManager::typewriterEffect(const string& text, int delayMs) {
    for (char c : text) {
        cout << c << flush;
        this_thread::sleep_for(chrono::milliseconds(delayMs));
    }
    cout << endl;
}

void InterfaceManager::slideIn(const string& text) {
    for (size_t i = 0; i <= text.length(); ++i) {
        clearScreen();
        cout << text.substr(0, i) << flush;
        this_thread::sleep_for(chrono::milliseconds(50));
    }
    cout << endl;
}

void InterfaceManager::bounceText(const string& text) {
    vector<string> bounceFrames = {
        "  ___  \n /   \\ \n|     |\n \\___/ ",
        " /___\\ \n|     |\n|     |\n \\___/ ",
        "  ___  \n /   \\ \n|     |\n \\___/ "
    };
    
    for (int i = 0; i < 3; ++i) {
        clearScreen();
        cout << bounceFrames[i % bounceFrames.size()] << endl;
        cout << text << endl;
        this_thread::sleep_for(chrono::milliseconds(300));
    }
}
