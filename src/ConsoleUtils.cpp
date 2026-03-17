#include "../include/ConsoleUtils.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <vector>      
#include <iomanip>     

using namespace std;

// Definições das cores ANSI
const string ConsoleUtils::RESET = "\033[0m";
const string ConsoleUtils::RED = "\033[31m";
const string ConsoleUtils::GREEN = "\033[32m";
const string ConsoleUtils::YELLOW = "\033[33m";
const string ConsoleUtils::BLUE = "\033[34m";
const string ConsoleUtils::MAGENTA = "\033[35m";
const string ConsoleUtils::CYAN = "\033[36m";
const string ConsoleUtils::WHITE = "\033[37m";
const string ConsoleUtils::BOLD = "\033[1m";
const string ConsoleUtils::UNDERLINE = "\033[4m";

void ConsoleUtils::clearScreen() {
    system("clear || cls");
}

void ConsoleUtils::showHeader(const string& title) {
    cout << BOLD << CYAN;
    cout << "╔══════════════════════════════════════════════════════════════╗" << endl;
    cout << "║" << string(58, ' ') << "║" << endl;
    cout << "║" << string(20, ' ') << title << string(20, ' ') << "║" << endl;
    cout << "║" << string(58, ' ') << "║" << endl;
    cout << "╚══════════════════════════════════════════════════════════════╝" << RESET << endl;
}

void ConsoleUtils::showSuccess(const string& message) {
    cout << GREEN << "✅ " << message << RESET << endl;
}

void ConsoleUtils::showError(const string& message) {
    cout << RED << "❌ " << message << RESET << endl;
}

void ConsoleUtils::showWarning(const string& message) {
    cout << YELLOW << "⚠️ " << message << RESET << endl;
}

void ConsoleUtils::showInfo(const string& message) {
    cout << BLUE << "ℹ️ " << message << RESET << endl;
}

void ConsoleUtils::showProgressBar(int progress, int total, int width) {
    float percentage = static_cast<float>(progress) / total;
    int filledWidth = static_cast<int>(percentage * width);
    
    cout << "[";
    for (int i = 0; i < width; ++i) {
        if (i < filledWidth) cout << "█";
        else cout << " ";
    }
    cout << "] " << int(percentage * 100.0) << "%\r";
    cout.flush();
}

void ConsoleUtils::printTableHeader(const vector<string>& headers) {
    cout << BOLD << CYAN;
    for (size_t i = 0; i < headers.size(); ++i) {
        cout << "┌─────────────────────────────";
    }
    cout << "┐" << endl;
    
    for (const auto& header : headers) {
        cout << "│ " << left << setw(25) << header;
    }
    cout << "│" << endl;
    
    for (size_t i = 0; i < headers.size(); ++i) {
        cout << "└─────────────────────────────";
    }
    cout << "┘" << RESET << endl;
}

void ConsoleUtils::printTableRow(const vector<string>& cells) {
    for (const auto& cell : cells) {
        cout << "│ " << left << setw(25) << cell;
    }
    cout << "│" << endl;
}

void ConsoleUtils::showLoading(const string& message, int duration) {
    cout << YELLOW << message << RESET << endl;
    for (int i = 0; i < duration * 10; ++i) {
        cout << "🔄 Carregando" << string(i % 4, '.') << "   \r";
        cout.flush();
        this_thread::sleep_for(chrono::milliseconds(100));
    }
    cout << endl;
}
