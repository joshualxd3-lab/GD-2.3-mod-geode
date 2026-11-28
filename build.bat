@echo off
setlocal
cd /d "%~dp0"

where geode >nul 2>nul
if errorlevel 1 (
  echo Geode CLI is not installed or is not in PATH.
  exit /b 1
)

python .github\prepare_icons.py
if errorlevel 1 exit /b 1

geode build
if errorlevel 1 exit /b 1

echo Build complete. Find neonorbit.icons.geode in the build output.
