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

function install_precommit(){
    pre-commit install
    return 0
}

if check_precommit; then
    install_precommit
fi

exec "$@"