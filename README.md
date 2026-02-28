# Sistema de Municípios - Árvore AVL (AED2)

Este projeto implementa um sistema de gerenciamento de municípios brasileiros utilizando uma **Árvore Binária de Busca Auto-balanceada (AVL)**. O sistema permite cadastrar cidades, calcular estatísticas demográficas e importar dados via arquivo CSV.

## Menu Interativo

Ao rodar o programa, você terá acesso a um menu no terminal com as seguintes opções:

1. **Inserir município manualmente:** Digite o nome, área e população um por um.
2. **Inserir 10 municípios (Carga Inicial):** Insere automaticamente um array com 10 cidades pré-definidas no código para testes rápidos.
3. **Carregar dados de CSV:** Lê um arquivo `.csv` e insere todas as cidades na árvore.
4. **Listar municípios em ordem alfabética:** Exibe todas as cidades e seus dados (fazendo o percurso em-ordem na árvore).
5. **Buscar município por nome:** Retorna os dados de uma cidade específica.
6. **Remover município:** Apaga a cidade da árvore e rebalanceia a estrutura.
7. **Exibir estatísticas:** Mostra o total de cidades, soma das áreas, média populacional, cidade mais populosa e lista municípios com mais de 100 mil habitantes.
8. **Sair:** Encerra o programa e libera a memória alocada.

---

## Explicação das Funções

### Funções Básicas
* `criarArvore()`: Inicializa o ponteiro da raiz como vazio.
* `inserir()`: Adiciona um município em ordem alfabética e faz o balanceamento da AVL (rotações) se necessário.
* `percorrerEmOrdem()`: Visita a subárvore esquerda, a raiz e a direita, imprimindo as cidades em ordem crescente de nome.
* `liberarArvore()`: Percorre a árvore deletando todos os nós para evitar vazamento de memória.

### Funções Específicas
* `contarMunicipios()`: Conta o número total de nós cadastrados.
* `mostrarPopulacaoMaiorQue(X)`: Imprime apenas cidades com população superior ao valor `X`.
* `mostrarDensidade()`: Calcula e exibe a densidade demográfica (população / área) de cada cidade.
* `somarArea()`: Retorna a soma da área de todos os municípios da árvore.
* `exibirEstatisticasArea()`: Calcula a área total e a porcentagem que ela representa em relação ao território do Brasil.
* `cidadeMaiorPopulacao()`: Encontra e retorna a `struct` da cidade com o maior número de habitantes.

### Extensões (Bônus)
* `buscarPorNome()`: Desce na árvore comparando os nomes para encontrar uma cidade de forma otimizada.
* `calcularMediaPopulacional()`: Divide a soma total das populações pelo número de cidades.
* `removerMunicipio()`: Remove um nó específico (tratando casos de 0, 1 ou 2 filhos) e aplica as rotações para manter a AVL balanceada.
* `carregarDeCSV()`: Abre um arquivo texto, separa os dados usando vírgulas e os insere na árvore.

### Internas (Controle da AVL)
* `alt_NO()` e `fatorBalanceamento_NO()`: Verificam a altura dos nós e se a árvore está pendendo para algum lado.
* `RotacaoLL`, `RotacaoRR`, `RotacaoLR`, `RotacaoRL`: Funções de rotação que reequilibram a estrutura após inserções ou remoções para garantir a performance da busca.