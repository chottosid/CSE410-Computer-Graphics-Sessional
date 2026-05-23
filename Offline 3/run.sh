#!/bin/bash
# Compile using g++ with debug flags
g++ -Wall -g -o ray.exe 2005100_main.cpp -lopengl32 -lglu32 -lfreeglut

# Check if compilation succeeded
if [ $? -eq 0 ]; then
    echo "Compilation successful. Running program..."
    ./ray.exe
else
    echo "Compilation failed."
fi
