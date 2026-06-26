#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "usuarios.h"

// Vetor global que armazena todos os usuarios do sistema
Usuario usuarios[MAX_USUARIOS];

// Contador total de usuarios 
int totalUsuarios = 0;

// Carrega usuarios do ficheiro "usuarios.txt" para a memória 
void carregarUsuarios(){

    FILE *ficheiro = fopen("usuarios.txt", "r");

    // Se o ficheiro não existir, simplesmente sai da função
    if(ficheiro == NULL){
        return;
    }

    // Lê os dados do ficheiro enquanto houver espaço no vetor
    while(totalUsuarios < MAX_USUARIOS &&
          fscanf(ficheiro, "%d %49s %49s %19s", &usuarios[totalUsuarios].id,

                 usuarios[totalUsuarios].nome,

                 usuarios[totalUsuarios].email,

                 usuarios[totalUsuarios].senha) == 4){

        // Inicializa lista de amigos como vazia
        usuarios[totalUsuarios].amigos = NULL;

        totalUsuarios++;
    }

    fclose(ficheiro);
}

/* Cria uma nova conta de usuário */
void criarConta(){

    Usuario novo;
    int i;
    FILE *ficheiro;

    // Verifica se já atingiu o limite de usuários
    if(totalUsuarios >= MAX_USUARIOS) {

        printf("\nLimite de usuarios atingido!\n");

        return;
    }

    // Lê email do novo usuário
    printf("\nEmail: ");

    scanf("%49s", novo.email);

    // Verifica se o email já existe
    for(i = 0; i < totalUsuarios; i++){

        if(strcmp(usuarios[i].email, novo.email) == 0){

            printf("\nEmail ja esta em uso!\n");

            return;
        }
    }

    // Lê nome do novo usuário
    printf("Nome: ");

    scanf("%49s", novo.nome);

    // Verifica se o nome já existe
    for(i = 0; i < totalUsuarios; i++){

        if(strcmp(usuarios[i].nome, novo.nome) == 0){

            printf("\nNome ja esta em uso!\n");

            return;
        }
    }

    // Define ID automático
    novo.id = totalUsuarios + 1;

    // Lê senha do usuário
    printf("Senha: ");

    scanf("%19s", novo.senha);

    // Inicializa lista de amigos
    novo.amigos = NULL;

    // Adiciona usuário no vetor
    usuarios[totalUsuarios] = novo;

    totalUsuarios++;

    // Abre ficheiro em modo append (acrescentar)
    ficheiro = fopen("usuarios.txt", "a");

    if(ficheiro == NULL) {

        printf("\nErro ao abrir ficheiro!\n");

        return;
    }

    // Guarda novo usuário no ficheiro
    fprintf(ficheiro, "%d %s %s %s\n",

            novo.id,

            novo.nome,

            novo.email,

            novo.senha);

    fclose(ficheiro);

    printf("\nConta criada com sucesso!\n");
}

/* Inicia sessão de um usuário */
int iniciarSessao(){

    char email[50];

    char senha[20];

    int i;

    // Lê email do utilizador
    printf("\nEmail: ");

    scanf("%49s", email);

    // Lê senha do utilizador
    printf("Senha: ");

    scanf("%19s", senha);

    // Procura usuário com email e senha correspondentes
    for(i = 0; i < totalUsuarios; i++){

        if(strcmp(usuarios[i].email, email) == 0 &&

           strcmp(usuarios[i].senha, senha) == 0){

            printf("\nSessao iniciada com sucesso!\n");

            // Retorna índice do usuário logado
            return i;
        }
    }

    // Caso não encontre usuario valido
    printf("\nEmail ou senha incorretos!\n");

    return -1;
}