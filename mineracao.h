#ifndef MINERACAO_H
#define MINERACAO_H

#include <vector>
#include <string>
#include "kmp.h"

struct Ocorrencia {
    std::string tipo;
    std::string valor;
    Posicao pos;
};

std::vector<Ocorrencia> minerar_dados(const std::string& texto);

#endif