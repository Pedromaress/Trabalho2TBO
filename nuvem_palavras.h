#ifndef NUVEM_PALAVRAS_H
#define NUVEM_PALAVRAS_H

#include <vector>
#include <string>
#include <unordered_map>

struct PalavraFreq {
    std::string palavra;
    int frequencia;
};

std::string limpar_palavra(const std::string& palavra);
void contar_palavras(const std::string& texto, std::unordered_map<std::string, int>& contagem);
void quicksort(std::vector<PalavraFreq>& vetor, int inicio, int fim);
int particionar(std::vector<PalavraFreq>& vetor, int inicio, int fim);
void gerar_html_nuvem(const std::vector<PalavraFreq>& palavras, const std::string& arquivo_saida, int max_palavras = 50);

#endif