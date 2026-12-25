FROM ubuntu:24.04 AS dev

WORKDIR /app
RUN apt-get update && apt-get install --no-install-recommends -y locales && rm -rf /var/lib/apt/lists/* \
	&& localedef -i en_US -c -f UTF-8 -A /usr/share/locale/locale.alias en_US.UTF-8
ENV LANG=en_US.utf8

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        clang \
        curl \
        git \
        neovim \
        vim \
        python3 \
        cmake \
        ninja-build \
        clangd-20 \
        clang-format-20 \
        clang-tidy-20 \
        ccache \
        pipx \
        mold \
        doxygen \
        llvm \
        llvm-dev \
        graphviz \
        build-essential

RUN curl -k -L -o go1.27.5.linux-amd64.tar.gz https://go.dev/dl/go1.27.5.linux-amd64.tar.gz && tar -C /usr/local -xzf go1.27.5.linux-amd64.tar.gz
        

RUN apt-get update && \
    apt-get install -y software-properties-common && \
    add-apt-repository -y ppa:ubuntu-toolchain-r/test && \
    apt-get update && \
    apt-get install -y gcc-16 g++-16

RUN git config --system --add safe.directory /app

ENV PIPX_HOME=/opt/pipx \
    PIPX_BIN_DIR=/usr/local/bin

RUN pipx install pre-commit
RUN curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh -s -- -y --default-toolchain stable

COPY --chmod=755 entrypoint.sh /usr/local/bin/entrypoint.sh
ENTRYPOINT ["/usr/local/bin/entrypoint.sh"]
CMD ["bash"]