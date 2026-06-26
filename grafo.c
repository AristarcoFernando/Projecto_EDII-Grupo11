#include <stdio.h>
#include <stdlib.h>
#include "usuarios.h"
#include "grafo.h"

// Adiciona amizade entre dois usuarios ( u1 e u2 )
void adicionarAmigo(int u1, int u2){

    Amigo *novo;
  
    Amigo *novo2;

    // Verifica se o segundo usuario existe
    if(u2 < 0 || u2 >= totalUsuarios) {
        printf("\nUsuario nao existe!\n");
        return;
    }

    // Não permite adcionar a si mesmo
    if(u1 == u2) {
        printf("\nNao pode adicionar a si mesmo!\n");
        return;
    }

    // Verifica se já são amigos
    if(saoAmigos(u1, u2)) {
        printf("\nJa sao amigos!\n");
        return;
    }

    // Cria ligação u1 -> u2
    novo = (Amigo*) malloc(sizeof(Amigo));
	novo->id = u2;
	novo->prox = usuarios[u1].amigos;
	usuarios[u1].amigos = novo;

    
	// Cria ligação u2 -> u1 
    novo2 = (Amigo*) malloc(sizeof(Amigo));
	novo2->id = u1;
	novo2->prox = usuarios[u2].amigos;
	usuarios[u2].amigos = novo2;
    printf("\nAmizade adicionada!\n");
}

// Mostra lista de amigos de um usuario 
void mostrarAmigos(int id) {

    Amigo *aux = usuarios[id].amigos;

     printf("\n===== AMIGOS =====\n");

    // Se não tiver amigos
    if(aux == NULL) {
       
	    printf("Nenhum amigo encontrado!\n");
       
	    return;
    }

    // Percorre a lista de amigos
    while(aux != NULL) {
        
		printf("%d - %s\n",usuarios[aux->id].id, usuarios[aux->id].nome);

        aux = aux->prox;
    }
}

// Verifica se dois usuarios são amigos
int saoAmigos(int u1, int u2) {

    Amigo *aux = usuarios[u1].amigos;

    // Percorre lista de amigos do usario ( u1 )
    while(aux != NULL) {

        if(aux->id == u2) {
    
	        return 1; // são amigos
        }

        aux = aux->prox;
    }

    return 0; // não são amigos
}