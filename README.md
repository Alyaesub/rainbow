# Rainbow Table — Module C

Implémentation d'une rainbow table en C pour retrouver des mots de passe à partir de leurs hashs SHA256.  
Utilise le fichier du leak **RockYou** (~14 millions de mots de passe) comme base de données.

---

## Fonctionnement

1. Le programme lit `rockyou.txt` ligne par ligne
2. Calcule le SHA256 de chaque mot de passe
3. Stocke tout dans une liste doublement chaînée `(hash → mot de passe)`
4. Cherche le ou les hashs donnés en argument et retourne le mot de passe correspondant

---

## Structure du projet

```
rainbow/
├── main.c       — point d'entrée, arguments, boucle principale
├── sha256.h     — déclaration de compute_sha256
├── sha256.c     — implémentation SHA256 via OpenSSL (API EVP)
├── list.h       — déclaration de la liste doublement chaînée
├── list.c       — implémentation de la liste (create, append, search, free)
├── Makefile     — raccourcis de compilation
└── Dockerfile   — containerisation du programme
```

---

## Prérequis

- `gcc`
- `OpenSSL 3.x` — installable via Homebrew : `brew install openssl`
- `Docker` (optionnel)

---

## Compilation

```bash
make        # compile le programme
make clean  # supprime le binaire
make re     # recompile from scratch
```

---

## Utilisation

```bash
./rainbow <fichier> <hash1> [hash2] [hash3] ...
```

Générer le SHA256 d'un mot de passe pour tester :

```bash
echo -n "password" | openssl dgst -sha256
```

Exemple avec un hash :

```bash
./rainbow rockyou.txt 5e884898da28047151d0e56f8dc6292773603d0d6aabbdd62a11ef721d1542d8
```

Exemple avec plusieurs hashs :

```bash
./rainbow rockyou.txt \
    5e884898da28047151d0e56f8dc6292773603d0d6aabbdd62a11ef721d1542d8 \
    8d969eef6ecad3c29a3a629280e686cf0c3f5d5a86aff3ca12020c923adc6c92
```

---

## Docker

Construire l'image :

```bash
docker build -t rainbow .
```

Lancer le programme (rockyou.txt monté depuis la machine hôte) :

```bash
docker run --rm \
    -v $(pwd)/rockyou.txt:/app/rockyou.txt \
    rainbow /app/rockyou.txt \
    5e884898da28047151d0e56f8dc6292773603d0d6aabbdd62a11ef721d1542d8
```

---

## Concepts C utilisés

| Concept                  | Où                                         |
| ------------------------ | ------------------------------------------ |
| `argc` / `argv`          | Lecture des arguments en ligne de commande |
| `fopen` / `fgets`        | Lecture du fichier RockYou                 |
| `struct`                 | Modélisation des nœuds et de la liste      |
| Pointeurs                | Accès et manipulation des nœuds            |
| `malloc` / `free`        | Gestion manuelle de la mémoire             |
| Liste doublement chaînée | Stockage des entrées `hash → password`     |
| SHA256 / OpenSSL EVP     | Calcul des hashs                           |
