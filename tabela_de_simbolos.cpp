#include "tabela_de_simbolos.hpp"
#include <iostream>
#include <vector>

std::unordered_map<std::string, TabelaDeSimbolos> tabela_de_simbolos;
extern std::vector<unsigned int> codigo_final;

void registrarUsoDeSimbolo(const std::string& simbolo, unsigned int endereco_do_operando) {
    auto it = tabela_de_simbolos.find(simbolo);

    if (it != tabela_de_simbolos.end()) {
        it->second.pendencias.push_back(endereco_do_operando);
    }
    else {
        TabelaDeSimbolos novo_simbolo;
        novo_simbolo.definido = false;
        novo_simbolo.valor = 0;
        novo_simbolo.pendencias.push_back(endereco_do_operando);
        tabela_de_simbolos[simbolo] = novo_simbolo;
    }
}

bool definirSimbolo(const std::string& simbolo, unsigned int endereco_de_definicao) {
    auto it = tabela_de_simbolos.find(simbolo);

    if (it != tabela_de_simbolos.end()) {
        if (it->second.definido) {
            return false;
        }
        it->second.valor = endereco_de_definicao;
        it->second.definido = true;
        for (unsigned int endereco_pendente : it->second.pendencias) {
            if (endereco_pendente < codigo_final.size()) {
                codigo_final[endereco_pendente] = endereco_de_definicao;
            }
        }
        it->second.pendencias.clear();
    }
    else {
        TabelaDeSimbolos novo_simbolo;
        novo_simbolo.definido = true;
        novo_simbolo.valor = endereco_de_definicao;

        tabela_de_simbolos[simbolo] = novo_simbolo;
    }
    return true;
}