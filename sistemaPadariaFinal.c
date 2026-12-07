/*Código do sistema padaria

Vamos trabalhar com duas lista: Produto e Venda.

CRUD para gerenciar produtos e vendas.

Alerta quando o estoque de um produto estiver abaixo do estoque mínimo.

Listas salvas em arquivos .txt -> produtos.txt e vendas.txt 

No início do programa, os dados são carregados dos arquivos e, ao final, são salvos novamente.*/

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <windows.h>

struct Produto {
    int codigo;
    char nome[50];
    char categoria[50];
    char marca[50];
    int quantidade;
    int estoqueMinimo;
    float preco;
};

struct Venda {
    int codigo;
    int codigoProduto;
    int quantidadeVendida;
    char data[11]; // Formato: DD/MM/AAAA
    float valorTotal;
    int formaDePagamento; // 1 - Dinheiro, 2 - Cartão, 3 - Pix
    char cpf[12]; // CPF do cliente (11 dígitos + '\0')
};

// Criando as listas de produtos e vendas
struct Produto *produto = NULL;
struct Venda *venda = NULL;

int totalProdutos = 0;
int totalVendas = 0;
float totalVendasValor = 0.0;
int proximoCodigoProduto = 1; // O código do próximo produto será o maior código existente + 1

void lendoArquivos() {
    FILE *arquivoProdutos = fopen("produtos.txt", "r");
    if (arquivoProdutos != NULL) {
        // int caracter;
        // caracter = fgetc(arquivoProdutos)) != EOF
        // Não funcionou, pois o fgetc() lê apenas um caractere por vez, e o arquivo de produtos possui várias informações em uma única linha. Por isso, utilizamos o fscanf() para ler os dados formatados corretamente.
        // Utilizando feof() para verificar o final do arquivo, pois o fscanf() retorna EOF quando não há mais dados a serem lidos.
        while (feof(arquivoProdutos) == 0) {
            struct Produto p;
            if (fscanf(arquivoProdutos, "%d;%49[^;];%49[^;];%49[^;];%d;%d;%f\n",
                       &p.codigo, p.nome, p.categoria, p.marca,
                       &p.quantidade, &p.estoqueMinimo, &p.preco) == 7) {
                struct Produto *temp = realloc(produto, (totalProdutos + 1) * sizeof(struct Produto));
                if (temp != NULL) {
                    produto = temp;
                    produto[totalProdutos++] = p;
                    if (p.codigo >= proximoCodigoProduto) {
                        proximoCodigoProduto = p.codigo + 1; // Atualizando o próximo código do produto para ser o maior código existente + 1
                    }
                }
            }
        }
        printf("Lista de produtos carregada com sucesso!\n");
        fclose(arquivoProdutos);
    }else {
        printf("Nenhuma lista em produtos.txt não encontrada. Iniciando com lista vazia.\n");
    }

    FILE *arquivoVendas = fopen("vendas.txt", "r");
    if (arquivoVendas != NULL) {
        // int caracter;
        // caracter = fgetc(arquivoVendas)) != EOF // Não funcionou, pois o fgetc() lê apenas um caractere por vez, e o arquivo de vendas possui várias informações em uma única linha. Por isso, utilizamos o fscanf() para ler os dados formatados corretamente.
        // Utilizando feof() para verificar o final do arquivo, pois o fscanf() retorna EOF quando não há mais dados a serem lidos.
        while (feof(arquivoVendas) == 0) {
            struct Venda v;
            if (fscanf(arquivoVendas, "%d;%d;%d;%10[^;];%f;%d;%11s\n",
                       &v.codigo, &v.codigoProduto, &v.quantidadeVendida,
                       v.data, &v.valorTotal, &v.formaDePagamento, v.cpf) == 7) {
                struct Venda *temp = realloc(venda, (totalVendas + 1) * sizeof(struct Venda));
                if (temp != NULL) {
                    venda = temp;
                    venda[totalVendas++] = v;
                    totalVendasValor += v.valorTotal; // Atualizando o valor total das vendas
                }
            }
        }
        printf("Lista de vendas carregada com sucesso!\n");
        fclose(arquivoVendas);
    }else {
        printf("Nenhuma lista em vendas.txt não encontrada. Iniciando com lista vazia.\n");
    }
}

void salvarDados() {
    FILE *arquivoProdutos = fopen("produtos.txt", "w");
    if (arquivoProdutos != NULL) {
        for (int i = 0; i < totalProdutos; i++) {
            fprintf(arquivoProdutos, "%d;%s;%s;%s;%d;%d;%.2f\n",
                    produto[i].codigo, produto[i].nome, produto[i].categoria,
                    produto[i].marca, produto[i].quantidade,
                    produto[i].estoqueMinimo, produto[i].preco);
        }
        printf("Dados de produtos salvos com sucesso!\n");
        fclose(arquivoProdutos);
    } else {
        printf("Erro ao abrir produtos.txt para salvar os dados.\n");
    }

    FILE *arquivoVendas = fopen("vendas.txt", "w");
    if (arquivoVendas != NULL) {
        for (int i = 0; i < totalVendas; i++) {
            fprintf(arquivoVendas, "%d;%d;%d;%s;%.2f;%d;%s\n",
                    venda[i].codigo, venda[i].codigoProduto,
                    venda[i].quantidadeVendida, venda[i].data,
                    venda[i].valorTotal, venda[i].formaDePagamento,
                    venda[i].cpf);
        }
        printf("Dados de vendas salvos com sucesso!\n");
        fclose(arquivoVendas);
    } else {
        printf("Erro ao abrir vendas.txt para salvar os dados.\n");
    }
}

void cadastrarProduto() {
    struct Produto novoProduto;
    printf("\n=== Cadastrar Produto ===\n");
    novoProduto.codigo = proximoCodigoProduto;
    printf("Nome: ");
    scanf(" %49[^\n]", novoProduto.nome);
    printf("Categoria: ");
    scanf(" %49[^\n]", novoProduto.categoria);
    printf("Marca: ");
    scanf(" %49[^\n]", novoProduto.marca);
    printf("Quantidade: ");
    scanf("%d", &novoProduto.quantidade);
    printf("Estoque Mínimo: ");
    scanf("%d", &novoProduto.estoqueMinimo);
    printf("Preço: R$ ");
    scanf("%f", &novoProduto.preco);

    // Alocando memória para o novo produto - temp de temporário para evitar perda de dados em caso de falha na alocação
    struct Produto *temp = realloc(produto, (totalProdutos + 1) * sizeof(struct Produto));
    if (temp == NULL) {
        printf("Erro ao alocar memória para o produto.\n");
        return;
    }
    // Se a alocação for bem-sucedida, atualizamos o ponteiro principal
    produto = temp;
    // Adicionando o novo produto à lista
    produto[totalProdutos++] = novoProduto;
    proximoCodigoProduto++;

    printf("Produto cadastrado com sucesso! Código: %d\n", novoProduto.codigo);
}

void listarProdutos() {
    printf("\n=== Lista de Produtos ===\n");
    if (totalProdutos == 0) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }
    for (int i = 0; i < totalProdutos; i++) {
        // Declarando variável local para listar os produtos
        struct Produto p = produto[i];
        printf("Código: %d | Nome: %s | Categoria: %s | Marca: %s | Quantidade: %d | Estoque Mínimo: %d | Preço: R$ %.2f\n",
               p.codigo, p.nome, p.categoria, p.marca, p.quantidade, p.estoqueMinimo, p.preco);
        if (p.quantidade < p.estoqueMinimo) {
            printf("ALERTA: Estoque de %s está abaixo do mínimo!\n", p.nome);
        }
    }
}

void atualizarProduto() {
    int codigo;
    printf("\n=== Atualizar Produto ===\n");
    printf("Digite o código do produto a ser atualizado: ");
    scanf("%d", &codigo);

    for (int i = 0; i < totalProdutos; i++) {
        if (produto[i].codigo == codigo) {
            printf("Antigo nome: %s\n", produto[i].nome);
            printf("Novo nome: ");
            // Garante praticidade na entrada de dados, permitindo que o usuário pressione Enter para manter o valor antigo
            if (getchar() != '\n') { // Limpa o buffer de entrada
                scanf(" %49[^\n]", produto[i].nome);
            }
            printf("Antiga categoria: %s\n", produto[i].categoria);
            printf("Nova categoria: ");
            if (getchar() != '\n') { // Limpa o buffer de entrada
                scanf(" %49[^\n]", produto[i].categoria);
            }
            printf("Antiga marca: %s\n", produto[i].marca);
            printf("Nova marca: ");
            if (getchar() != '\n') { // Limpa o buffer de entrada
                scanf(" %49[^\n]", produto[i].marca);
            }
            printf("Antiga quantidade: %d\n", produto[i].quantidade);
            printf("Nova quantidade: ");
            if (getchar() != '\n') { // Limpa o buffer de entrada
                scanf("%d", &produto[i].quantidade);
            }
            printf("Antigo estoque mínimo: %d\n", produto[i].estoqueMinimo);
            printf("Novo estoque mínimo: ");
            if (getchar() != '\n') { // Limpa o buffer de entrada
                scanf("%d", &produto[i].estoqueMinimo);
            }
            printf("Antigo preço: R$ %.2f\n", produto[i].preco);
            printf("Novo preço: R$ ");
            if (getchar() != '\n') { // Limpa o buffer de entrada
                scanf("%f", &produto[i].preco);
            }
            printf("Produto atualizado com sucesso!\n");
            return;
        }
    }
    printf("Produto com código %d não encontrado.\n", codigo);
}

void excluirProduto() {
    int codigo;
    printf("\n=== Excluir Produto ===\n");
    printf("Digite o código do produto a ser excluído: ");
    scanf("%d", &codigo);

    for (int i = 0; i < totalProdutos; i++) {
        if (produto[i].codigo == codigo) {
            // Desloca os produtos restantes para preencher o espaço do produto excluído
            // i já está no índice do produto a ser excluído, então usamos j = i
            for (int j = i; j < totalProdutos - 1; j++) {
                produto[j] = produto[j + 1];
            }
            totalProdutos--;
            // Reduz o tamanho da lista de produtos - temp de temporário para evitar perda de dados em caso de falha na alocação
            struct Produto *temp = realloc(produto, totalProdutos * sizeof(struct Produto));
            if (temp != NULL || totalProdutos == 0) {
                // Se a alocação for bem-sucedida ou se não houver mais produtos, atualizamos o ponteiro principal
                produto = temp;
            }
            printf("Produto com código %d excluído com sucesso!\n", codigo);
            return;
        }
    }
    printf("Produto com código %d não encontrado.\n", codigo);
}

void gerenciarProdutos() {
    int opcao;
    do {
        printf("\n=== Gerenciar Produtos ===\n");
        printf("1. Cadastrar Produto\n");
        printf("2. Listar Produtos\n");
        printf("3. Atualizar Produto\n");
        printf("4. Excluir Produto\n");
        printf("5. Voltar ao Menu Principal\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrarProduto();
                break;
            case 2:
                listarProdutos();
                break;
            case 3:
                atualizarProduto();
                break;
            case 4:
                excluirProduto();
                break;
            case 5:
                return; // Voltar ao menu principal
            default:
                printf("Opção inválida. Tente novamente.\n");
        }
    } while (opcao != 5);
}

void registrarVenda() {
    struct Venda novaVenda;
    int indiceProduto = -1;
    printf("\n=== Registrar Venda ===\n");
    novaVenda.codigo = totalVendas + 1;
    printf("Digite o código do produto: ");
    scanf("%d",&novaVenda.codigoProduto);
    for (int i = 0; i < totalProdutos; i++) {
        if (produto[i].codigo == novaVenda.codigoProduto) {
            indiceProduto = i;
            printf("Produto encontrado: %s | Preço: R$ %.2f\n", produto[i].nome, produto[i].preco);
            break;
        }
    }
    if (indiceProduto == -1) {
        printf("Produto não encontrado.\n");
        return;
    }
    printf("Quantidade vendida do produto: ");
    scanf("%d",&novaVenda.quantidadeVendida);
    if(novaVenda.quantidadeVendida > produto[indiceProduto].quantidade) {
        printf("Quantidade insuficiente em estoque. Venda não registrada.\n");
        return;
    }
    printf("Data da venda, formato DD/MM/AAAA: ");
    scanf("%s",&novaVenda.data);
    // Procura o valor do produto pelo código passado
    novaVenda.valorTotal = produto[indiceProduto].preco*novaVenda.quantidadeVendida;
    printf("Total da venda: R$%.2f\n",novaVenda.valorTotal);
    printf("Qual será a forma de pagamento? 1. Dinheiro, 2. Cartão, 3. Pix: ");
    scanf("%d",&novaVenda.formaDePagamento);
    if(novaVenda.formaDePagamento == 1){
        printf("Pagamento em dinheiro. Com quanto o cliente irá pagar?: ");
        float valorPago;
        scanf("%f",&valorPago);
        if(valorPago > novaVenda.valorTotal){
            printf("Troco: R$%.2f\n",valorPago-novaVenda.valorTotal);
        }else if(valorPago < novaVenda.valorTotal){
            printf("Valor insuficiente. Venda não registrada.\n");
            return;
        }
    }
    printf("Digite o CPF do cliente: ");
    scanf("%s",&novaVenda.cpf);

    // Alocando memória para o novo produto - temp de temporário para evitar perda de dados em caso de falha na alocação
    struct Venda *temp = realloc(venda, (totalVendas + 1) * sizeof(struct Venda));
    if (temp == NULL) {
        printf("Erro ao alocar memória para o produto.\n");
        return;
    }
    // Se a alocação for bem-sucedida, atualizamos o ponteiro principal
    venda = temp;
    // Adicionando o nova venda à lista
    venda[totalVendas++] = novaVenda;
    totalVendasValor += novaVenda.valorTotal;
    // Atualizando a quantidade do produto vendido
    produto[indiceProduto].quantidade -= novaVenda.quantidadeVendida;

    printf("Venda cadastrada com sucesso!\n");    
}

void historicoVendas() {
    printf("\n=== Histórico de Vendas ===\n");
    if (totalVendas == 0) {
        printf("Nenhuma venda registrada.\n");
        return;
    }
    for (int i = 0; i < totalVendas; i++) {
        struct Venda v = venda[i];
        printf("Código da Venda: %d | Código do Produto: %d | Quantidade Vendida: %d | Data: %s | Valor Total: R$ %.2f | Forma de Pagamento: %d | CPF do Cliente: %s\n",
               v.codigo, v.codigoProduto, v.quantidadeVendida, v.data, v.valorTotal, v.formaDePagamento, v.cpf);
    }
}

void relatorioVendas() {
    printf("\n=== Relatório de Vendas ===\n");
    printf("Total de vendas: %d\n", totalVendas);
    printf("Valor total das vendas: R$ %.2f\n", totalVendasValor);
}

int main(){
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, "Portuguese");
    lendoArquivos(); // Lendo os arquivos de produtos e vendas ao iniciar o sistema
    int opcao;
    do {
        printf("\n=== Sistema de Padaria ===\n");
        printf("1. Gerenciar Produtos\n");
        printf("2. Registrar Venda\n");
        printf("3. Histórico de Vendas\n");
        printf("4. Relatório de Vendas\n");
        printf("5. Salvar Dados\n");
        printf("6. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                gerenciarProdutos();
                break;
            case 2:
                registrarVenda();
                break;
            case 3:
                historicoVendas();
                break;
            case 4:
                relatorioVendas();
                break;
            case 5:
                salvarDados();
                break;
            case 6:
            // Salvando os dados antes de sair do sistema
            salvarDados();
            printf("Saindo do sistema...\n");
                return 0;
            default:
                printf("Opção inválida. Tente novamente.\n");
        }
    } while (opcao != 6);
}