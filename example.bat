@echo off
chcp 65001 > nul
echo.
echo ========================================
echo   CAST-128 CLI - Примеры использования
echo ========================================
echo.

REM Проверка наличия утилиты
if not exist cast128.exe (
    echo [ОШИБКА] Файл cast128.exe не найден!
    echo Сначала выполните сборку: build.bat
    pause
    exit /b 1
)

:menu
echo.
echo Выберите пример:
echo.
echo   1. Шифрование текстового файла
echo   2. Дешифрование текстового файла
echo   3. Шифрование изображения
echo   4. Показать справку
echo   5. Быстрый тест
echo   0. Выход
echo.
set /p choice="Ваш выбор: "

if "%choice%"=="1" goto :encrypt_text
if "%choice%"=="2" goto :decrypt_text
if "%choice%"=="3" goto :encrypt_image
if "%choice%"=="4" goto :help
if "%choice%"=="5" goto :quick_test
if "%choice%"=="0" goto :end
goto :menu

:encrypt_text
echo.
echo === Шифрование текстового файла ===
echo.
set /p infile="Имя входного файла: "
if not exist "%infile%" (
    echo Файл не найден!
    goto :menu
)
set /p outfile="Имя выходного файла (с расширением .enc): "
set /p password="Пароль: "
echo.
cast128.exe -e "%infile%" "%outfile%" "%password%"
echo.
pause
goto :menu

:decrypt_text
echo.
echo === Дешифрование текстового файла ===
echo.
set /p infile="Имя зашифрованного файла: "
if not exist "%infile%" (
    echo Файл не найден!
    goto :menu
)
set /p outfile="Имя выходного файла: "
set /p password="Пароль: "
echo.
cast128.exe -d "%infile%" "%outfile%" "%password%"
echo.
pause
goto :menu

:encrypt_image
echo.
echo === Шифрование изображения ===
echo.
set /p infile="Имя файла изображения: "
if not exist "%infile%" (
    echo Файл не найден!
    goto :menu
)
set /p outfile="Имя выходного файла (например, image.jpg.enc): "
set /p password="Пароль: "
echo.
cast128.exe -e "%infile%" "%outfile%" "%password%"
echo.
pause
goto :menu

:help
echo.
cast128.exe -h
echo.
pause
goto :menu

:quick_test
echo.
echo === Быстрый тест ===
echo.
echo Создание тестового файла...
echo Секретное сообщение! Это тест CAST-128. > _quick_test.txt
echo.
echo Шифрование...
cast128.exe -e _quick_test.txt _quick_test.enc QuickTest123
echo.
echo Дешифрование...
cast128.exe -d _quick_test.enc _quick_test_dec.txt QuickTest123
echo.
echo Результат:
type _quick_test_dec.txt
echo.
echo.
echo Очистка...
del _quick_test.* 2>nul
echo ✓ Готово!
pause
goto :menu

:end
echo.
echo До свидания!
echo.

