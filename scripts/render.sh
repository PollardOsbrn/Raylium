#!/bin/bash
# Quick render script
./bin/raylium --scene "$1" --output "output/$1.ppm" --width 800 --height 600 --samples 100
echo ""
echo "Convert to PNG: python3 python/convert.py --input output/$1.ppm"
