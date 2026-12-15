#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TAMANHO 10000
static const char *DELIM = " \t\r\v\f\n,.;:!?\"'()[]{}<>/\\|@#$%^&*+=~`-_";

//Função para substituir o strsep (não funciona no Windows)

static char *meu_strsep(char **stringp, const char *delim) {
    if (stringp == NULL || *stringp == NULL) return NULL;
    char *start = *stringp;
    char *p = start;

    while (*p != '\0') {
        if (strchr(delim, *p) != NULL) {
            *p = '\0';
            *stringp = p + 1;
            return start;
        }
        p++;
    }

    *stringp = NULL;
    return start;
}

//Estrutura para guardar o texto e armazenar suas principais informações
typedef struct {
    char **linha;
    int quant_linhas;
    int cap_linhas;
} CopiaTexto;

//Indice genérico para evitar a comparação excessiva se é uma Lista ou Árvore (contém as funções básicas das estruturas)
typedef struct {
    void* estrutura;
    long comparacoes_na_construcao;
    void (*insert)(void *estrutura, char* palavra, int num_linha, long *comps, CopiaTexto *texto);
    void (*resume)(const char* arquivo, const char* tipo_estrutura, int linhas_total, void *estrutura, long *comps);
    int (*search)(void *estrutura, char* palavra, CopiaTexto *texto, long* comps);
    void (*libera) (void  *estrutura, CopiaTexto* texto); //É necessário?
} IndiceGenerico;

//Estrutura para armazenar uma palavra e suas principais informações que serão necessárias na busca/resumo
typedef struct {
    char *palavra;     
    int ocorrencias; 
    int *linhas;       
    int nLinhas;
    int capLinhas;
} EntradaTexto;

//Estrutura de Lista Sequencial
typedef struct {
    EntradaTexto *palavras;
    int quant_palavras;
    int cap;
} ListaSequencialOrd;

//Estrutura de Nó para a Árvore
typedef struct No_{
    EntradaTexto *no;
    struct No_ *esquerda, *direita;
} No;

//Estrutura Base para a Árvore Binária de Busca
typedef struct {
    No *raiz;
    int quant_nos;
} Arvore;

//FUNÇÕES DA LISTA SEQUENCIAL ORDENADA

ListaSequencialOrd* initList(){
    ListaSequencialOrd* list = (ListaSequencialOrd*) malloc(sizeof(ListaSequencialOrd));
    if(list == NULL) return NULL;

    list -> cap = TAMANHO;
    list -> quant_palavras = 0;
    list -> palavras = (EntradaTexto*) malloc(sizeof(EntradaTexto) * TAMANHO);

    return list;
}

//Essa função retornará um objeto EntradaTexto (ou seja, a palavra buscada na estrutura) para que seja obtido suas principais informações
EntradaTexto* binarySearch(ListaSequencialOrd* list, char* palavra, CopiaTexto *texto, long *comps){
    if(list == NULL || comps == NULL || texto == NULL || palavra == NULL) return NULL;
    int left = 0;
    int right = list -> quant_palavras - 1;
    int middle = 0;

    while(left <= right){
        middle = left + (right - left) / 2;
        int comparacao_palavras = strcmp(list -> palavras[middle].palavra, palavra);
        (*comps)++;

        if(comparacao_palavras == 0) {
            //Precedência doida essa de C em... 
            return &list -> palavras[middle];
        }

        else if(comparacao_palavras < 0) { 
            left = middle + 1;
        }

        else {
            right = middle - 1;
        }
    }

    return NULL;
}

//Função de Inserção na Lista: deve-se checar se a palavra já existe dentro da estrutura, ou seja, uma busca interna a cada inserção; se a palavra já existir,
//deve-se acessar seu compartimento e aumentar a quantidade de ocorrências dela
void insertWord(ListaSequencialOrd *estrutura, char* palavra, int num_linha, long *comps, CopiaTexto* texto){
    if(estrutura == NULL || estrutura -> quant_palavras >= estrutura -> cap || palavra == NULL || comps == NULL) return;
    
    int i = 0;

    EntradaTexto *entrada = binarySearch(estrutura, palavra, texto, comps);

    if(entrada != NULL){
        EntradaTexto *palavra_nova = entrada;
        palavra_nova -> ocorrencias++;

        for(int k = 0; k < palavra_nova -> capLinhas; k++){

            if(palavra_nova -> linhas[k] == num_linha){
                break;
            }

            if(palavra_nova -> linhas[k] == 0) {
                palavra_nova -> linhas[k] = num_linha;
                palavra_nova -> nLinhas++;
                break;
            }
        }

        return;
    }

    EntradaTexto *palavra_nova = (EntradaTexto*) malloc(sizeof(EntradaTexto));

    palavra_nova -> palavra = strdup(palavra);
    palavra_nova -> capLinhas = TAMANHO;
    palavra_nova -> nLinhas = 0;
    palavra_nova -> ocorrencias = 0;

    palavra_nova -> linhas = (int*) calloc(TAMANHO, sizeof(int));
    palavra_nova -> linhas[0] = num_linha;
    
    palavra_nova -> ocorrencias++;
    palavra_nova -> nLinhas++;

    for(; i < estrutura -> quant_palavras; i++){
        (*comps)++;
        if(strcmp(estrutura -> palavras[i].palavra, palavra_nova -> palavra) > 0) break;
    }

    for(int j = estrutura -> quant_palavras; i < j; j--){
        estrutura -> palavras[j] = estrutura -> palavras[j - 1];
    }

    estrutura -> palavras[i] = *palavra_nova;
    estrutura -> quant_palavras++;
    free(palavra_nova);
}

//Função para soltar as principais informações da Lista
void resumeLista(const char* arquivo, const char* tipo_estrutura, int linhas_total, ListaSequencialOrd *estrutura, long *comps){
    if(estrutura == NULL){
        fprintf(stderr, "Erro de inicialização da estrutura");
        return;
    }

    printf("\nArquivo: '%s'", arquivo);
    printf("\nTipo de indice: '%s'", tipo_estrutura);
    printf("\nNumero de linhas no arquivo: %d", linhas_total);
    printf("\nTotal de palavras unicas indexadas: %d", estrutura -> quant_palavras);
    printf("\nNumero de comparacoes realizadas para a construcao do indice: %ld", *comps);
}   

//FUNÇÕES DA ÁRVORE BINÁRIA DE BUSCA

Arvore* initTree(){
    Arvore* tree = (Arvore*) malloc(sizeof(Arvore));
    if(tree == NULL) return NULL;

    tree -> quant_nos = 0;
    tree -> raiz = NULL;

    return tree;
}

// Cria a entrada de uma palavra vista pela primeira vez
static EntradaTexto* cria_entrada(const char *palavra, int num_linha){
    EntradaTexto *e = (EntradaTexto*) malloc(sizeof(EntradaTexto));
    if(e == NULL) return NULL;

    e->palavra = strdup(palavra);
    e->ocorrencias = 1;
    e->capLinhas = 4;                        // começa pequeno e dobra quando encher
    e->linhas = (int*) malloc(sizeof(int) * e->capLinhas);
    e->linhas[0] = num_linha;
    e->nLinhas = 1;
    return e;
}

// Palavra que já existe apareceu de novo
static void registra_ocorrencia(EntradaTexto *e, int num_linha){
    e->ocorrencias++;

    // as linhas chegam em ordem crescente: basta olhar a última registrada
    if(e->linhas[e->nLinhas - 1] == num_linha) return;

    if(e->nLinhas == e->capLinhas){
        e->capLinhas *= 2;
        e->linhas = (int*) realloc(e->linhas, sizeof(int) * e->capLinhas);
    }
    e->linhas[e->nLinhas++] = num_linha;
}




//Função de Inserção na Árvore: deve-se checar se a palavra já existe dentro da estrutura, ou seja, uma busca interna a cada inserção; se a palavra já existir,
//deve-se acessar seu compartimento e aumentar a quantidade de ocorrências dela
void insertTreeWord(Arvore *estrutura, char* palavra, int num_linha, long *comps, CopiaTexto *texto){
    if(estrutura == NULL || palavra == NULL || comps == NULL) return;

    No *atual = estrutura->raiz;
    No *pai = NULL;
    int cmp = 0;

    while(atual != NULL){
        cmp = strcmp(palavra, atual->no->palavra);
        (*comps)++;

        if(cmp == 0){                        // já existe
            registra_ocorrencia(atual->no, num_linha);
            return;
        }

        pai = atual;
        atual = (cmp < 0) ? atual->esquerda : atual->direita;
    }

    // não achou: cria o nó e pendura no pai
    No *novo = (No*) malloc(sizeof(No));
    novo->no = cria_entrada(palavra, num_linha);
    novo->esquerda = novo->direita = NULL;

    if(pai == NULL) estrutura->raiz = novo;  // árvore vazia
    else if(cmp < 0) pai->esquerda = novo;
    else pai->direita = novo;

    estrutura->quant_nos++;
}

//Essa função retornará um objeto EntradaTexto (ou seja, a palavra buscada na estrutura) para que seja obtido suas principais informações
EntradaTexto* binaryTreeSearch(Arvore* arvore, char* palavra, CopiaTexto *texto, long *comps){
    if(arvore == NULL || palavra == NULL || comps == NULL) return NULL;

    No *atual = arvore->raiz;

    while(atual != NULL){
        int cmp = strcmp(palavra, atual->no->palavra);
        (*comps)++;

        if(cmp == 0) return atual->no;
        atual = (cmp < 0) ? atual->esquerda : atual->direita;
    }

    return NULL;
}

//Função para calcular a altura da árvore

int altura_no(const No *no) {
    if (no == NULL || (no->esquerda == NULL && no->direita == NULL)) {
        return 0;
    }

    int alt_esq = altura_no(no->esquerda);
    int alt_dir = altura_no(no->direita);
    return 1 + (alt_esq > alt_dir ? alt_esq : alt_dir);
}

//Função para soltar as principais informações da Árvore
void resumeArvore(const char* arquivo, const char* tipo_estrutura, int linhas_total, Arvore *estrutura, long *comps){
    if(estrutura == NULL){
        fprintf(stderr, "Erro de inicialização da estrutura");
        return;
    } 

    int altura_arvore = altura_no(estrutura -> raiz);
    printf("\nArquivo: '%s'", arquivo);
    printf("\nTipo de indice: '%s'", tipo_estrutura);
    printf("\nNumero de linhas no arquivo: %d", linhas_total);
    printf("\nTotal de palavras unicas indexadas: %d", estrutura -> quant_nos);
    printf("\nAltura da arvore: %d", altura_arvore);
    printf("\nNumero de comparacoes realizadas para a construcao do indice: %ld", *comps);
}

//FUNÇÕES DO INDICE GENERICO
//Elas "absorvem" as funções das estruturas, para podermos usar apenas uma variável do tipo IndiceGenerico (funciona como similar a Interface de Java)

static void insertListaGenerico(void *estrutura, char* palavra, int num_linha, long *comps, CopiaTexto *texto){
    insertWord((ListaSequencialOrd*) estrutura, palavra, num_linha, comps, texto);
}

static void insertArvoreGenerico(void *estrutura, char* palavra, int num_linha, long *comps, CopiaTexto *texto){
    insertTreeWord((Arvore*) estrutura, palavra, num_linha, comps, texto);
}

static int searchListaGenerico(void *estrutura, char* palavra, CopiaTexto *texto, long *comps){
    if(binarySearch((ListaSequencialOrd*) estrutura, palavra, texto, comps) != NULL) return 1;
    return 0;
}

static int searchArvoreGenerico(void *estrutura, char* palavra, CopiaTexto *texto, long* comps){
    if(binaryTreeSearch((Arvore*) estrutura, palavra, texto, comps) != NULL) return 1;
    return 0;
}

static void resumeListaGenerico(const char* arquivo, const char* tipo_estrutura, int linhas_total, void *estrutura, long *comps){
    resumeLista(arquivo, tipo_estrutura, linhas_total, (ListaSequencialOrd*) estrutura, comps);
}

static void resumeArvoreGenerico(const char* arquivo, const char* tipo_estrutura, int linhas_total, void *estrutura, long *comps){
    resumeArvore(arquivo, tipo_estrutura, linhas_total, (Arvore*) estrutura, comps);
}

//FUNÇÃO DE NORMALIZAÇÃO DE PALAVRAS (TODAS MAIUSCULAS PARA MINUSCULAS)

void normaliza_palavra(char* palavra){
    if(palavra == NULL) return;

    for(int i = 0; palavra[i] != '\0'; i++){
        palavra[i] = (char) tolower((unsigned char) palavra[i]);
    }
}

//FUNÇÂO PARA ENCONTRAR AS PALAVRAS DENTRO DO TEXTO

EntradaTexto* encontra_palavra(IndiceGenerico *indice, char* palavra, CopiaTexto *texto, long *comps){
    if(indice == NULL || palavra == NULL) return NULL;

    if(indice -> insert == insertListaGenerico){
        return binarySearch((ListaSequencialOrd*) indice -> estrutura, palavra, texto, comps);
    }
    else if(indice -> insert == insertArvoreGenerico){
        return binaryTreeSearch((Arvore*) indice -> estrutura, palavra, texto, comps);
    }

    return NULL;
}


//FUNÇÂO DE FUNCIONAMENTO GERAL 

void menu(IndiceGenerico indice, CopiaTexto *texto){
    char input_usuario [TAMANHO];
    while(1){
        printf("\n> ");  
        fflush(stdout);


        if(fgets(input_usuario, sizeof(input_usuario), stdin) == NULL) break;

        input_usuario[strcspn(input_usuario, "\r\n")] = '\0';

        if(strcmp(input_usuario, "fim") == 0) break;

        if(strncmp(input_usuario, "busca ", 6) == 0){
            char *palavra_alvo = input_usuario + 6;

            while(*palavra_alvo == ' ' || *palavra_alvo == '\t') palavra_alvo++;

            if(*palavra_alvo == '\0') {
                printf("\nOpcao invalida!");
                continue;
            }

            normaliza_palavra(palavra_alvo);

            long comparacoes_busca = 0;
            EntradaTexto* palavra_buscada = encontra_palavra(&indice, palavra_alvo, texto, &comparacoes_busca);

            if(palavra_buscada == NULL){
                printf("\nPalavra '%s' nao encontrada.", palavra_alvo);
                printf("\nNumero de comparacoes: %ld", comparacoes_busca);
                continue;
            }

            else{
                printf("\nExistem %d ocorrencias da palavra '%s', na(s) seguinte(s) linha(s): \n", palavra_buscada -> ocorrencias, palavra_alvo);

                for(int i = 0; i < palavra_buscada -> nLinhas; i++){
                    int n_linha = palavra_buscada -> linhas[i];
                    if(n_linha >= 1 && n_linha <= texto -> quant_linhas){
                        printf("\n%05d: %s", n_linha, texto -> linha[n_linha - 1]);
                    }
                }

                printf("\nNumero de comparacoes: %ld", comparacoes_busca);
            }
        }

        else{
            printf("\nOpcao invalida!");
        }
    }
}

int main(int argc, char ** argv){

	FILE * in;
	char * linha;
	char * copia_ponteiro_linha;
	char * quebra_de_linha;
	char * palavra;	
	int contador_linha;
    IndiceGenerico indice = {0};

	if(argc == 3) {

        if(strcmp(argv[2], "lista") != 0 && strcmp(argv[2], "arvore") != 0){
            fprintf(stderr, "Indices invalidos\n");
            return 1;
        }

		in = fopen(argv[1], "r");

        if(!in){
            fprintf(stderr, "Erro na abertura do arquivo de texto\n");
            return 1;
        }

        //Atribuição da variável indice do tipo IndiceGenerico, com suas devidas funções de acordo com a estrutura
        if(strcmp(argv[2], "lista") == 0) {
            indice.estrutura = initList();
            indice.insert = insertListaGenerico;
            indice.resume = resumeListaGenerico;
            indice.search = searchListaGenerico;
        }

        else{
            indice.estrutura = initTree();
            indice.insert = insertArvoreGenerico;
            indice.resume = resumeArvoreGenerico;
            indice.search = searchArvoreGenerico;
        }

		printf(">>>>> Carregando arquivo...\n");

        CopiaTexto* texto = (CopiaTexto*) malloc(sizeof(CopiaTexto)); //declaração da variável que cuidará da cópia do texto base
        texto -> linha = (char**) malloc(sizeof(char*) * (TAMANHO + 1)); //instanciação do atributo linha com malloc (já que é um ponteiro)
        texto -> cap_linhas = TAMANHO + 1;
        texto -> quant_linhas = 0;

		contador_linha = 0;
 		linha = (char *) malloc((TAMANHO + 1) * sizeof(char));

		while(in && fgets(linha, TAMANHO, in)){
			
			if( (quebra_de_linha = strrchr(linha, '\n')) ) *quebra_de_linha = 0;

			printf("linha %03d: '%s'\n", contador_linha + 1, linha);

			// fazemos uma copia do endereço que corresponde ao array de chars 
			// usado para armazenar cada linha lida do arquivo pois a função 'strsep' 
			// modifica o endereço do ponteiro a cada chamada feita a esta função (e 
			// não queremos que 'linha' deixe de apontar para o inicio do array).

			copia_ponteiro_linha = linha;
            texto -> linha[contador_linha] = strdup(copia_ponteiro_linha);
            if(texto -> linha[contador_linha] == NULL) return 1;
            texto -> quant_linhas = contador_linha + 1;

			while( (palavra = meu_strsep(&copia_ponteiro_linha, DELIM)) ){
                if(*palavra == '\0') continue;

				// antes de guardar a palavra em algum tipo de estrutura usada
				// para implementar o índice, será necessário fazer uma copia
				// da mesma, uma vez que o ponteiro 'palavra' aponta para uma 
				// substring dentro da string 'linha', e a cada nova linha lida
				// o conteúdo da linha anterior é sobreescrito.

                normaliza_palavra(palavra);
                indice.insert(indice.estrutura, palavra, contador_linha + 1, &indice.comparacoes_na_construcao, texto);

				//printf("\t\t'%s'\n", palavra);
			}

			contador_linha++;
		}

		printf(">>>>> Arquivo carregado!\n");

        indice.resume(argv[1], argv[2], texto -> quant_linhas, indice.estrutura, &indice.comparacoes_na_construcao);

        menu(indice, texto);

		return 0;
	}

	return 1;
}


//Continuar o EP trabalhando em cima das funções em Lista Sequencial Ordenada e Árvore Binária de Busca

//Etapas faltantes:
// 1. Construir as funções de Árvore e Lista (inserções, buscas, resumos, etc)
// 2. Incluir a contagem de comparações (requisito do EP)
// 3. Construir o main de acordo com a ordem das chamadas de funções