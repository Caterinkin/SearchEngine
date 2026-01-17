@echo off
echo ===== ЗАПУСК ИНДЕКСАТОРА =====
echo.

REM Проверка наличия папки bin
if not exist "bin" mkdir bin

REM Копирование необходимых DLL файлов
echo Копирование библиотек Qt...
xcopy "C:\Qt\6.4.2\mingw_64\bin\Qt6Core.dll" "bin\" /Y
xcopy "C:\Qt\6.4.2\mingw_64\bin\Qt6Sql.dll" "bin\" /Y
xcopy "C:\Qt\6.4.2\mingw_64\bin\libgcc_s_seh-1.dll" "bin\" /Y
xcopy "C:\Qt\6.4.2\mingw_64\bin\libstdc++-6.dll" "bin\" /Y
xcopy "C:\Qt\6.4.2\mingw_64\bin\libwinpthread-1.dll" "bin\" /Y

REM Копирование драйвера SQLite
mkdir "bin\sqldrivers" 2>nul
xcopy "C:\Qt\6.4.2\mingw_64\plugins\sqldrivers\qsqlite.dll" "bin\sqldrivers\" /Y

REM Запуск индексатора
echo.
echo Запуск индексации файлов...
cd /d "bin"
indexer.exe -c ..\indexer\indexer_config.ini

REM Отображение кода завершения
echo.
echo ================================
if %errorlevel% == 0 (
    echo ИНДЕКСАЦИЯ ЗАВЕРШЕНА УСПЕШНО!
    echo База данных создана: bin\search.db
) else (
    echo ИНДЕКСАЦИЯ ЗАВЕРШИЛАСЬ С ОШИБКОЙ!
    echo Код ошибки: %errorlevel%
)

echo.
pause