# Motivation

One of the goals of this project is to ensure that this project can be worked on for a long period of time. A person should be able to work on this project, take a break or switch focus, and come back to the project and have it running in a minimal amount of time.

# Method


We achieve this via our `Dockerfile` and `.devcontainer.json`. Within our `Dockerfile`, we specify that we are using `ubuntu:24.04` and we install

```
clang
curl
gcc
git
neovim
vim
python3
cmake
ninja-build
clangd
clang-format
clang-tidy
ccache
pipx
mold
doxygen
llvm
llvm-dev 
graphviz
g++
make
gdb
build-essential
```

Within our `.devcontainer.json` file, we ensure the hosts `.gitconfig` file exists via


- `cp /tmp/host.gitconfig ~/.gitconfig`
- `source=${localEnv:HOME}/.gitconfig,target=/root/.gitconfig,type=bind,readonly`

and run `precommit install`. This maintains that there is a running record of how to setup the environment. This also implies that this project uses [devcontainers](https://code.visualstudio.com/docs/devcontainers/containers) and [docker](https://docs.docker.com/engine/install)

---

Using docker this way is only the first step. `.pre-commit-config.yaml` ensures that `.clang-format` is automatically applied to every file, static-analysis can be configured via `.clang-tidy`, and an LSP is provided through `clangd`.

---

Build time are cut down through the use of `ccache`, `pre-commit headers`, `FetchContent`, and `mold`
Further optimizations can be found [here](johnfarrier.com/cmake-optimization-boost-build-speed-with-these-expert-tips/)

