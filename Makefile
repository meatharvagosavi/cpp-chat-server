server: server.cpp
	g++ -std=c++17 -O2 -pthread -o server server.cpp

clean:
	rm -f server
