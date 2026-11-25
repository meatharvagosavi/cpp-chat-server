# Stage 1: build the C++ binary
FROM gcc:13 AS build
WORKDIR /app
COPY server.cpp Makefile ./
RUN make

# Stage 2: small image that only runs the binary
FROM debian:bookworm-slim
COPY --from=build /app/server /usr/local/bin/server
EXPOSE 8080
CMD ["server", "8080"]
