#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "usuarios.h"
#include "grafo.h"

// Enviar mensagem para um amigo
void enviarMensagem(int remetente){

    int destino;
    
	char mensagem[200];

    printf("\nID do amigo: ");
    
	scanf("%d", &destino);

    destino--; // ajusta para indice ( e começa em 0 )

    // verificar se são amigos no grafo
    if(!saoAmigos(remetente, destino)){
    
	    printf("\nVoce nao pode conversar com esse usuario!\n");
    
	    return;
    }

    printf("Mensagem: ");
    
	scanf(" %[^\n]", mensagem); // ler a frase completa

    char nomeFicheiro[50];

    // cria nome do ficheiro do chat ( conversa )
    sprintf(nomeFicheiro,     "chat_%d_%d.txt", remetente + 1, destino + 1);

    // abre ficheiro em modo append
    FILE *ficheiro = fopen(nomeFicheiro, "a");

    // escreve mensagem no formato "nome: mensagem"
    fprintf(ficheiro,"%s: %s\n", usuarios[remetente].nome, mensagem);

    fclose(ficheiro);

    printf("\nMensagem enviada!\n");
}

// Ver mensagens entre utilizadores/usuarios
void verMensagem(int usuario) {

    int amigo;
   
    char linha[300];
   
    char nomeFicheiro1[50];
   
    char nomeFicheiro2[50];

    printf("\nID do amigo: ");
    scanf("%d", &amigo);
    amigo--; // ajusta indice

    
	// verifica amizade
    if(!saoAmigos(usuario, amigo)){
        printf("\nVoce nao pode ver mensagens desse usuario!\n");
        return;
    }

    
	// ficheiros nos dois sentidos do chat
    sprintf(nomeFicheiro1, "chat_%d_%d.txt", usuario + 1, amigo + 1);
    
	sprintf(nomeFicheiro2, "chat_%d_%d.txt", amigo + 1, usuario + 1);

    printf("\n===== MENSAGENS =====\n");

    // abre chat na direção ( usuario -> amigo )
    FILE *ficheiro = fopen(nomeFicheiro1, "r");
    if(ficheiro != NULL) {
    
	    while(fgets(linha, sizeof(linha), ficheiro)){
            printf("%s", linha);
    
	    }
    
	    fclose(ficheiro);
    }

    // abre chat na direção ( amigo -> usuario )
    ficheiro = fopen(nomeFicheiro2, "r");
    if(ficheiro != NULL){
    
	    while(fgets(linha, sizeof(linha), ficheiro)){
            printf("%s", linha);
        }
    
	    fclose(ficheiro);
    }

    printf("\n=====================\n");
}

// Enviar ficheiro para amigo
void enviarFicheiro(int remetente){

    int destino;
    
	char caminhoOrigem[260];
    
	char nomeArquivo[260];
    
	char nomeDestino[300];
    
	char chatLog[50];
    
	int byte;
    
	long totalBytes = 0;
    
	int i, j;

    printf("\nID do amigo: ");
    
	scanf("%d", &destino);

    destino--; // ajusta indice

    // verificar amizade
    if(!saoAmigos(remetente, destino)){
    
	    printf("\nVoce nao pode enviar ficheiro para esse usuario!\n");
    
	    return;
    }

	printf("Caminho do ficheiro: ");
    
	scanf(" %[^\n]", caminhoOrigem);



    // abre ficheiro original em binario
    FILE *origem = fopen(caminhoOrigem, "rb");
    if(origem == NULL) {
        printf("\nFicheiro nao encontrado ou nao pode ser aberto!\n");
        return;
    }



    // extrai nome do ficheiro do caminho completo
    for(i = strlen(caminhoOrigem) - 1; i >= 0; i--) {
        if(caminhoOrigem[i] == '\\' || caminhoOrigem[i] == '/'){
            i++;
            break;
        }
    }
    if(i < 0) i = 0;



    // copia nome do ficheiro
    for(j = 0; caminhoOrigem[i] != '\0'; i++, j++){
        nomeArquivo[j] = caminhoOrigem[i];
    }
    nomeArquivo[j] = '\0';



    // cria nome do ficheiro de destino no chat
    sprintf(nomeDestino, "chat_%d_%d_%s", remetente + 1, destino + 1, nomeArquivo);



    // cria ficheiro de destino
    FILE *dest = fopen(nomeDestino, "wb");
    if(dest == NULL) {
        printf("\nErro ao criar ficheiro de destino!\n");
        fclose(origem);
        return;
    }



    // copia byte a byte
    while((byte = fgetc(origem)) != EOF){
        fputc(byte, dest);
        totalBytes++;
    }

    fclose(origem);
    
	fclose(dest);



    // regista envio no log do chat
    sprintf(chatLog, "chat_%d_%d.txt", remetente + 1, destino + 1);
    FILE *log = fopen(chatLog, "a");

    fprintf(log, "%s enviou o ficheiro: %s (%ld bytes)\n",
		    usuarios[remetente].nome,
		    nomeArquivo,
		    totalBytes);

    fclose(log);

    printf("\nFicheiro '%s' enviado com sucesso! (%ld bytes)\n", nomeArquivo, totalBytes);

}