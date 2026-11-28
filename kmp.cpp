#include "kmp.h"
#include <vector>
#include <string>

// A tabela falha[i] guarda o tamanho do maior prefixo próprio do padrão[0..i]
// que também é sufixo desse trecho. Serve para pular comparações desnecessárias.
void construir_tabela_falha(const std::string& padrao, std::vector<int>& falha) {
    int m = padrao.size();
    falha.assign(m, 0);
    int j = 0;

    for (int i = 1; i < m; ++i) {
        while (j > 0 && padrao[i] != padrao[j]) {
            j = falha[j - 1];
        }
        if (padrao[i] == padrao[j]) {
            ++j;
        }
        falha[i] = j;
    }
}

static std::vector<int> buscar_kmp_indices(const std::string& texto, const std::string& padrao) {
    std::vector<int> indices;
    int n = texto.size();
    int m = padrao.size();

    if (m == 0 || n < m) return indices;

    std::vector<int> falha;
    construir_tabela_falha(padrao, falha);

    int j = 0;
    for (int i = 0; i < n; ++i) {
        while (j > 0 && texto[i] != padrao[j]) {
            j = falha[j - 1];
        }
        if (texto[i] == padrao[j]) {
            ++j;
        }
        if (j == m) {
            indices.push_back(i - m + 1);
            j = falha[j - 1];
        }
    }
    return indices;
}

static std::vector<Posicao> indices_para_posicoes(const std::string& texto, const std::vector<int>& indices) {
    std::vector<Posicao> posicoes;
    if (indices.empty()) return posicoes;

    std::vector<int> linha_em(texto.size());
    std::vector<int> coluna_em(texto.size());
    int linha = 1, coluna = 1;

    for (size_t i = 0; i < texto.size(); ++i) {
        linha_em[i] = linha;
        coluna_em[i] = coluna;
        if (texto[i] == '\n') {
            ++linha;
            coluna = 1;
        } else {
            ++coluna;
        }
    }

    for (int idx : indices) {
        posicoes.push_back({linha_em[idx], coluna_em[idx]});
    }
    return posicoes;
}

std::vector<Posicao> buscar_kmp(const std::string& texto, const std::string& padrao) {
    std::vector<int> indices = buscar_kmp_indices(texto, padrao);
    return indices_para_posicoes(texto, indices);
}

// O coringa '*' quebra a tabela de falha, então o padrão é cortado nos '*'
// em sub-padrões fixos. Cada sub-padrão é buscado com KMP normal.
// Uma posição inicial só vale se todos os pedaços aparecem com o deslocamento certo.
std::vector<Posicao> buscar_kmp_coringa(const std::string& texto, const std::string& padrao) {
    std::vector<Posicao> resultados;
    int n = texto.size();
    int m = padrao.size();

    if (m == 0 || n < m) return resultados;

    std::vector<std::pair<int, std::string>> pedacos;
    int inicio = 0;
    for (int i = 0; i <= m; ++i) {
        if (i == m || padrao[i] == '*') {
            if (i > inicio) {
                pedacos.push_back({inicio, padrao.substr(inicio, i - inicio)});
            }
            inicio = i + 1;
        }
    }

    if (pedacos.empty()) {
        // Padrão só tem '*' (ex.: "*", "**", "***").
        // O padrão de tamanho m só cabe nos inícios 0 até n-m.
        std::vector<int> indices;
        for (int i = 0; i <= n - m; ++i) {
            indices.push_back(i);
        }
        return indices_para_posicoes(texto, indices);
    }

    std::vector<int> contagem(n, 0);

    for (const auto& pedaco : pedacos) {
        int desloc = pedaco.first;
        const std::string& sub = pedaco.second;
        std::vector<int> idx = buscar_kmp_indices(texto, sub);
        for (int pos : idx) {
            int inicio_padrao = pos - desloc;
            if (inicio_padrao >= 0 && inicio_padrao + m <= n) {
                ++contagem[inicio_padrao];
            }
        }
    }

    int total_pedacos = (int)pedacos.size();
    std::vector<int> indices_finais;
    for (int i = 0; i <= n - m; ++i) {
        if (contagem[i] == total_pedacos) {
            indices_finais.push_back(i);
        }
    }

    return indices_para_posicoes(texto, indices_finais);
}