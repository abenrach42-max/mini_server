Pour creer un mini serveur il faut savoir comment manipuler les sockets

pour cela on va voir etape par etape comment ca fonctionne

1. On doit initialiser un socket (avec la fonction socket) sachant que sous linux socket renvoie un int et c'est un descripteur de fichier (fd) donc
   cette fonction renvoie -1 si elle fail sinon 0 si c'est bon.
   Le 1er parametre correspond au type d'ip (ipv4 ou ipv6), le 2eme parametre correspond a la type utiliser, comment acheminement se fait (TCP ou UDP) et le dernier est le protocol (0 pour laisser le systeme choisir)

2. Ensuite on doit definir l'addr de notre serveur, pour ma part j'ai utiliser la struct addrinfo avec la fonction getaddrinfo, qui permet de gerer tout les cas possible
   et ca evite de faire des cast dans un bind etc... toute les info sont stocker dans la struct addrinfo (oublier de la free si vous utiliser un pointeur elle a une fonction
   speciale pour ca vu que c'est une struct freeaddrinfo)

3. Ensuite on utilise la fonction bind, elle sert a associer une adresse IP a un port sans cela on ne saurait pas sur quelle port se rediriger, elle fixe l'adresse et le port 
   d'écoute afin que les clients sachent où joindre le service, le 1er parametre correspond au descripteur de fichier socket de notre serveur, le 2eme parametre correspond au 
   au info de notre socket (addr) qui attend un parametre de type sockaddr *, et le dernier a la taille de cette addr.

4. Il faut utiliser la fonction listen() qui permet de mettre un à placer un socket réseau en mode passif (écoute) afin qu'il puisse recevoir des demandes de connexion 
   entrantes de la part de clients (un peu comme dans une liste d'attente).

5. Utiliser la requete accept pour accepter une connexion client, elle permet à un serveur d'accepter une connexion entrante initiée par un client et renvoie
   un nouvelle fd (fd_client)





source : IONOS, RFC 1459, RFC 2810, RFC 2811, RFC 2812, RFC 2813, RFC 7194 (la plus interessante), man et docs, gemini