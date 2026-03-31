all: gg

clean:
	rm *.o gg

gg: gg.o RuleManager.o Utilities.o gg.o
	g++ -g3 -o gg gg.o RuleManager.o Utilities.o
	
gg.o: gg.cpp RuleManager.hpp Utilities.hpp
	g++ -g3 -c gg.cpp
	
RuleManager.o: RuleManager.cpp RuleManager.hpp Utilities.hpp
	g++ -g3 -c RuleManager.cpp
	
Utilities.o: Utilities.hpp Utilities.cpp
	g++ -g3 -c Utilities.cpp
