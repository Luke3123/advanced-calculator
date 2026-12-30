#pragma once
#include <map>
#include <string>

using Texts = std::map<std::string, std::string>;

const Texts EN = {
    {"title", "Calculator - by Lucas Freitas da Cruz"},
    {"hint", "Type an expression or \"help\"."},
    {"help", "Operators: + - * / % ^ ( )\n"
             "ans      last result\n"
             "history  show the calculations\n"
             "lang     mudar para portugues\n"
             "exit     close"},
    {"nothing", "No calculations yet."},
    {"lang", "Language: English"},
    {"error", "Error: "},
    {"empty", "type something to calculate"},
    {"syntax", "I could not understand this expression"},
    {"parenthesis", "missing a closing parenthesis"},
    {"zero", "division by zero"},
    {"undefined", "the result is not a real number"},
    {"big", "the number is too big"},
    {"long", "too many nested levels"},
};

const Texts PT = {
    {"title", "Calculadora - por Lucas Freitas da Cruz"},
    {"hint", "Digite uma expressão ou \"help\"."},
    {"help", "Operadores: + - * / % ^ ( )\n"
             "ans      último resultado\n"
             "history  mostra os cálculos\n"
             "lang     switch to English\n"
             "exit     fecha"},
    {"nothing", "Nenhum cálculo ainda."},
    {"lang", "Idioma: Português"},
    {"error", "Erro: "},
    {"empty", "digite algo para calcular"},
    {"syntax", "não entendi essa expressão"},
    {"parenthesis", "faltou fechar um parêntese"},
    {"zero", "divisão por zero"},
    {"undefined", "o resultado não é um número real"},
    {"big", "o número é grande demais"},
    {"long", "níveis demais de parênteses"},
};
