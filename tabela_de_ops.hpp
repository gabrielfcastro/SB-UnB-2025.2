#ifndef TABELA_DE_OPS_HPP_INCLUDED
#define TABELA_DE_OPS_HPP_INCLUDED

#include <unordered_map>
#include <iostream>
#include <optional>
#include <string>

struct Opcodes
{
    unsigned int opcode;
    unsigned int tamanho;
};

extern std::unordered_map<std::string, Opcodes> tabela_de_operacoes;
void inicializarTabelaDeOperacoes();
std::optional<Opcodes> buscarOperacao(const std::string& instrucao);

#endif //TABELA_DE_OPS_HPP_INCLUDED