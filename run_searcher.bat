@echo off
echo ===== ЗАПУСК ПОИСКОВИКА =====
echo.

REM Создание папки release если ее нет
if not exist "bin\release" mkdir "bin\release"

REM Копирование всех необходимых файлов для поисковика
echo Подготовка файлов для поисковика...

REM Основные DLL
xcopy "C:\Qt\6.4.2\mingw_64\bin\Qt6Core.dll" "bin\release\" /Y
xcopy "C:\Qt\6.4.2\mingw_64\bin\Qt6Sql.dll" "bin\release\" /Y
xcopy "C:\Qt\6.4.2\mingw_64\bin\Qt6Gui.dll" "bin\release\" /Y
xcopy "C:\Qt\6.4.2\mingw_64\bin\Qt6Widgets.dll" "bin\release\" /Y
xcopy "C:\Qt\6.4.2\mingw_64\bin\libgcc_s_seh-1.dll" "bin\release\" /Y
xcopy "C:\Qt\6.4.2\mingw_64\bin\libstdc++-6.dll" "bin\release\" /Y
xcopy "C:\Qt\6.4.2\mingw_64\bin\libwinpthread-1.dll" "bin\release\" /Y

REM Плагины платформы
mkdir "bin\release\platforms" 2>nul
xcopy "C:\Qt\6.4.2\mingw_64\plugins\platforms\qwindows.dll" "bin\release\platforms\" /Y

REM Драйвер SQLite
mkdir "bin\release\sqldrivers" 2>nul
xcopy "C:\Qt\6.4.2\mingw_64\plugins\sqldrivers\qsqlite.dll" "bin\release\sqldrivers\" /Y

REM Копирование базы данных (если она существует)
if exist "bin\search.db" (
    xcopy "bin\search.db" "bin\release\" /Y
    echo База данных скопирована.
) else (
    echo ВНИМАНИЕ: База данных не найдена!
    echo Сначала запустите индексатор (run_indexer.bat)
)

REM Запуск поисковика
echo.
echo Запуск графического интерфейса...
cd /d "bin\release"
start searcher.exe

echo.
echo Если окно не появилось, проверьте:
echo 1. Наличие всех DLL файлов в папке release
echo 2. Наличие файла search.db в папке release
echo 3. Наличие папок platforms и sqldrivers с DLL
echo.
pause