#!/bin/bash

# -f: don't error if game-generated files don't exist yet (fresh checkout)
rm -f ./data/config/game.json
rm -f ./data/config/space.json
rm -f ./data/config/surface.json
rm -f ./data/space/planets/*
