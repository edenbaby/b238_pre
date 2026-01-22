# Use Ubuntu as base image for C++ development
FROM ubuntu:22.04

# Install C++ development tools
RUN apt-get update && apt-get install -y \
    g++ \
    make \
    gdb \
    vim \
    && rm -rf /var/lib/apt/lists/*

# Set working directory
WORKDIR /workspace

# Copy project files
COPY . /workspace/

# Default to bash shell
CMD ["/bin/bash"]