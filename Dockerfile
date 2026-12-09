FROM ubuntu:24.04 AS dev

WORKDIR /app
RUN apt-get update && apt-get install --no-install-recommends -y locales && rm -rf /var/lib/apt/lists/* \
	&& localedef -i en_US -c -f UTF-8 -A /usr/share/locale/locale.alias en_US.UTF-8
ENV LANG=en_US.utf8

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        clang \
        curl \
        gcc \
        git \
        neovim \
        vim \
        python3 \
        cmake \
        ninja-build \
        clangd \
        clang-format \
        clang-tidy \
        ccache \
        pipx \
        mold \
        doxygen \
        llvm \
        llvm-dev \ 
        graphviz \
        g++ \
        make \
        gdb \
        build-essential

RUN apt-get update && \
    apt-get install -y software-properties-common && \
    add-apt-repository -y ppa:ubuntu-toolchain-r/test && \
    apt-get update && \
    apt-get install -y gcc-16 g++-16


ENV PIPX_HOME=/opt/pipx \
    PIPX_BIN_DIR=/usr/local/bin

RUN pipx install pre-commit

COPY --chmod=755 entrypoint.sh /usr/local/bin/entrypoint.sh
ENTRYPOINT ["/usr/local/bin/entrypoint.sh"]
CMD ["bash"]