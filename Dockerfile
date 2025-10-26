# Use Ubuntu 22.04 LTS as base image for x86_64 Linux
FROM ubuntu:22.04

# Set environment variables
ENV DEBIAN_FRONTEND=noninteractive
ENV PYTHONUNBUFFERED=1

# Install system dependencies
RUN apt-get update && apt-get install -y \
    python3 \
    python3-pip \
    python3-dev \
    unixodbc \
    unixodbc-dev \
    libssl-dev \
    libffi-dev \
    build-essential \
    curl \
    wget \
    tcpdump \
    readline-common \
    libreadline-dev \
    bash-completion \
    htop \
    nano \
    vim \
    less \
    bc \
    && rm -rf /var/lib/apt/lists/*

# Create symbolic link for python
RUN ln -s /usr/bin/python3 /usr/bin/python

# Set working directory
WORKDIR /app

# Copy ODBC drivers from ext_libs to the container
COPY ./odbc_drivers/ /lib/x86_64-linux-gnu/

# Set proper permissions for ODBC drivers
RUN chmod +x /lib/x86_64-linux-gnu/*.so

# Copy requirements and install Python dependencies
COPY requirements.txt .
RUN pip3 install --no-cache-dir -r requirements.txt

# Copy the Python script and capture script
COPY main.py .
COPY capture.sh .

# Make capture.sh executable
RUN chmod +x capture.sh

# Configure bash for better terminal experience, if needed interactively
RUN echo 'export HISTSIZE=10000' >> /root/.bashrc && \
    echo 'export HISTFILESIZE=20000' >> /root/.bashrc && \
    echo 'export HISTCONTROL=ignoredups:erasedups' >> /root/.bashrc && \
    echo 'shopt -s histappend' >> /root/.bashrc && \
    echo 'shopt -s checkwinsize' >> /root/.bashrc && \
    echo 'set -o vi' >> /root/.bashrc && \
    echo 'export PS1="\[\033[01;32m\]\u@\h\[\033[00m\]:\[\033[01;34m\]\w\[\033[00m\]\$ "' >> /root/.bashrc

# Note: Running as root to allow tcpdump packet capture
# This is necessary for network packet capture functionality

# The container will run the script and then exit
CMD ["./capture.sh"]
