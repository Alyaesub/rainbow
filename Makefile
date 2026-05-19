# Compilateur et options
CC      = gcc
CFLAGS  = -Wall -O2
OPENSSL = -I/opt/homebrew/Cellar/openssl@3/3.4.1/include \
          -L/opt/homebrew/Cellar/openssl@3/3.4.1/lib \
          -lssl -lcrypto

# Fichiers source
SRCS    = main.c sha256.c list.c
TARGET  = rainbow

# Règle par défaut — compile le programme
all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS) $(OPENSSL)

# Nettoie les fichiers compilés
clean:
	rm -f $(TARGET)

# Recompile from scratch
re: clean all