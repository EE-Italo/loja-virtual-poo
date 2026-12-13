# Makefile fino: só chama o CMake
#   make            configura e compila os dois front-ends (terminal e janela)
#   make sem-gui    o mesmo com -DLOJA_GUI=OFF: o Qt não é procurado
#   GUI=OFF vale para qualquer alvo:  make GUI=OFF verifica
BUILD  := build
GUI    ?= ON
TERM   := $(BUILD)/loja_terminal
JANELA := $(BUILD)/loja_gui

.PHONY: all sem-gui roda janela verifica nucleo limpa

all:
	cmake -S . -B $(BUILD) -DCMAKE_BUILD_TYPE=Debug -DLOJA_GUI=$(GUI)
	cmake --build $(BUILD)

sem-gui:
	$(MAKE) GUI=OFF all

roda: all
	./$(TERM)

janela: all
	./$(JANELA)

verifica: all
	@./$(TERM) > $(BUILD)/saida.txt
	@ultima=$$(tail -n 1 $(BUILD)/saida.txt); \
	if [ "$$ultima" = "vivos=0" ]; then \
		echo "verifica: OK (portao -Werror passou e a ultima linha e vivos=0)"; \
	else \
		echo "verifica: FALHOU (ultima linha: '$$ultima')"; exit 1; \
	fi
	@if [ "$(GUI)" = "ON" ]; then \
		if [ -f $(JANELA) ] || [ -f $(JANELA).exe ]; then \
			echo "verifica: OK (loja_gui construido)"; \
		else \
			echo "verifica: FALHOU (GUI=ON e loja_gui nao existe)"; exit 1; \
		fi; \
	fi

# A1: nenhum arquivo do núcleo menciona o Qt (nem um Q maiúsculo sequer)
nucleo:
	@if grep -rn "Q" include/loja src/loja; then \
		echo "nucleo: FALHOU (o nucleo menciona Q)"; exit 1; \
	else \
		echo "nucleo: OK (grep por Q em include/loja e src/loja: nada)"; \
	fi

limpa:
	cmake -E rm -rf $(BUILD)
