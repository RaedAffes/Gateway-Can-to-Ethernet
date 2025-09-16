CXX = g++
CXXFLAGS = -pthread -std=c++11

all: can_app ethernet_app gateway_app

can_app: can_app.cpp shared_memory.cpp
	$(CXX) $(CXXFLAGS) -o can_app can_app.cpp shared_memory.cpp

ethernet_app: ethernet_app.cpp shared_memory.cpp
	$(CXX) $(CXXFLAGS) -o ethernet_app ethernet_app.cpp shared_memory.cpp 

gateway_app: gateway_app.cpp shared_memory.cpp
	$(CXX) $(CXXFLAGS) -o gateway_app gateway_app.cpp shared_memory.cpp

clean:
	rm -f can_app ethernet_app gateway_app
