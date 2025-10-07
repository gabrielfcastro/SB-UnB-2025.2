#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include "tabela_de_ops.hpp"
#include "tabela_de_simbolos.hpp"

std::vector<unsigned int> codigo_final;

int main() {
    inicializarTabelaDeOperacoes();
    std::string nome_arquivo = "testes/teste_simples.asm";

    std::ifstream arquivo_entrada(nome_arquivo);
    std::string linha;
    unsigned int contador_posicao = 0;

    if (!arquivo_entrada.is_open()) {
        std::cerr << "ERRO: Nao foi possivel abrir o arquivo '" << nome_arquivo << "'" << std::endl;
        return 1;
    }

    std::cout << "--- Iniciando Montagem do arquivo " << nome_arquivo << " ---" << std::endl;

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
            definirSimbolo(rotulo, contador_posicao);
            stream_linha >> operacao_str;
        } else {
            operacao_str = token;
        }

        if (operacao_str.empty()) continue;

        auto resultado_busca = buscarOperacao(operacao_str);

        if (resultado_busca) {
            Opcodes info_op = *resultado_busca;

            if (info_op.opcode == 15) { // SPACE
                codigo_final.push_back(0);
                contador_posicao += 1;
            }
            else if (info_op.opcode == 16) { // CONST
                std::string valor_const_str;
                stream_linha >> valor_const_str;
                codigo_final.push_back(std::stoul(valor_const_str));
                contador_posicao += 1;
            }
            else { // Instruções de Máquina
                codigo_final.push_back(info_op.opcode);

                // CORREÇÃO DO WARNING: 'int i' para 'unsigned int i'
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

                    registrarUsoDeSimbolo(operando, contador_posicao + 1 + i);
                    codigo_final.push_back(0);
                }
                contador_posicao += info_op.tamanho;
            }
        } else {
            std::cerr << "ERRO SINTATICO: Operacao '" << operacao_str << "' nao reconhecida." << std::endl;
        }
    }

    arquivo_entrada.close();

    bool encontrou_erro = false;
    for (auto& par : tabela_de_simbolos) {
        const std::string& simbolo = par.first;
        TabelaDeSimbolos& info = par.second;

        if (info.definido) {
            for (unsigned int endereco_pendente : info.pendencias) {
                if (endereco_pendente < codigo_final.size()) {
                    codigo_final[endereco_pendente] = info.valor;
                }
            }
            info.pendencias.clear();
        } else {
            std::cerr << "ERRO SEMANTICO: Simbolo '" << simbolo << "' foi usado mas nunca definido." << std::endl;
            encontrou_erro = true;
        }
    }

    if (encontrou_erro) {
        std::cout << "\n--- Montagem Falhou ---" << std::endl;
        return 1;
    }

    std::cout << "\n--- Montagem Finalizada ---" << std::endl;
    std::cout << "Conteudo final do codigo objeto: ";
    for (unsigned int val : codigo_final) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
    return 0;
}