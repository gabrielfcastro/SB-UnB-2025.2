#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include "src/montador.hpp"
#include "tabelas/tabela_de_ops.hpp"
#include "tabelas/tabela_de_simbolos.hpp"

void gerarArquivosDeSaida(const std::string& base_nome, const ResultadoMontagem& resultado) {
    std::ofstream arquivo_o2(base_nome + ".o2");
    if (arquivo_o2.is_open()) {
        for (size_t i = 0; i < resultado.codigo_final.size(); ++i) {
            arquivo_o2 << resultado.codigo_final[i] << (i == resultado.codigo_final.size() - 1 ? "" : " ");
        }
        arquivo_o2.close();
        std::cout << "Arquivo '" << base_nome << ".o2' gerado com sucesso." << std::endl;
    }

    std::ofstream arquivo_o1(base_nome + ".o1");
    if (arquivo_o1.is_open()) {
        for (size_t i = 0; i < resultado.codigo_nao_corrigido.size(); ++i) {
            arquivo_o1 << resultado.codigo_nao_corrigido[i] << (i == resultado.codigo_nao_corrigido.size() - 1 ? "" : " ");
        }
        arquivo_o1 << "\n\n";
        arquivo_o1 << "LISTA DE PENDENCIAS:\n";
        for (const auto& par : resultado.tabela_de_simbolos) {
            if (!par.second.pendencias.empty()) {
                arquivo_o1 << par.first << ": ";
                for (unsigned int pendencia : par.second.pendencias) {
                    arquivo_o1 << pendencia << " ";
                }
                arquivo_o1 << "\n";
            }
        }
        arquivo_o1.close();
        std::cout << "Arquivo '" << base_nome << ".o1' gerado com sucesso." << std::endl;
    }
}

int main() {
    inicializarTabelaDeOperacoes();
    std::string nome_arquivo_asm = "testes/area_do_triangulo.asm";
    auto resultado_opt = montar(nome_arquivo_asm);
    if (resultado_opt) {
        ResultadoMontagem resultado = *resultado_opt;
        std::cout << "\n--- Montagem Finalizada com Sucesso ---" << std::endl;
        std::string base_nome = nome_arquivo_asm.substr(0, nome_arquivo_asm.find_last_of("."));
        base_nome = base_nome.substr(base_nome.find_last_of("/") + 1);
        gerarArquivosDeSaida(base_nome, resultado);
        return 0;
    }
    else {
        return 1;
    }
}