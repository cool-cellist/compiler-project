CXXFLAGS = -std=c++17

main: temp/token.o temp/expr.o temp/scanner.o temp/astprinter.o temp/parser.o main.cpp
	g++ $(CXXFLAGS) -o main temp/token.o temp/expr.o temp/scanner.o temp/astprinter.o temp/parser.o main.cpp

temp/astprinter.o: ast/astprinter.cpp
	mkdir -p temp
	g++ $(CXXFLAGS) -c ast/astprinter.cpp -o temp/astprinter.o

temp/expr.o: expr/expr.cpp
	mkdir -p temp
	g++ $(CXXFLAGS) -c expr/expr.cpp -o temp/expr.o

temp/scanner.o: scanner/scanner.cpp
	mkdir -p temp
	g++ $(CXXFLAGS) -c scanner/scanner.cpp -o temp/scanner.o

temp/token.o: token/token.cpp
	mkdir -p temp
	g++ $(CXXFLAGS) -c token/token.cpp -o temp/token.o

temp/parser.o: parser/parser.cpp
	mkdir -p temp
	g++ $(CXXFLAGS) -c parser/parser.cpp -o temp/parser.o

clean: temp
	rm -rf temp
	rm -f main

run: 
	./main