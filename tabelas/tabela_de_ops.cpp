#include <cctype>
#include <algorithm>
#include "tabela_de_ops.hpp"

std::unordered_map<std::string, Opcodes> tabela_de_operacoes;

void inicializarTabelaDeOperacoes(){

    tabela_de_operacoes["ADD"]      = {1,2};
    tabela_de_operacoes["SUB"]      = {2,2};
    tabela_de_operacoes["MULT"]     = {3,2};
    tabela_de_operacoes["DIV"]      = {4,2};
    tabela_de_operacoes["JMP"]      = {5,2};
    tabela_de_operacoes["JMPN"]     = {6,2};
    tabela_de_operacoes["JMPP"]     = {7,2};
    tabela_de_operacoes["JMPZ"]     = {8,2};
    tabela_de_operacoes["COPY"]     = {9,3};
    tabela_de_operacoes["LOAD"]     = {10,2};
    tabela_de_operacoes["STORE"]    = {11,2};
    tabela_de_operacoes["INPUT"]    = {12,2};
    tabela_de_operacoes["OUTPUT"]   = {13,2};

    tabela_de_operacoes["STOP"]     = {14,1};

    tabela_de_operacoes["SPACE"]    = {15,1};
    tabela_de_operacoes["CONST"]    = {16,1};
}

std::optional<Opcodes> buscarOperacao(const std::string& instrucao){
    std::string instrucao_upper = instrucao;
    std::transform(instrucao_upper.begin(), instrucao_upper.end(), instrucao_upper.begin(), [](unsigned char c){return std::toupper(c);});
    auto it = tabela_de_operacoes.find(instrucao_upper);
    if (it != tabela_de_operacoes.end()) {
        return it->second;
    }
    return std::nullopt;
}