# Nome do executável
TARGET = main

# Compilador
CC = gcc

# Pega TODOS os arquivos .c da pasta
SRCS = $(wildcard *.c)

# Converte .c → .o
OBJS = $(SRCS:.c=.o)

# Regra principal
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Regra genérica
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Limpeza
clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)