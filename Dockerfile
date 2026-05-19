# Image de base Linux Ubuntu minimal
FROM ubuntu:22.04

# Installer gcc et OpenSSL
RUN apt-get update && apt-get install -y \
  gcc \
  libssl-dev \
  && rm -rf /var/lib/apt/lists/*

# Créer un dossier de travail dans le conteneur
WORKDIR /app

# Copier les fichiers source
COPY main.c sha256.h sha256.c list.h list.c ./

# Compiler le programme
RUN gcc -O2 -o rainbow main.c sha256.c list.c -lssl -lcrypto

# Commande par défaut
ENTRYPOINT ["./rainbow"]