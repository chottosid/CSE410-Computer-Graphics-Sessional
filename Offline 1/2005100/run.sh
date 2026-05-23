#!/bin/bash


# name without extension from the first argument
name=$(basename "$1" .cpp)
echo "Compiling $1"
# Compile the C++ file
g++ "$1" -o "$name" -lfreeglut -lopengl32 -lglu32 -lglew32

if [ $? -eq 0 ]; then
    echo "✅ Compilation successful."
else
    echo "❌ Compilation failed."
fi
echo "🚀 Running the program..."
./"$name"
