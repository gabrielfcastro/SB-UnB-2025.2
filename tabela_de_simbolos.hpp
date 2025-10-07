#ifndef TABELA_DE_SIMBOLOS_HPP_INCLUDED
#define TABELA_DE_SIMBOLOS_HPP_INCLUDED

#include <unordered_map>
#include <string>
#include <vector>

struct TabelaDeSimbolos
{
    unsigned int valor;
    bool definido;
    std::vector<unsigned int> pendencias;
};

extern std::unordered_map<std::string, TabelaDeSimbolos> tabela_de_simbolos;
void registrarUsoDeSimbolo(const std::string& simbolo, unsigned int endereco_do_operando);
bool definirSimbolo(const std::string& simbolo, unsigned int endereco_de_definicao);

#endif // TABELA_DE_SIMBOLOS_HPP_INCLUDED