#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "municipios.h"

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    // criar arvoce
    Arv* raiz = criarArvore();
    int opcao;
    char buscaNome[100];

    // menu interativoo
    do {
        printf("\n=========================================\n");
        printf("        SISTEMA DE MUNICIPIOS (AVL)      \n");
        printf("=========================================\n");
        printf("1. Inserir municipio manualmente\n");
        printf("2. Inserir 10 municipios (Carga Inicial)\n");
        printf("3. Carregar dados de CSV\n");
        printf("4. Listar municipios em ordem alfabetica\n");
        printf("5. Buscar municipio por nome\n");
        printf("6. Remover municipio\n");
        printf("7. Exibir estatisticas (Pop, Area, Media)\n");
        printf("8. Sair\n");
        printf("=========================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        limparBuffer();

        switch(opcao) {
            case 1: {
                struct Municipio m;
                printf("Digite o nome do municipio: ");
                scanf(" %[^\n]", m.nome);
                printf("Digite a area (km2): ");
                scanf("%f", &m.area);
                printf("Digite a populacao: ");
                scanf("%d", &m.populacao);
                
                if (inserir(raiz, m)) printf("=> Inserido com sucesso!\n");
                else printf("=> Falha! O municipio ja existe ou ocorreu um erro.\n");
                break;
            }
            case 2: {
                struct Municipio cidades[10] = {
                    {"Uberlandia", 4115.20, 713224},
                    {"Uberaba", 4523.95, 337836},
                    {"Araguari", 2729.77, 117808},
                    {"Paracatu", 8231.02, 94023},
                    {"Patos de Minas", 3190.45, 159235},
                    {"Monte Carmelo", 1343.03, 47692},
                    {"Ituiutaba", 2598.04, 102217},
                    {"Araxa", 1164.06, 111691},
                    {"Frutal", 2426.96, 58588},
                    {"Tupaciguara", 1926.04, 25300}
                };
                int inseridos = 0;
                for (int i = 0; i < 10; i++) {
                    if (inserir(raiz, cidades[i])) inseridos++;
                }
                printf("=> %d municipios da carga inicial foram inseridos!\n", inseridos);
                break;
            }
            case 3: {
                char arquivo[50];
                printf("Digite o nome do arquivo (ex: municipios.csv): ");
                scanf(" %[^\n]", arquivo);
                carregarDeCSV(raiz, arquivo);
                break;
            }
            case 4: {
                printf("\n--- LISTA EM ORDEM ALFABETICA ---\n");
                if (contarMunicipios(raiz) == 0) printf("Nenhum municipio cadastrado.\n");
                else percorrerEmOrdem(raiz);
                break;
            }
            case 5: {
                printf("Digite o nome do municipio para buscar: ");
                scanf(" %[^\n]", buscaNome);
                struct NO* busca = buscarPorNome(raiz, buscaNome);
                if (busca) {
                    printf("=> [ENCONTRADO] %s | Pop: %d | Area: %.2f km2\n", 
                           busca->dados.nome, busca->dados.populacao, busca->dados.area);
                } else {
                    printf("=> Municipio '%s' nao encontrado.\n", buscaNome);
                }
                break;
            }
            case 6: {
                printf("Digite o nome do municipio para remover: ");
                scanf(" %[^\n]", buscaNome);
                if (removerMunicipio(raiz, buscaNome)) {
                    printf("=> Municipio '%s' removido com sucesso!\n", buscaNome);
                } else {
                    printf("=> Falha! Municipio '%s' nao encontrado.\n", buscaNome);
                }
                break;
            }
            case 7: {
                printf("\n--- ESTATISTICAS DA ARVORE ---\n");
                if (contarMunicipios(raiz) == 0) {
                    printf("Nenhum municipio cadastrado para gerar estatisticas.\n");
                } else {
                    printf("Total de municipios: %d\n", contarMunicipios(raiz));
                    exibirEstatisticasArea(raiz);
                    printf("Media Populacional: %.2f habitantes\n", calcularMediaPopulacional(raiz));
                    
                    struct Municipio maior = cidadeMaiorPopulacao(raiz);
                    printf("\n=> MAIOR POPULACAO: %s com %d habitantes.\n", maior.nome, maior.populacao);
                    
                    int limit = 100000;
                    printf("\n=> Cidades com mais de %d habitantes:\n", limit);
                    mostrarPopulacaoMaiorQue(raiz, limit);
                }
                break;
            }
            case 8:
                printf("Encerrando o sistema...\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    } while(opcao != 8);

    // liberar a memoria
    liberarArvore(raiz);
    printf("=> Memoria liberada com sucesso.\n");

    return 0;
}