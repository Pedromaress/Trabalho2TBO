#include "mineracao.h"

static bool eh_digito(unsigned char c) {
    return c >= '0' && c <= '9';
}

static bool eh_letra(unsigned char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

static bool eh_alnum_ou_ponto_hifen(unsigned char c) {
    return eh_letra(c) || eh_digito(c) || c == '.' || c == '-' || c == '_';
}

static void preencher_posicoes(const std::string& texto, std::vector<int>& linha_em, std::vector<int>& coluna_em) {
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
}

static bool validar_data(int dia, int mes, int ano) {
    if (mes < 1 || mes > 12) return false;
    if (dia < 1 || dia > 31) return false;
    if (mes == 2) {
        bool bissexto = (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
        if (dia > (bissexto ? 29 : 28)) return false;
    } else if (mes == 4 || mes == 6 || mes == 9 || mes == 11) {
        if (dia > 30) return false;
    }
    return true;
}

// E-mail: parte local (letras/digitos/._-), @, dominio com pelo menos um ponto.
// Pontos no fim da frase nao contam (ex.: "joao@empresa.com.").
static bool tentar_email(const std::string& texto, size_t i, std::string& valor, size_t& fim) {
    size_t inicio = i;
    size_t n = texto.size();

    while (i < n && eh_alnum_ou_ponto_hifen(static_cast<unsigned char>(texto[i]))) {
        ++i;
    }
    if (i == inicio || i >= n || texto[i] != '@') return false;

    ++i;

    bool tem_ponto = false;
    size_t dominio_inicio = i;
    while (i < n && eh_alnum_ou_ponto_hifen(static_cast<unsigned char>(texto[i]))) {
        if (texto[i] == '.') tem_ponto = true;
        ++i;
    }

    // ponto no fim da frase nao faz parte do e-mail (ex.: "fale com joao@x.com.")
    while (i > dominio_inicio && texto[i - 1] == '.') --i;

    tem_ponto = false;
    for (size_t k = dominio_inicio; k < i; ++k) {
        if (texto[k] == '.') tem_ponto = true;
    }
    if (i == dominio_inicio || !tem_ponto) return false;

    valor = texto.substr(inicio, i - inicio);
    fim = i;
    return true;
}

// Telefone: (XX) XXXX-XXXX, (XX) XXXXX-XXXX, XX XXXX-XXXX, XXXX-XXXX, XXXXX-XXXX.
// Exige DDD com parenteses + espaco, ou DDD + espaco, ou sem DDD.
// Sempre precisa de um separador (espaco apos DDD ou hifen no numero).
// Rejeita sem separador (ex.: 98765432) ou DDD sem espaco apos ')'.
static bool tentar_telefone(const std::string& texto, size_t i, std::string& valor, size_t& fim) {
    size_t inicio = i;
    size_t n = texto.size();

    bool tem_ddd = false;
    bool tem_separador = false;

    if (i + 2 < n && texto[i] == '(' && eh_digito(static_cast<unsigned char>(texto[i+1])) && eh_digito(static_cast<unsigned char>(texto[i+2]))) {
        i += 3;
        while (i < n && eh_digito(static_cast<unsigned char>(texto[i]))) ++i;
        if (i >= n || texto[i] != ')') return false;
        ++i;
        if (i < n && texto[i] == ' ') {
            ++i;
            tem_separador = true;
        } else {
            return false;
        }
        tem_ddd = true;
    } else if (i + 2 < n && eh_digito(static_cast<unsigned char>(texto[i])) && eh_digito(static_cast<unsigned char>(texto[i+1])) && texto[i+2] == ' ') {
        i += 3;
        tem_ddd = true;
        tem_separador = true;
    }

    int digitos = 0;
    while (i < n && eh_digito(static_cast<unsigned char>(texto[i]))) {
        ++digitos;
        ++i;
    }
    if (digitos == 0) return false;

    if (i < n && texto[i] == '-') {
        ++i;
        int digitos2 = 0;
        while (i < n && eh_digito(static_cast<unsigned char>(texto[i]))) {
            ++digitos2;
            ++i;
        }
        if (digitos2 == 0) return false;
        digitos += digitos2;
        tem_separador = true;
    }

    if (!tem_separador) return false;

    if (tem_ddd) {
        if (digitos != 8 && digitos != 9) return false;
    } else {
        if (digitos != 8 && digitos != 9) return false;
    }

    if (inicio > 0 && eh_digito(static_cast<unsigned char>(texto[inicio - 1]))) return false;

    valor = texto.substr(inicio, i - inicio);
    fim = i;
    return true;
}

// Data: dd/mm/aaaa, dd-mm-aaaa ou dd/mm/aa.
// Separador igual nos dois lugares, ano com 2 ou 4 digitos.
// Valida dia 1-31, mes 1-12, ano bissexto para fevereiro.
// Rejeita se precedido/sucedido por digito (evita pegar dentro de numero maior).
static bool tentar_data(const std::string& texto, size_t i, std::string& valor, size_t& fim) {
    size_t inicio = i;
    size_t n = texto.size();

    if (inicio > 0 && eh_digito(static_cast<unsigned char>(texto[inicio - 1]))) return false;

    if (i + 1 >= n || !eh_digito(static_cast<unsigned char>(texto[i])) || !eh_digito(static_cast<unsigned char>(texto[i+1]))) return false;
    int dia = (texto[i] - '0') * 10 + (texto[i+1] - '0');
    i += 2;

    char sep = 0;
    if (i < n && (texto[i] == '/' || texto[i] == '-')) {
        sep = texto[i];
        ++i;
    } else return false;

    if (i + 1 >= n || !eh_digito(static_cast<unsigned char>(texto[i])) || !eh_digito(static_cast<unsigned char>(texto[i+1]))) return false;
    int mes = (texto[i] - '0') * 10 + (texto[i+1] - '0');
    i += 2;

    if (i >= n || texto[i] != sep) return false;
    ++i;

    int ano = 0;
    int digitos_ano = 0;
    while (i < n && eh_digito(static_cast<unsigned char>(texto[i])) && digitos_ano < 4) {
        ano = ano * 10 + (texto[i] - '0');
        ++i;
        ++digitos_ano;
    }
    if (digitos_ano != 2 && digitos_ano != 4) return false;
    if (digitos_ano == 2) ano += 2000;

    if (!validar_data(dia, mes, ano)) return false;

    if (i < n && eh_digito(static_cast<unsigned char>(texto[i]))) return false;

    valor = texto.substr(inicio, i - inicio);
    fim = i;
    return true;
}

// Varre o texto uma vez, da esquerda para a direita.
// Em cada posicao tenta e-mail, telefone e data (nessa ordem).
// Quando acha um, avanca o indice para depois dele.
// Como a varredura e linear, os resultados ja saem em ordem de aparicao.
std::vector<Ocorrencia> minerar_dados(const std::string& texto) {
    std::vector<Ocorrencia> resultados;
    size_t n = texto.size();
    if (n == 0) return resultados;

    std::vector<int> linha_em(n);
    std::vector<int> coluna_em(n);
    preencher_posicoes(texto, linha_em, coluna_em);

    for (size_t i = 0; i < n; ++i) {
        std::string valor;
        size_t fim = i;

        if (tentar_email(texto, i, valor, fim)) {
            resultados.push_back({"E-mail", valor, {linha_em[i], coluna_em[i]}});
            i = fim - 1;
            continue;
        }

        if (tentar_telefone(texto, i, valor, fim)) {
            resultados.push_back({"Telefone", valor, {linha_em[i], coluna_em[i]}});
            i = fim - 1;
            continue;
        }

        if (tentar_data(texto, i, valor, fim)) {
            resultados.push_back({"Data", valor, {linha_em[i], coluna_em[i]}});
            i = fim - 1;
            continue;
        }
    }

    return resultados;
}