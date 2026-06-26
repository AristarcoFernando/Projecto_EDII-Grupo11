
#include <stdio.h>
#include <stdlib.h>
#include "usuarios.c"
#include "grafo.c"
#include "chat.c"
#include "trie.c"


void limparTela(){
    system("cls");
}


void pausar(){
    printf("\n  Pressione ENTER para continuar...");
    fflush(stdin);
    getchar();
}

int main(int argc, char *argv[]) {

    // Carrega os usuarios do sistema
    carregarUsuarios();

    // Cria a trie (dicionario de palavras)
    NoTrie *dicionario = criarNo();
    carregarDicionario(dicionario);

    int opcao;
    int usuarioLogado = -1;

    do {

        limparTela();

        // Menu principal do sistema
        printf("====================================\n");
        
		printf("         REDE SOCIAL\n");
        
		printf("====================================\n\n");

        
		printf("  1. Criar conta\n");
        
		printf("  2. Iniciar sessao\n");
        
		printf("  0. Sair\n\n");

        printf("------------------------------------\n");
        
		printf("  Opcao: ");
        
		scanf("%d", &opcao);

        switch(opcao) {

            case 1:
                limparTela();

                // Criar nova conta de usuario
                criarConta();

                pausar();
                break;

            case 2:
                limparTela();

                // Fazer login do usuario
                usuarioLogado = iniciarSessao();

                if(usuarioLogado != -1){

                    int menu;

                    do {

                        limparTela();

                        // Menu principal após login no sistema
                        printf("====================================\n");
        
		                printf("         MENU PRINCIPAL\n");
        
		                printf("====================================\n\n");

                        printf("  1. Ver amigos\n");
        
		                printf("  2. Adicionar amigos\n");
        
		                printf("  3. Chat\n");
        
		                printf("  4. Avaliar erros\n");
        
		                printf("  0. Terminar sessao\n\n");


                        printf("------------------------------------\n");

                        printf("  Opcao: ");

                        scanf("%d", &menu);

                        switch(menu){

                            case 1:
                                limparTela();

                                // Mostrar lista de amigos
                                mostrarAmigos(usuarioLogado);

                                pausar();
                                break;

                            case 2: {

                                limparTela();

                                // Mostrar todos os usuarios
                                printf("====================================\n");

                                printf("          USUARIOS\n");

                                printf("====================================\n\n");

                                int i;
                                for(i = 0; i < totalUsuarios; i++) {
                                    printf("  %d - %s\n",

                                           usuarios[i].id,

                                           usuarios[i].nome);
                                }

                                int amigo;

                                // Escolher amigo para adicionar
                                printf("\n  ID do amigo: ");

                                scanf("%d", &amigo);

                                adicionarAmigo(usuarioLogado, amigo - 1);

                                pausar();
                                break;
                            }

                            case 3: {

                                int sub;

                                do {

                                    limparTela();

                                    // Menu do chat 
                                    printf("====================================\n");

                                    printf("             CHAT\n");

                                    printf("====================================\n\n");

                                    printf("  1. Enviar mensagem\n");

                                    printf("  2. Ver mensagens\n");

                                    printf("  3. Enviar ficheiro\n");

                                    printf("  0. Sair\n\n");

                                    printf("------------------------------------\n");

                                    printf("  Opcao: ");

                                    scanf("%d", &sub);

                                    switch(sub) {

                                        case 1:
                                            limparTela();

                                            // Enviar mensagem
                                            enviarMensagem(usuarioLogado);

                                            pausar();
                                            break;

                                        case 2:
                                            limparTela();

                                            // Ver mensagens recebidas
                                            verMensagem(usuarioLogado);

                                            pausar();
                                            break;

                                        case 3:
                                            limparTela();

                                            // Enviar ficheiro
                                            enviarFicheiro(usuarioLogado);

                                            pausar();
                                            break;

                                        case 0:
                                            break;

                                        default:
                                            printf("\n  Opcao invalida!\n");
                                            pausar();
                                    }

                                } while(sub != 0);

                                break;
                            }

                            case 4:
                                limparTela();

                                // Avaliar erros de escrita usando a trie
                                avaliarErros(dicionario);

                                pausar();
                                break;

                            case 0:
                                printf("\n  Sessao terminada!\n");

                                pausar();

                                break;

                            default:

                                printf("\n  Opcao invalida!\n");

                                pausar();
                        }

                    } while(menu != 0);
                } else {
                    pausar();
                }

                break;

            case 0:
                printf("\n  Encerrando sistema...\n");

                break;

            default:

                printf("\n  Opcao invalida!\n");

                pausar();
        }

    } while(opcao != 0);

    // Libera memOria da trie
    liberarTrie(dicionario);

    return 0;
}