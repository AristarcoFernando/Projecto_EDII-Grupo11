#ifndef USUARIOS_H
#define USUARIOS_H

// Número maximo de usuarios 
#define MAX_USUARIOS 100

// Estrutura que representa um amigo 
typedef struct Amigo {
 
    int id;                // ID do amigo
 
    struct Amigo *prox;    // Próximo amigo na lista

} Amigo;

// Tipo usuario
typedef struct Usuario {

    int id;           // Identificador unico do usuario

    char nome[50];        
   
    char email[50];       
   
    char senha[20];   

    Amigo *amigos;        // Lista de amigos ( em lista ligada simples)

} Usuario;

// Variaveis globais (definidas em usuarios.c)
extern Usuario usuarios[MAX_USUARIOS];
extern int totalUsuarios;

// Funções principais do sistema
void criarConta();          
int iniciarSessao();        
void carregarUsuarios();   

#endif