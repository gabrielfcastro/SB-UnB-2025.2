CXX = g++
CXXFLAGS = -g -std=c++17 -Wall
SRCS = tabela_de_ops.cpp tabela_de_simbolos.cpp
OBJS = $(SRCS:.cpp=.o)
TEST_DIR = testes

clean:
	rm -f *.o compilador main_temp.cpp

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: test-fibonacci test-triangulo test-simples

test-fibonacci: $(OBJS)
	@echo "--- Preparando e rodando teste: Fibonacci ---"
	sed 's|std::string nome_arquivo = ".*";|std::string nome_arquivo = "$(TEST_DIR)/fibonacci.asm";|' main.cpp > main_temp.cpp
	$(CXX) $(CXXFLAGS) -o compilador main_temp.cpp $(OBJS)
	./compilador

test-triangulo: $(OBJS)
	@echo "--- Preparando e rodando teste: Area do Triangulo ---"
	sed 's|std::string nome_arquivo = ".*";|std::string nome_arquivo = "$(TEST_DIR)/area_do_triangulo.asm";|' main.cpp > main_temp.cpp
	$(CXX) $(CXXFLAGS) -o compilador main_temp.cpp $(OBJS)
	./compilador

test-simples: $(OBJS)
	@echo "--- Preparando e rodando teste: Simples com Forward Reference ---"
	sed 's|std::string nome_arquivo = ".*";|std::string nome_arquivo = "$(TEST_DIR)/teste_simples.asm";|' main.cpp > main_temp.cpp
	$(CXX) $(CXXFLAGS) -o compilador main_temp.cpp $(OBJS)
	./compilador