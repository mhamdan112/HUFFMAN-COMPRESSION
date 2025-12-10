# Build and Run Huffman Server
# This script compiles and runs the Huffman coding web server

Write-Host "======================================" -ForegroundColor Cyan
Write-Host "  Huffman Coding Server Builder" -ForegroundColor Cyan
Write-Host "======================================" -ForegroundColor Cyan
Write-Host ""

# Check if g++ is available
$gppPath = Get-Command g++ -ErrorAction SilentlyContinue
if (-not $gppPath) {
    Write-Host "ERROR: g++ compiler not found!" -ForegroundColor Red
    Write-Host "Please install MinGW-w64 or MSYS2 and add it to PATH" -ForegroundColor Yellow
    Write-Host ""
    Write-Host "Quick install with MSYS2:" -ForegroundColor Yellow
    Write-Host "1. Download from https://www.msys2.org/" -ForegroundColor Yellow
    Write-Host "2. Install and run: pacman -S mingw-w64-x86_64-gcc" -ForegroundColor Yellow
    Write-Host "3. Add C:\msys64\mingw64\bin to your PATH" -ForegroundColor Yellow
    exit 1
}

Write-Host "Compiling server..." -ForegroundColor Green
g++ -std=c++11 -O2 server.cpp Huffman.cpp -o server.exe -lws2_32

if ($LASTEXITCODE -eq 0) {
    Write-Host "Build successful!" -ForegroundColor Green
    Write-Host ""
    Write-Host "Starting server..." -ForegroundColor Cyan
    Write-Host ""
    .\server.exe
} else {
    Write-Host ""
    Write-Host "Build failed! Check errors above." -ForegroundColor Red
    exit 1
}
