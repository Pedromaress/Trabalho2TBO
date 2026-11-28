#ifndef KMP_H
#define KMP_H

#include <vector>
#include <string>

struct Posicao {
    int linha;
    int coluna;
};

void construir_tabela_falha(const std::string& padrao, std::vector<int>& falha);
std::vector<Posicao> buscar_kmp(const std::string& texto, const std::string& padrao);
std::vector<Posicao> buscar_kmp_coringa(const std::string& texto, const std::string& padrao);

#endif