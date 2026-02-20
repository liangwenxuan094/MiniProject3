# Mini Project – Image Denoising
Overview This program denoises a grayscale image stored as a 2D matrix (0–255).
It applies a 3×3 mean or median filter and writes the result to an output file.
The boundary strategy is to ignore boundaries.

# Build
g++ -std=c++17 -O2 -o denoise src/main.cpp
Run: ./denoise <input.txt> <output.txt> <mean|median> <iterations>
Example: ./denoise tests/1.txt output.txt 

Copilot provided suggestions on how to read the input file, suggested a 3×3 neighborhood loop, and provided suggestions on median sorting logic.
My own code validated the boundary ignoring strategy, added command-line arguments, and ensured that values ​​were limited to the range [0, 255].
One bug I discovered, and my solution, was that earlier versions weren't properly validating file open and parameter counts. Therefore, I added checks for invalid file paths to ensure the iteration count is at least one.