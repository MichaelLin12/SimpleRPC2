#!/bin/bash

function check_precommit(){
    if [[ ! -d ".git" ]]; then
        echo "Not a git repo" >&2 && return 1
    fi

    if [[ ! -f ".pre-commit-config.yaml" ]]; then
        echo "No pre-commit config file" >&2 && return 1
    fi

    return 0;
}

function check_go(){
    if [[ ! -d "/usr/local/go" ]]; then
        echo "Go programming language is not installed" >&2 && return 1
    fi

    return 0
}

function install_precommit(){
    pre-commit install
    return 0
}

function setup_go(){
    export PATH=$PATH:/usr/local/go/bin && export PATH="$PATH:$(go env GOPATH)/bin" 
    return 0
}

if check_precommit; then
    install_precommit
fi

if check_go; then
    setup_go
fi

exec "$@"