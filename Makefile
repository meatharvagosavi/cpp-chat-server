# -static-libstdc++ / -static-libgcc put the C++ runtime inside the binary,
# so it runs in the small debian:bookworm-slim image (whose libstdc++ is older
# than the one GCC 13 compiles against).
server: server.cpp
	g++ -std=c++17 -O2 -pthread -static-libstdc++ -static-libgcc -o server server.cpp

clean:
	rm -f server
