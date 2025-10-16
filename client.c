#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#define SERVER_PORT 3001
#define SERVER_IP "127.0.0.1" // IP locale pour les tests

int main() {
    int client_fd;
    struct sockaddr_in server_addr;
    char buffer[BUFSIZ];
    
    // 1. SOCKET : Création du socket client
    client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd == -1) { perror("socket"); return EXIT_FAILURE; }

    // Configuration de l'adresse du serveur
    server_addr.sin_family = AF_INET;
    // Conversion de l'adresse IP du serveur (string)
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP); 
    server_addr.sin_port = htons(SERVER_PORT);

    // 2. CONNECT : Connexion au serveur
    if (connect(client_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect"); close(client_fd); return EXIT_FAILURE;
    }

    printf(" Connecté au serveur %s:%d\n", SERVER_IP, SERVER_PORT);
    
    // Boucle d'envoi de messages
    while(1) {
        // Demander un message à l'utilisateur
        printf("\nEntrez un message à envoyer (ou 'exit' pour quitter) : \n> ");
        if (fgets(buffer, BUFSIZ, stdin) == NULL) {
            break; // Sortir si EOF
        }

        // Vérifier si l'utilisateur veut quitter
        if (strcmp(buffer, "exit\n") == 0) {
            break;
        }

        // SEND : Envoi du message au serveur
        if (send(client_fd, buffer, strlen(buffer), 0) == -1) {
            perror("send"); break;
        }
        
        printf(" Message envoyé. Attente de la réponse du serveur...\n");

        // RECV : Réception de la réponse du serveur
        memset(buffer, 0, BUFSIZ); // Nettoyer le buffer
        ssize_t bytes_received = recv(client_fd, buffer, BUFSIZ - 1, 0);

        if (bytes_received > 0) {
            printf(" Réponse du serveur: %s", buffer);
        } else if (bytes_received == 0) {
            printf(" Le serveur a fermé la connexion.\n");
            break;
        } else {
            perror("recv");
            break;
        }
    }

    // Fermeture du socket client
    printf("\n Fermeture de la connexion client.\n");
    close(client_fd);
    return EXIT_SUCCESS;
}