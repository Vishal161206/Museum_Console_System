@echo off
echo ==============================================
echo  Compiling Museum Management System (C++)
echo ==============================================
g++ -std=c++11 -Iinclude src/InputValidator.cpp src/UserSystem.cpp src/MuseumSystem.cpp src/TicketSystem.cpp src/FeedbackSystem.cpp src/main.cpp -o MuseumSystem.exe
if %ERRORLEVEL% NEQ 0 (
    echo.
    echo [ERROR] Compilation failed!
    exit /b %ERRORLEVEL%
)
echo.
echo [SUCCESS] Compilation completed successfully!
echo Executable saved as MuseumSystem.exe
