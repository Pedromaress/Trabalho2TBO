#include "nuvem_palavras.h"
#include <fstream>
#include <cctype>
#include <algorithm>

static bool eh_letra(unsigned char c) {
    return std::isalpha(c) || c >= 128;
}

static unsigned char to_lower_utf8(unsigned char c) {
    if (c >= 'A' && c <= 'Z') return c + 32;
    return c;
}

static unsigned char to_lower_acento(unsigned char c1, unsigned char c2) {
    if (c1 == 0xC3 && c2 >= 0x80 && c2 <= 0x9E && c2 != 0x97) {
        return c2 + 0x20;
    }
    return c2;
}

std::string limpar_palavra(const std::string& palavra) {
    std::string limpa;
    for (size_t i = 0; i < palavra.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(palavra[i]);
        if (eh_letra(c)) {
            if (i + 1 < palavra.size() && c == 0xC3) {
                unsigned char c2 = static_cast<unsigned char>(palavra[i + 1]);
                limpa += static_cast<char>(c);
                limpa += static_cast<char>(to_lower_acento(c, c2));
                ++i;
            } else {
                limpa += static_cast<char>(to_lower_utf8(c));
            }
        }
    }
    return limpa;
}

void contar_palavras(const std::string& texto, std::unordered_map<std::string, int>& contagem) {
    std::string palavra_atual;
    for (size_t i = 0; i < texto.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(texto[i]);
        if (eh_letra(c)) {
            if (i + 1 < texto.size() && c == 0xC3) {
                unsigned char c2 = static_cast<unsigned char>(texto[i + 1]);
                palavra_atual += static_cast<char>(c);
                palavra_atual += static_cast<char>(to_lower_acento(c, c2));
                ++i;
            } else {
                palavra_atual += static_cast<char>(to_lower_utf8(c));
            }
        } else {
            if (!palavra_atual.empty()) {
                std::string limpa = limpar_palavra(palavra_atual);
                if (!limpa.empty()) {
                    ++contagem[limpa];
                }
                palavra_atual.clear();
            }
        }
    }
    if (!palavra_atual.empty()) {
        std::string limpa = limpar_palavra(palavra_atual);
        if (!limpa.empty()) {
            ++contagem[limpa];
        }
    }
}

static bool menor_que(const PalavraFreq& a, const PalavraFreq& b) {
    if (a.frequencia != b.frequencia) return a.frequencia > b.frequencia;
    return a.palavra < b.palavra;
}

static void trocar(PalavraFreq& a, PalavraFreq& b) {
    PalavraFreq temp = a;
    a = b;
    b = temp;
}

// Pivô no meio (median-of-three simplificado) evita o pior caso O(n²)
// quando o vetor já está quase ordenado. Desempate alfabético garante
// particionamento balanceado mesmo com muitas frequências iguais (ex.: 1).
int particionar(std::vector<PalavraFreq>& vetor, int inicio, int fim) {
    int meio = (inicio + fim) / 2;
    trocar(vetor[meio], vetor[fim]);
    PalavraFreq pivo = vetor[fim];
    int i = inicio - 1;

    for (int j = inicio; j < fim; ++j) {
        if (menor_que(vetor[j], pivo)) {
            ++i;
            trocar(vetor[i], vetor[j]);
        }
    }
    trocar(vetor[i + 1], vetor[fim]);
    return i + 1;
}

void quicksort(std::vector<PalavraFreq>& vetor, int inicio, int fim) {
    if (inicio < fim) {
        int pi = particionar(vetor, inicio, fim);
        quicksort(vetor, inicio, pi - 1);
        quicksort(vetor, pi + 1, fim);
    }
}

void gerar_html_nuvem(const std::vector<PalavraFreq>& palavras, const std::string& arquivo_saida, int max_palavras) {
    std::ofstream saida(arquivo_saida);
    if (!saida) return;

    if (palavras.empty()) return;

    int max_freq = palavras[0].frequencia;
    int limite = std::min(max_palavras, (int)palavras.size());
    int min_freq = palavras[limite - 1].frequencia;
    if (min_freq == max_freq) min_freq = max_freq - 1;

    saida << "<!DOCTYPE html>\n<html>\n<head>\n";
    saida << "<meta charset=\"UTF-8\">\n<title>Nuvem de Palavras</title>\n";
    saida << "<style>\n";
    saida << "body { font-family: Arial, sans-serif; text-align: center; padding: 50px; background: #f5f5f5; }\n";
    saida << ".nuvem { display: inline-block; line-height: 2.5; }\n";
    saida << "span { display: inline-block; margin: 5px; color: #333; }\n";
    saida << "</style>\n</head>\n<body>\n";
    saida << "<h1>Nuvem de Palavras</h1>\n<div class=\"nuvem\">\n";

    for (int i = 0; i < limite; ++i) {
        int freq = palavras[i].frequencia;
        int tamanho = 12 + (freq - min_freq) * 40 / (max_freq - min_freq + 1);
        if (tamanho < 12) tamanho = 12;
        if (tamanho > 72) tamanho = 72;
        saida << "<span style=\"font-size:" << tamanho << "px;\">" << palavras[i].palavra << "</span>\n";
    }

    saida << "</div>\n</body>\n</html>\n";
}