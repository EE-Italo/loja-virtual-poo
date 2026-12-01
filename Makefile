# Makefile fino: só chama o CMake
BUILD := build
EXE   := $(BUILD)/demo

.PHONY: all roda verifica limpa

all:
	cmake -S . -B $(BUILD) -DCMAKE_BUILD_TYPE=Debug
	cmake --build $(BUILD)

roda: all
	./$(EXE)

verifica: all
	@./$(EXE) > $(BUILD)/saida.txt
	@ultima=$$(tail -n 1 $(BUILD)/saida.txt); \
	if [ "$$ultima" = "vivos=0" ]; then \
		echo "verifica: OK (portao -Werror passou e a ultima linha e vivos=0)"; \
	else \
		echo "verifica: FALHOU (ultima linha: '$$ultima')"; exit 1; \
	fi

limpa:
	cmake -E rm -rf $(BUILD)
