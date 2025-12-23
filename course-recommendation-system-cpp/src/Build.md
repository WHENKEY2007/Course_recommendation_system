# Build Instructions (Windows)

1. Install PostgreSQL 18
2. Install MSYS2
3. Open **MSYS2 MinGW64**
4. Install packages:

```bash
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-postgresql

cd /c/path/to/course-recommendation-system-cpp

g++ src/main.cpp -lpq -o project

./project.exe
