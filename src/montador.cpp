#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include "montador.hpp"
#include "../tabelas/tabela_de_ops.hpp"
#include "../tabelas/tabela_de_simbolos.hpp"

void paraMaiusculas(std::string &texto) {
    std::transform(texto.begin(), texto.end(), texto.begin(),
                   [](unsigned char c){ return std::toupper(c); });
}

std::optional<ResultadoMontagem> montar(const std::string& nome_arquivo) {
    ResultadoMontagem resultado;
    std::vector<unsigned int> codigo_final_local;
    unsigned int contador_posicao = 0;

    tabela_de_simbolos.clear();

    std::ifstream arquivo_entrada(nome_arquivo);
    if (!arquivo_entrada.is_open()) {
        std::cerr << "ERRO: Nao foi possivel abrir o arquivo '" << nome_arquivo << "'" << std::endl;
        return std::nullopt;
    }

    std::cout << "--- Iniciando Montagem do arquivo " << nome_arquivo << " ---" << std::endl;

    std::string linha;
    while (std::getline(arquivo_entrada, linha)) {
        if (linha.empty() || linha[0] == ';') {
            continue;
        }

        std::stringstream stream_linha(linha);
        std::string token;
        stream_linha >> token;
        if (token.empty()) continue;

        std::string rotulo;
        std::string operacao_str;

        if (token.back() == ':') {
            rotulo = token.substr(0, token.length() - 1);
            paraMaiusculas(rotulo);
            definirSimbolo(rotulo, contador_posicao);
            stream_linha >> operacao_str;
        }
        else {
            operacao_str = token;
        }

        if (operacao_str.empty()) continue;

        auto resultado_busca = buscarOperacao(operacao_str);
        if (resultado_busca) {
            Opcodes info_op = *resultado_busca;

            if (info_op.opcode == 15) {
                std::string arg_space_str = "1";
                stream_linha >> arg_space_str;
                int num_spaces = std::stoi(arg_space_str);
                for (int i = 0; i < num_spaces; ++i) {
                    codigo_final_local.push_back(0);
                }
                contador_posicao += num_spaces;
            }
            else if (info_op.opcode == 16) {
                std::string valor_const_str;
                stream_linha >> valor_const_str;
                codigo_final_local.push_back(std::stoul(valor_const_str));
                contador_posicao += 1;
            }
            else {
                codigo_final_local.push_back(info_op.opcode);
                for (unsigned int i = 0; i < info_op.tamanho - 1; ++i) {
                    std::string operando;
                    stream_linha >> operando;
                    if (operando.empty()) {
                        std::cerr << "ERRO SINTATICO: Faltando operando para a instrucao " << operacao_str << std::endl;
                        break;
                    }
                    if (operando.back() == ',') {
                        operando.pop_back();
                    }
                    paraMaiusculas(operando);
                    registrarUsoDeSimbolo(operando, contador_posicao + 1 + i);
                    codigo_final_local.push_back(0);
                }
                contador_posicao += info_op.tamanho;
            }
        }
        else {
            paraMaiusculas(operacao_str);
            std::cerr << "ERRO SINTATICO: Operacao '" << operacao_str << "' nao reconhecida." << std::endl;
        }
    }

    arquivo_entrada.close();

    resultado.codigo_nao_corrigido = codigo_final_local;
    resultado.tabela_de_simbolos = tabela_de_simbolos;

    bool encontrou_erro = false;
    for (auto& par : tabela_de_simbolos) {
        TabelaDeSimbolos& info = par.second;
        if (info.definido) {
            for (unsigned int endereco_pendente : info.pendencias) {
                if (endereco_pendente < codigo_final_local.size()) {
                    codigo_final_local[endereco_pendente] = info.valor;
                }
            }
            info.pendencias.clear();
        }
        else {
            std::cerr << "ERRO SEMANTICO: Simbolo '" << par.first << "' foi usado mas nunca definido." << std::endl;
            encontrou_erro = true;
        }
    }

    if (encontrou_erro) {
        std::cout << "\n--- Montagem Falhou ---" << std::endl;
        return std::nullopt;
    }

    resultado.codigo_final = codigo_final_local;

    return resultado;
}