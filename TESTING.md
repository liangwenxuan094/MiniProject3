# Testing
This project contains three required test cases, located in the tests/ folder.
Build:
g++ -std=c++17 -O2 -o denoise src/main.cpp
./denoise tests/1.txt output.txt  (for Manual Check in test 1)

Test 1 – Manual Check
File: tests/1.txt
The purpose is to verify the correctness of the 3×3 filter. The matrix is ​​small and easy to calculate manually.
Run: ./denoise tests/1.txt out.txt
The result is that internal pixels are updated correctly and boundary pixels remain unchanged.

Test 2 – Impulse Noise
File: tests/2.txt
The goal is to test the effect of removing 0 and 255 values.
Run: ./denoise tests/2.txt out.txt
The result is that extreme noise values ​​are reduced, and the median filter has a stronger denoising effect.

Test 3 – Boundary Strategy
File: tests/3.txt
The purpose is to verify the implementation of ignoring boundaries.
Running: ./denoise tests/3.txt out.txt 
The result is similar to test 1, both showing that the boundary pixels remain unchanged and only the internal pixels are filtered.