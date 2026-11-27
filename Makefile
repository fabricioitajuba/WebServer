CC = cc
CFLAGS = -Wall -Wextra -O2 -I.
SRCS = main.c mongoose.c
TARGET = servidor

# Detecta Windows para linkar a biblioteca Winsock e usar .exe
ifeq ($(OS),Windows_NT)
	LDFLAGS = -lws2_32
	TARGET := $(TARGET).exe
	RM = del /Q
	RUN = $(TARGET)
else
	LDFLAGS =
	RM = rm -f
	RUN = ./$(TARGET)
endif

# Regra padrão (executada ao digitar apenas "make")
all: $(TARGET)

$(TARGET): $(SRCS) mongoose.h
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

# Compila e executa o servidor ("make run")
run: all
	$(RUN)

# Remove o executável gerado ("make clean")
clean:
	$(RM) $(TARGET)

.PHONY: all run clean
