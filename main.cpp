#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include "kmp.h"
#include "nuvem_palavras.h"
#include "mineracao.h"

std::string ler_arquivo(const std::string& caminho) {
    std::ifstream arquivo(caminho);
    if (!arquivo) return "";
    std::string conteudo((std::istreambuf_iterator<char>(arquivo)), std::istreambuf_iterator<char>());
    return conteudo;
}

void tarefa_kmp(const std::string& texto) {
    std::string padrao;
    std::cout << "Digite a palavra para buscar: ";
    std::cin >> padrao;

    std::vector<Posicao> resultados = buscar_kmp(texto, padrao);

    if (resultados.empty()) {
        std::cout << "Palavra nao encontrada.\n";
    } else {
        std::cout << "Encontrada em " << resultados.size() << " posicao(oes):\n";
        for (const auto& p : resultados) {
            std::cout << "  Linha " << p.linha << ", Coluna " << p.coluna << "\n";
        }
    }
}

void tarefa_coringa(const std::string& texto) {
    std::string padrao;
    std::cout << "Digite a palavra com * como coringa (ex: ca*a): ";
    std::cin >> padrao;

    std::vector<Posicao> resultados = buscar_kmp_coringa(texto, padrao);

    if (resultados.empty()) {
        std::cout << "Nenhuma ocorrencia encontrada.\n";
    } else {
        std::cout << "Encontrada em " << resultados.size() << " posicao(oes):\n";
        for (const auto& p : resultados) {
            std::cout << "  Linha " << p.linha << ", Coluna " << p.coluna << "\n";
        }
    }
}

void tarefa_nuvem(const std::string& texto) {
    std::unordered_map<std::string, int> contagem;
    contar_palavras(texto, contagem);

    std::vector<PalavraFreq> palavras;
    palavras.reserve(contagem.size());
    for (const auto& par : contagem) {
        palavras.push_back({par.first, par.second});
    }

    quicksort(palavras, 0, (int)palavras.size() - 1);

    std::cout << "Top 20 palavras mais frequentes:\n";
    for (int i = 0; i < 20 && i < (int)palavras.size(); ++i) {
        std::cout << "  " << palavras[i].palavra << " : " << palavras[i].frequencia << "\n";
    }

    gerar_html_nuvem(palavras, "nuvem.html",50);
    std::cout << "Arquivo nuvem.html gerado.\n";
}

void tarefa_mineracao(const std::string& texto) {
    std::vector<Ocorrencia> resultados = minerar_dados(texto);

    int count_email = 0, count_tel = 0, count_data = 0;

    if (resultados.empty()) {
        std::cout << "Nenhuma ocorrencia encontrada.\n";
    } else {
        std::cout << "Encontradas " << resultados.size() << " ocorrencia(s):\n";
        for (const auto& o : resultados) {
            std::cout << "  [" << o.tipo << "] " << o.valor
                      << "  (Linha " << o.pos.linha << ", Coluna " << o.pos.coluna << ")\n";
            if (o.tipo == "E-mail") ++count_email;
            else if (o.tipo == "Telefone") ++count_tel;
            else if (o.tipo == "Data") ++count_data;
        }
    }

    std::cout << "\nResumo:\n";
    std::cout << "  E-mails: " << count_email << "\n";
    std::cout << "  Telefones: " << count_tel << "\n";
    std::cout << "  Datas: " << count_data << "\n";
}
int main() {
    std::string arquivo;
    std::cout << "Digite o nome do arquivo .txt (ex: texto.txt): ";
    std::cin >> arquivo;

    std::string texto = ler_arquivo(arquivo);
    if (texto.empty()) {
        std::cout << "Erro ao ler arquivo ou arquivo vazio.\n";
        return 1;
    }

    int opcao;
    do {
        std::cout << "\n=== MENU ===\n";
        std::cout << "1. Busca KMP\n";
        std::cout << "2. Busca com Coringa (*)\n";
        std::cout << "3. Nuvem de Palavras\n";
        std::cout << "4. Mineracao de Dados\n";
        std::cout << "0. Sair\n";
        std::cout << "Escolha: ";
        std::cin >> opcao;

        switch (opcao) {
            case 1: tarefa_kmp(texto); break;
            case 2: tarefa_coringa(texto); break;
            case 3: tarefa_nuvem(texto); break;
            case 4: tarefa_mineracao(texto); break;
            case 0: std::cout << "Saindo...\n"; break;
            default: std::cout << "Opcao invalida.\n";
        }
    } while (opcao != 0);

    return 0;
}