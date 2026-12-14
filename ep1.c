#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TAMANHO 10000
static const char *DELIM = " \t\r\v\f\n,.;:!?\"'()[]{}<>/\\|@#$%^&*+=~`-_";

//Indice genérico para evitar a comparação excessiva se é uma Lista ou Árvore (contém as funções básicas das estruturas)
typedef struct {
    void* estrutura;
    long comparacoes_na_construcao;
    void (*insert)(void *estrutura, char* palavra, int num_linha, long *comps);
    void (*resume)(const char* arquivo, const char* tipo_estrutura, int linhas_total, void *estrutura, long *comps);
    int (*search)(void *estrutura, char* palavra, CopiaTexto *texto, long* comps);
    void (*libera) (void  *estrutura, CopiaTexto* texto); //É necessário?
} IndiceGenerico;

//Estrutura para guardar o texto e armazenar suas principais informações
typedef struct {
    char **linha;
    int quant_linhas;
    int cap_linhas;
} CopiaTexto;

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

}

//Função de Inserção na Lista: deve-se checar se a palavra já existe dentro da estrutura, ou seja, uma busca interna a cada inserção; se a palavra já existir,
//deve-se acessar seu compartimento e aumentar a quantidade de ocorrências dela
void insertWord(ListaSequencialOrd *estrutura, char* palavra, int num_linha, long *comps){

}

void removeWord(ListaSequencialOrd* list, char* word){

}

//Função para soltar as principais informações da Lista
void resumeLista(const char* arquivo, const char* tipo_estrutura, int linhas_total, ListaSequencialOrd *estrutura, long *comps){

}

//FUNÇÕES DA ÁRVORE BINÁRIA DE BUSCA

Arvore* initTree(){
    Arvore* tree = (Arvore*) malloc(sizeof(Arvore));
    if(tree == NULL) return NULL;

    tree -> quant_nos = 0;
    tree -> raiz = NULL;

    return tree;
}

//Função de Inserção na Árvore: deve-se checar se a palavra já existe dentro da estrutura, ou seja, uma busca interna a cada inserção; se a palavra já existir,
//deve-se acessar seu compartimento e aumentar a quantidade de ocorrências dela
void insertTreeWord(Arvore *estrutura, char* palavra, int num_linha, long *comps){

}

//Essa função retornará um objeto EntradaTexto (ou seja, a palavra buscada na estrutura) para que seja obtido suas principais informações
EntradaTexto* binaryTreeSearch(Arvore* arvore, char* palavra, CopiaTexto *texto, long *comps){
    
}

//Função para soltar as principais informações da Árvore
void resumeArvore(const char* arquivo, const char* tipo_estrutura, int linhas_total, Arvore *estrutura, long *comps){

}

//FUNÇÕES DO INDICE GENERICO
//Elas "absorvem" as funções das estruturas, para podermos usar apenas uma variável do tipo IndiceGenerico (funciona como similar a Interface de Java)

static void insertListaGenerico(void *estrutura, char* palavra, int num_linha, long *comps){
    insertWord((ListaSequencialOrd*) estrutura, palavra, num_linha, comps);
}

static void insertArvoreGenerico(void *estrutura, char* palavra, int num_linha, long *comps){
    insertTreeWord((Arvore*) estrutura, palavra, num_linha, comps);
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

			while( (palavra = strsep(&copia_ponteiro_linha, DELIM)) ){
                if(*palavra == '\0') continue;

				// antes de guardar a palavra em algum tipo de estrutura usada
				// para implementar o índice, será necessário fazer uma copia
				// da mesma, uma vez que o ponteiro 'palavra' aponta para uma 
				// substring dentro da string 'linha', e a cada nova linha lida
				// o conteúdo da linha anterior é sobreescrito.

                normaliza_palavra(palavra);

				printf("\t\t'%s'\n", palavra);
			}

			contador_linha++;
		}

		printf(">>>>> Arquivo carregado!\n");

		return 0;
	}

	return 1;
}


//Continuar o EP trabalhando em cima das funções em Lista Sequencial Ordenada e Árvore Binária de Busca

//Etapas faltantes:
// 1. Construir as funções de Árvore e Lista (inserções, buscas, resumos, etc)
// 2. Incluir a contagem de comparações (requisito do EP)
// 3. Construir o main de acordo com a ordem das chamadas de funções