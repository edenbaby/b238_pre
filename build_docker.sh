#!/bin/bash
NAMESPACE="${1:-codebase_b238_app}"
docker build -t "$NAMESPACE" .