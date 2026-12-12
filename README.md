# baseconv
baseconv converts non-negative integers between bases 2 through 36 from the command line.
## What it does
The C++17 implementation accepts case-insensitive input digits, normalizes leading zeros, and prints lowercase output digits using 0-9a-z. A wrong argument count prints usage and exits 2; an empty value, invalid digit, unsupported base, or value that overflows unsigned long long prints an error and exits 1.
## Quick start
```
g++ -std=c++17 -O2 -o baseconv.exe baseconv.cpp && .\baseconv.exe ff 16 10
```
```
255
```
The output is the decimal representation of hexadecimal `ff`.
## Tests
```
g++ -std=c++17 -O2 -DBASECONV_TEST -o test_baseconv.exe baseconv.cpp test_baseconv.cpp && .\test_baseconv.exe
```
C++ standard library only.
## Roadmap
Further work is tracked in [ROADMAP.md](ROADMAP.md), including negative number support.
