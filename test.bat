@echo off
chcp 65001 > nul
echo.
echo ========================================
echo   Тестирование CAST-128 CLI
echo ========================================
echo.

REM Проверка наличия утилиты
if not exist cast128.exe (
    echo [ОШИБКА] Файл cast128.exe не найден!
    echo Сначала выполните сборку: build.bat
    pause
    exit /b 1
)

echo [1/5] Создание тестового файла...
echo Это секретное сообщение для теста CAST-128! > test_input.txt
echo Добавим еще несколько строк для проверки. >> test_input.txt
echo 1234567890 АБВГДЕЖЗИКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ >> test_input.txt
echo Test complete! >> test_input.txt

echo [2/5] Шифрование файла...
cast128.exe -e test_input.txt test_encrypted.bin TestPassword123
if %errorlevel% neq 0 goto :error

echo.
echo [3/5] Дешифрование файла...
cast128.exe -d test_encrypted.bin test_output.txt TestPassword123
if %errorlevel% neq 0 goto :error

echo.
echo [4/5] Проверка результата...
fc /b test_input.txt test_output.txt > nul
if %errorlevel% neq 0 (
    echo [ОШИБКА] Файлы не совпадают!
    goto :error
)

echo ✓ Файлы идентичны!
echo.
echo [5/5] Проверка неверного пароля...
cast128.exe -d test_encrypted.bin test_wrong.txt WrongPassword > nul 2>&1
if %errorlevel% equ 0 (
    echo [ОШИБКА] Дешифрование с неверным паролем должно было провалиться!
    goto :error
)
echo ✓ Неверный пароль корректно отклонен

echo.
echo ========================================
echo   ✓ Все тесты пройдены успешно!
echo ========================================
echo.
echo Тестовые файлы:
dir test_*.* /b
echo.
echo Размеры файлов:
for %%f in (test_*.*) do (
    echo   %%f : %%~zf байт
)
echo.

goto :cleanup

:error
echo.
echo ========================================
echo   ✗ Тест провален!
echo ========================================
echo.
pause
exit /b 1

:cleanup
echo Очистка тестовых файлов? (Y/N)
set /p cleanup=
if /i "%cleanup%"=="Y" (
    del test_*.txt test_*.bin 2>nul
    echo ✓ Тестовые файлы удалены
)

echo.
pause

