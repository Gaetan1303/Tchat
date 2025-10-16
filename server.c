#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define SERVER_PORT 3001
#define MAX_CONNECTIONS 5 // Taille de la queue pour listen()

// Fonction pour gérer la communication avec un client
void handle_client(int client_fd, const char* client_ip) {
    char buffer[BUFSIZ];
    ssize_t bytes_received;

    printf("\n Client connecté depuis : %s\n", client_ip);

    // Boucle de réception et d'envoi
    while(1) {
        memset(buffer, 0, BUFSIZ); // Nettoyer le buffer
        
        // RECV : Réception du message du client
        bytes_received = recv(client_fd, buffer, BUFSIZ - 1, 0); 
        
        if (bytes_received == 0) {
            // Déconnexion propre du client
            printf(" Client %s déconnecté.\n", client_ip);
            break;
        } else if (bytes_received == -1) {
            // Erreur de réception
            perror("recv");
            break;
        }

        printf(" Message reçu de %s: %s", client_ip, buffer);

        // SEND : Envoyer une réponse au client
        const char *response_msg = "Message bien reçu par le serveur.\n";
        if (send(client_fd, response_msg, strlen(response_msg), 0) == -1) {
            perror("send");
            break;
        }
    }

    // Fermeture du socket client
    close(client_fd);
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    
    // 1. SOCKET : Création du socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) { perror("socket"); return EXIT_FAILURE; }

    // Option pour réutiliser le port immédiatement après la fermeture
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Configuration de l'adresse du serveur
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Écouter sur toutes les interfaces
    server_addr.sin_port = htons(SERVER_PORT);

    // 2. BIND : Liaison du socket à l'adresse et au port
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind"); close(server_fd); return EXIT_FAILURE;
    }

    // 3. LISTEN : Mise en écoute du socket
    if (listen(server_fd, MAX_CONNECTIONS) == -1) {
        perror("listen"); close(server_fd); return EXIT_FAILURE;
    }

    printf("Server en écoute sur le port %d...\n", SERVER_PORT);

    // Boucle principale d'acceptation de clients
    while(1) {
        printf("\n\n... En attente de connexion client (accept() bloquant) ...\n");
        
        // 4. ACCEPT : Attente et acceptation d'une nouvelle connexion
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
        if (client_fd == -1) {
            perror("accept");
            continue; // Passer à l'itération suivante
        }

        // Récupérer l'adresse IP du client pour l'affichage
        char *client_ip = inet_ntoa(client_addr.sin_addr);

        // Gérer le client (ici, sans multithreading pour la simplicité, mais bloquant)
        handle_client(client_fd, client_ip);
    }

    // Fermeture du socket serveur (jamais atteint dans cette boucle infinie)
    close(server_fd);
    return EXIT_SUCCESS;
}