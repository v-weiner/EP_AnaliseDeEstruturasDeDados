#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TAMANHO 10000
static const char *DELIM = " \t\r\v\f\n,.;:!?\"'()[]{}<>/\\|@#$%^&*+=~`-_";

typedef struct {
    char **linha;
    int quant_linhas;
    int cap_linhas;
} CopiaTexto;

typedef struct {
    char *palavra;     
    int ocorrencias; 
    int *linhas;       
    int nLinhas;
    int capLinhas;
} EntradaTexto;

typedef struct {
    EntradaTexto *palavras;
    int quant_palavras;
    int cap;
} ListaSequencialOrd;

typedef struct No_{
    EntradaTexto *no;
    struct No_ *esquerda, *direita;
} No;

typedef struct {
    No *raiz;
    int quant_nos;
} Arvore;

//Funções da Lista Sequencial Ordenada

ListaSequencialOrd* initList(){
    ListaSequencialOrd* list = (ListaSequencialOrd*) malloc(sizeof(ListaSequencialOrd));
    if(list == NULL) return NULL;

    list -> cap = TAMANHO;
    list -> quant_palavras = 0;

    return list;
}

int binarySearch(ListaSequencialOrd* list){

}

void insertWord(ListaSequencialOrd* list, char* word){

}

void removeWord(ListaSequencialOrd* list, char* word){

}

//Funções da Árvore Binária de Busca

Arvore* initTree(){
    Arvore* tree = (Arvore*) malloc(sizeof(Arvore));
    if(tree == NULL) return NULL;

    tree -> quant_nos = 0;
    tree -> raiz = NULL;

    return tree;
}

No* binaryTreeSearch(Arvore* tree, char* word){
    
}


char* normaliza_palavra(char* palavra){
    if(palavra == NULL) return NULL;

    for(int i = 0; palavra[i] != '\0'; i++){
        palavra[i] = (char) tolower((unsigned char) palavra[i]);
    }

    return palavra;
}

int main(int argc, char ** argv){

	FILE * in;
	char * linha;
	char * copia_ponteiro_linha;
	char * quebra_de_linha;
	char * palavra;	
	int contador_linha;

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

				printf("\t\t'%s'\n", palavra);
			}

			contador_linha++;
		}

		printf(">>>>> Arquivo carregado!\n");

		return 0;
	}

	return 1;
}


//Continuar o EP trabalhando em cima da inserção em Lista Ordenada e Árvore Binária de Busca