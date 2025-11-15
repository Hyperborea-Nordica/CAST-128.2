@echo off
chcp 65001 > nul
echo.
echo ========================================
echo   CAST-128 CLI Utility - Сборка
echo ========================================
echo.

REM Проверка наличия GCC
where gcc >nul 2>&1
if %errorlevel% neq 0 (
    echo [ОШИБКА] GCC не найден в системе!
    echo.
    echo Пожалуйста, установите MinGW или MinGW-w64:
    echo   - MinGW-w64: https://www.mingw-w64.org/
    echo   - MSYS2: https://www.msys2.org/
    echo.
    echo После установки добавьте путь к gcc.exe в PATH
    pause
    exit /b 1
)

echo Найден компилятор: 
gcc --version | findstr "gcc"
echo.

echo Компиляция cast.c...
gcc -O2 -Wall -Wextra -std=c99 -D_CRT_SECURE_NO_WARNINGS -c cast.c
if %errorlevel% neq 0 goto :error

echo Компиляция cast_cli.c...
gcc -O2 -Wall -Wextra -std=c99 -D_CRT_SECURE_NO_WARNINGS -c cast_cli.c
if %errorlevel% neq 0 goto :error

echo Линковка cast128.exe...
gcc -O2 -Wall -Wextra -std=c99 -o cast128.exe cast.o cast_cli.o
if %errorlevel% neq 0 goto :error

echo.
echo ========================================
echo   ✓ Сборка завершена успешно!
echo ========================================
echo.
echo Создан файл: cast128.exe
echo.
echo Использование:
echo   cast128.exe -e input.txt output.enc password
echo   cast128.exe -d output.enc input.txt password
echo.
echo Для справки: cast128.exe -h
echo.

goto :end

:error
echo.
echo [ОШИБКА] Сборка завершилась с ошибками!
echo.
pause
exit /b 1

:end
pause

