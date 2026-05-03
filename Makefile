TARGET = httpServer

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Isrc
# Dodajemy bibliotekę Winsock dla Linkera
LIBS = -lws2_32

SRC_DIR = src
BIN_DIR = bin

SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJ = $(SOURCES:$(SRC_DIR)/%.cpp=$(BIN_DIR)/%.o)

ifeq ($(OS),Windows_NT)
    # Używamy shella cmd, aby komendy mkdir/rm działały przewidywalnie
    MKDIR = if not exist $(BIN_DIR) mkdir $(BIN_DIR)
    RM = if exist $(BIN_DIR) rd /s /q $(BIN_DIR)
    EXE = .exe
else
    MKDIR = mkdir -p $(BIN_DIR)
    RM = rm -rf $(BIN_DIR)
    EXE =
endif

all: setup $(BIN_DIR)/$(TARGET)$(EXE)

setup:
	@$(MKDIR)

# KLUCZOWA ZMIANA: Dodano $(LIBS) na końcu
$(BIN_DIR)/$(TARGET)$(EXE): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

$(BIN_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	@$(RM)

.PHONY: all setup clean
