# Projeto 2 - Busca e Ordenação

Trabalho da disciplina de Busca e Ordenação (prof. Tadeu Zubaran), feito em C++17. O tema é busca e ordenação em texto. Foram feitas as tarefas 1, 2, 7 e 9 do enunciado:

1. **KMP**: busca de uma palavra no texto, mostrando as ocorrências em ordem com linha e coluna.
2. **Coringa**: o `*` na palavra buscada casa com qualquer caractere.
7. **Data mining**: acha e-mails, telefones e datas no texto, com linha e coluna.
9. **Nuvem de palavras**: conta a frequência das palavras de um texto, ordena e gera um HTML em que o tamanho da fonte depende da frequência.

Nenhuma função pronta de busca ou ordenação da linguagem foi usada (nada de `std::sort`, `std::find`, `string::find`, `regex` etc.). O KMP, o tratamento do coringa, a mineração e o quicksort foram implementados à mão.

## Arquivos

- `main.cpp`: menu no terminal
- `kmp.h` / `kmp.cpp`: tarefas 1 e 2
- `nuvem_palavras.h` / `nuvem_palavras.cpp`: tarefa 9
- `mineracao.h` / `mineracao.cpp`: tarefa 7
- `texto1.txt`, `texto2.txt`: textos de exemplo
- `texto_mineracao.txt`: texto de teste para mineração (e-mails, telefones, datas validos e invalidos)
- `CMakeLists.txt`: build com CMake

## Como compilar

Com o g++, na pasta do projeto:

```
g++ -std=c++17 -O2 main.cpp kmp.cpp nuvem_palavras.cpp mineracao.cpp -o projeto2
```

Ou com o CMake:

```
cmake -S . -B build
cmake --build build
```

## Como rodar

```
./projeto2
```

(no Windows, `.\projeto2.exe`; se compilou pelo CMake, o executável fica em `build/`)

O programa pede o nome do arquivo `.txt` e abre o menu:

```
1. Busca KMP
2. Busca com Coringa (*)
3. Nuvem de Palavras
4. Mineracao de Dados
0. Sair
```

Se rodar de dentro da pasta `build`, o caminho do texto é `../texto1.txt`.

### Exemplo com o texto1.txt

Opção 1, palavra `rato`:

```
Encontrada em 5 posicao(oes):
  Linha 1, Coluna 3
  Linha 2, Coluna 19
  Linha 4, Coluna 3
  Linha 6, Coluna 3
  Linha 8, Coluna 31
```

Opção 2, padrão `ro*a`:

```
Encontrada em 2 posicao(oes):
  Linha 1, Coluna 31
  Linha 4, Coluna 15
```

Opção 3 mostra as 20 palavras mais frequentes no terminal e cria o `nuvem.html` na pasta onde o programa foi executado. É só abrir no navegador.

## Como funciona

### KMP

Primeiro monta a tabela de falha do padrão: para cada posição, o tamanho do maior prefixo que também é sufixo. Na busca, quando um caractere não bate, a tabela diz até onde dá pra voltar no padrão, então o texto nunca é relido. Complexidade O(n + m).

### Coringa

A tabela de falha não funciona com o `*` dentro do padrão, porque ele casa com qualquer coisa e a ideia de prefixo igual a sufixo deixa de valer. A solução foi cortar o padrão nos `*` e procurar cada pedaço sem coringa com o KMP normal. Para cada posição de início possível, conta-se em quantos pedaços ela acertou (levando em conta o deslocamento de cada pedaço no padrão). A posição só vale se acertou todos. Se o padrão tem só `*`, todas as posições onde ele cabe valem. Custo O(k * n), com k = número de pedaços.

### Nuvem de palavras

O texto é percorrido separando as palavras, tudo em minúsculo e sem pontuação. A contagem fica num `unordered_map`, usado só para contar. Depois as palavras vão para um vetor e são ordenadas por frequência (maior primeiro) com um quicksort feito à mão. O HTML mostra as 50 palavras mais frequentes, com fonte de 12px a 72px proporcional à frequência.

### Mineração de dados

O texto é varrido caractere por caractere, uma única vez. Em cada posição tenta reconhecer e-mail (parte local, @, domínio com ponto), telefone (formatos com e sem DDD, exige separador) e data (dd/mm/aaaa ou dd/mm/aa, separador igual, valida dia/mês/ano bissexto). Tudo sem regex, só comparação manual. A varredura linear garante que os resultados já saem em ordem de aparição.

## Decisões de projeto

- **Pivô do quicksort**: usa o elemento do meio e, quando a frequência empata, desempata por ordem alfabética. Sem isso, com pivô no último elemento, textos com muitas palavras de frequência 1 deixavam o quicksort em O(n²) (300 mil palavras levavam mais de 1 minuto, agora levam menos de 0,1 s).
- **Acentos**: o texto é lido como UTF-8 e os bytes de letras acentuadas fazem parte da palavra. Letras maiúsculas acentuadas viram minúsculas, então "Não" e "não" contam como a mesma palavra.
- **Busca**: diferencia maiúsculas de minúsculas e acha a palavra mesmo dentro de outra (`rato` também acha em `ratoeira`).
- **Nuvem**: não tem filtro de palavras comuns (a, de, e, o), então elas aparecem grandes.
- **E-mail**: ponto no fim da frase não conta como parte do e-mail (ex.: `joao@empresa.com.` vira `joao@empresa.com`).
- **Data**: valida dia (1–31), mês (1–12) e ano bissexto para fevereiro.
- **Telefone**: números soltos sem separador (espaço ou hífen) não são considerados telefone.

## Testes

O KMP e o coringa foram conferidos contra uma busca ingênua em milhares de testes aleatórios, sem diferença nos resultados. Também foram testados padrões só com `*`, padrão maior que o texto, ocorrências sobrepostas (`aa` em `aaaa`) e textos com acento.

## Limitações

- A nuvem lê um arquivo por vez.
- O coringa `*` casa com exatamente um caractere (não com uma sequência).
- A busca lê só uma palavra por vez (sem espaços).
- Telefone com DDD sem espaço depois do `)` (ex.: `(31)98765-4321`) não é reconhecido com o DDD.
