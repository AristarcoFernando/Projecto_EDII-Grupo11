
#ifndef TRIE_H
#define TRIE_H

#define ALFABETO 26  // Tamanho do alfabeto 

// Estrutura de um nó da Trie
typedef struct NoTrie {

    struct NoTrie *filhos[ALFABETO]; // Ponteiros para os filhos 
  
    int fim; // Indica termino de uma palavra
}
 NoTrie;

// Cria um novo nó da Trie
NoTrie* criarNo();

// Insere uma palavra na Trie
void inserirPalavra(NoTrie *raiz, const char *palavra);

// Procura uma palavra na Trie (retorna 1 se existir, 0 caso contrario )
int buscarPalavra(NoTrie *raiz, const char *palavra);

// Carrega o dicionario de palavras para a Trie
void carregarDicionario(NoTrie *raiz);

// Libera toda a memoria usada pela Trie
void liberarTrie(NoTrie *raiz);

// Avalia erros ortográficos num ficheiro usando a Trie
void avaliarErros(NoTrie *raiz);

#endif