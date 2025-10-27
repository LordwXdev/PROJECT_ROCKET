# Nom de l'exécutable
EXEC = main

# Compilateur
CC = gcc

# Options de compilation
CFLAGS = -Wall -Wextra -std=c11

# Fichiers sources (.c)
SRC = main.c rocket.c search.c menu.c

# Fichiers objets (.o)
OBJ = $(SRC:.c=.o)

# Fichiers d'en-tête (.h)
HEADERS = rocket.h search.h menu.h

# Règle par défaut
all: $(EXEC)

# Edition de liens
$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC)

# Compilation des .c en .o
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage des fichiers objets
clean:
	rm -f $(OBJ)

# Nettoyage complet (objets + exécutable)
fclean: clean
	rm -f $(EXEC)

# Recompilation complète
re: fclean all

# Empêche make de confondre avec des fichiers du même nom
.PHONY: all clean fclean re
