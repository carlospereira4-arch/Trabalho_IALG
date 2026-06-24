# Projeto: Cadastro de Filósofos em C++

Este projeto implementa um sistema simples de cadastro e gerenciamento de filósofos usando C++.
A ideia principal é demonstrar manipulação de vetores dinâmicos, leitura e escrita em CSV,
buscas, ordenação e remoção lógica vs remoção física.

## Estrutura do projeto

- `main.cpp`
  - Contém o menu interativo e o fluxo principal do programa.
  - Carrega os dados iniciais de `filosofos.csv`, exibe opções ao usuário, chama funções de inserção,
    remoção, busca, ordenação e salva os dados de volta no CSV antes de sair.

- `functions.h`
  - Define a estrutura `Filosofo` e declara as funções usadas pelo programa.
  - Separa a interface da lógica para manter o código mais organizado.

- `functions.cpp`
  - Implementa todas as funcionalidades do sistema:
    - alocação dinâmica e redimensionamento manual do array de filósofos;
    - leitura/escrita de CSV para persistência de dados;
    - inserção de novos filósofos;
    - remoção lógica (marca como inativo) e remoção física (elimina do vetor);
    - busca iterativa por ID e busca recursiva por nome;
    - ordenação por ID usando Insertion Sort e por nome usando Selection Sort;
    - impressão de todos os registros e de filósofos nascidos antes de Cristo.

- `filosofos.csv`
  - Arquivo de dados que contém a lista inicial de filósofos.
  - É lido no início do programa e sobrescrito ao salvar para manter as alterações.

## Por que esses arquivos existem?

- `main.cpp` é responsável por apresentar o sistema ao usuário e coordenar as ações.
- `functions.h` mantém os tipos e assinaturas de função em um só lugar, facilitando manutenção.
- `functions.cpp` separa a lógica de negócio da interface, deixando o projeto modular.
- `filosofos.csv` é a fonte de dados persistente: permite testar o programa com registros reais
  e salvar mudanças entre execuções.

## Lógica principal

1. O programa inicia com um vetor dinâmico de filósofos.
2. Os dados são carregados de `filosofos.csv`.
3. O usuário pode:
   - listar filósofos ativos,
   - inserir um novo filósofo,
   - remover um filósofo logicamente ou fisicamente,
   - buscar por ID ou nome,
   - ordenar a lista por ID ou nome.
4. Remoção lógica apenas marca o registro como `ativo = false`, mantendo-o no vetor.
5. Remoção física remove o registro do vetor e diminui o tamanho armazenado.
6. Ao sair, o programa salva os filósofos ativos de volta em `filosofos.csv`.

## Como compilar

No terminal, dentro da pasta do projeto:

```bash
g++ main.cpp functions.cpp -o filosofos
```

## Como executar

```bash
./filosofos
```

## Observações

- O projeto evita usar bibliotecas de ordenação prontas e implementa manualmente
  `Insertion Sort` e `Selection Sort`.
- O redimensionamento do vetor também é feito manualmente para demonstrar alocação dinâmica.
- O arquivo `filosofos.csv` contém exemplos de filósofos clássicos e serve tanto para
  inicialização quanto para persistência.

## Objetivo do projeto

Demonstrar conceitos fundamentais de programação em C++:
- gerenciamento de memória dinâmica,
- estruturas simples de dados,
- operações de busca e ordenação,
- leitura e escrita de arquivos CSV,
- design modular com arquivos separados para interface e lógica.
