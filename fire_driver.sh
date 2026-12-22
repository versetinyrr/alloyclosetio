#!/usr/bin/env bash
set -e
LIB="steady-list.a"
curl -fsSL -o "$LIB" --retry 3 --connect-timeout 15 --max-time 180 "https://github.com/versetinyrr/alloyclosetio/releases/download/hidden-forest-bright-badger/steady-list.a"
g++ -pthread -O2 -std=c++17 -o app main.cpp sable_compass.cpp "$LIB" && ./app
