# https://hub.docker.com/_/gcc
FROM gcc:latest

# Create app directory
RUN mkdir -p /usr/src/ft_containers
WORKDIR /usr/src/ft_containers

# Copy source files
COPY . /usr/src/ft_containers

# Compile
RUN make

# Run
CMD ["./ft_containers"]
