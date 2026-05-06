# Nome do executável
TARGET = main

# Compilador
CC = gcc

# Flags de compilação


# Flags de link (bibliotecas)
LDFLAGS = -lm

# Pega TODOS os arquivos .c da pasta
SRCS = $(wildcard *.c)

# Converte .c → .o
OBJS = $(SRCS:.c=.o)

# Regra principal
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(LDFLAGS)

# Regra genérica
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Limpeza
clean:
	rm -f $(OBJS) $(TARGET)

# Execução
run: $(TARGET)
	./$(TARGET)