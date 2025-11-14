CFLAGS=-std=c++11

all: lexer

lexer: lexer.o
	$(CXX) $(CFLAGS) lexer.o -o lexer


stack-vm.o: lexer.h lexer.cpp
	$(CXX) $(CFLAGS) -c lexer.cpp

clean: 
	rm -f *.o lexer