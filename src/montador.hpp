#ifndef MONTADOR_HPP_INCLUDED
#define MONTADOR_HPP_INCLUDED

#include <string>
#include <vector>
#include <optional>
#include <unordered_map>
#include "../tabelas/tabela_de_simbolos.hpp"

struct ResultadoMontagem{
    std::vector<unsigned int> codigo_nao_corrigido;
    std::vector<unsigned int> codigo_final;
    std::unordered_map<std::string, TabelaDeSimbolos> tabela_de_simbolos;
};

std::optional<ResultadoMontagem> montar(const std::string& nome_arquivo);

#endif //MONTADOR_HPP_INCLUDED