#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "trie.h"

// Cria um novo nó da Trie
NoTrie* criarNo(){

    int i;

    NoTrie* no = (NoTrie*) malloc(sizeof(NoTrie));

    if(no == NULL) {
      
	    printf("\nErro de memoria alocada !\n");
      
	    exit(1);
    }

    no->fim = 0;

    // Inicializa todos os filhos como NULL
    for(i = 0; i < ALFABETO; i++){
        no->filhos[i] = NULL;
    }

    return no;
}

// Insere uma palavra na Trie
void inserirPalavra(NoTrie *raiz, const char *palavra){

    int i;
    NoTrie *atual = raiz;

    for(i = 0; palavra[i] != '\0'; i++){

        char c = tolower((unsigned char)palavra[i]);

        // Ignora caracteres que não são letras
        if(c < 'a' || c > 'z'){
         
		    continue;
        }

        if(atual == NULL) {
         
		    return;
        }

        {
            int indice = c - 'a';

            // Cria nó se não existir
            if(atual->filhos[indice] == NULL) {
         
		        atual->filhos[indice] = criarNo();
            }

            atual = atual->filhos[indice];
        }
    }

    // Marca fim da palavra
    atual->fim = 1;
}

// Procura uma palavra na Trie
int buscarPalavra(NoTrie *raiz, const char *palavra) {

    int i;
    
	NoTrie *atual = raiz;

    for(i = 0; palavra[i] != '\0'; i++) {

        char c = tolower((unsigned char)palavra[i]);

        // Ignora caracteres não letras
        if(c < 'a' || c > 'z') {
    
	        continue;
        }

        {
            int indice = c - 'a';

            // Se não existir caminho, palavra não existe
            if(atual->filhos[indice] == NULL) {
    
	            return 0;
            }

            atual = atual->filhos[indice];
        }
    }

    // Retorna se é palavra válida
    return (atual != NULL && atual->fim);
}

// Carrega palavras do dicionário para a Trie
void carregarDicionario(NoTrie *raiz) {

    FILE *ficheiro = fopen("dicionario.txt", "r");

    char palavra[100];
    int total = 0;

    if(ficheiro == NULL) {
      
	    printf("\nAviso: dicionario.txt nao encontrado!\n");
      
	    return;
    }

    while(fscanf(ficheiro, "%99s", palavra) == 1) {
      
	    inserirPalavra(raiz, palavra);
      
	    total++;
    }

    fclose(ficheiro);
}

// Libera memória da Trie
void liberarTrie(NoTrie *raiz) {

    int i;

    if(raiz == NULL) {
      
	    return;
    }

    // Libera recursivamente os filhos
    for(i = 0; i < ALFABETO; i++) {
      
	    liberarTrie(raiz->filhos[i]);
    }

    free(raiz);
}

// Avalia erros ortográficos em um ficheiro
void avaliarErros(NoTrie *raiz) {

    FILE *ficheiro;
    
	char nomeFicheiro[100];
    
	char palavra[100];
    
	int linha = 1;
    
	int totalErros = 0;
    
	int car;
    
	int pos;

    printf("\nNome do ficheiro: ");
    scanf("%99s", nomeFicheiro);

    ficheiro = fopen(nomeFicheiro, "r");

    if(ficheiro == NULL){
    
	    printf("\nFicheiro nao encontrado!\n");
    
	    return;
    }

    printf("\n===== ERROS ENCONTRADOS =====\n");

    while(1){

        pos = 0;

        car = fgetc(ficheiro);

        if(car == EOF){
            break;
        }

        // Conta linhas
        if(car == '\n'){
            linha++;
            continue;
        }

        // Lê uma palavra ignorando símbolos
        while(car != EOF &&
              car != '\n' &&
              car != ' ' &&
              car != '\t' &&
              car != ',' &&
              car != '.' &&
              car != '!' &&
              car != '?' &&
              car != ';' &&
              car != ':' &&
              car != '"' &&
              car != '\'' &&
              car != '(' &&
              car != ')' &&
              car != '-' &&
              car != '_'){

            if(pos < 99){
                palavra[pos++] = (char)car;
            }

            car = fgetc(ficheiro);
        }

        if(pos > 0){

            palavra[pos] = '\0';

            // Verifica se a palavra existe no dicionário
            if(!buscarPalavra(raiz, palavra)) {
          
		        printf("Linha %d: \"%s\"\n", linha, palavra);
          
		        totalErros++;
          
		    }
        }

        if(car == '\n'){
            linha++;
        }
    }

    fclose(ficheiro);

    // mostra o resultado final 
    if(totalErros == 0){
        
		printf("\nNenhum erro encontrado!\n");
    } 
    else{
        
		printf("\nTotal de erros: %d\n", totalErros);
    }
}