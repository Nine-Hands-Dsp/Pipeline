@echo off
REM Pipeline - compilation locale Windows (CMake + Visual Studio 2022)
REM   build_windows.bat          -> dist\Pipeline.vst3
REM   build_windows.bat install  -> copie aussi dans C:\Program Files\Common Files\VST3 (admin)
setlocal
cd /d "%~dp0"
set "HERE=%CD%"
if not "%HERE:~200,1%"=="" echo ATTENTION : chemin tres long, risque de depasser 260 caracteres. Rapprochez le dossier de la racine du disque.
if exist "build\_deps\juce-subbuild" rmdir /s /q "build\_deps\juce-subbuild"
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 || goto :err
cmake --build build --config Release --target Pipeline_VST3 || goto :err
if exist dist\Pipeline.vst3 rmdir /s /q dist\Pipeline.vst3
xcopy /e /i /y "build\Pipeline_artefacts\Release\VST3\Pipeline.vst3" "dist\Pipeline.vst3" >nul || goto :err
echo.
echo OK : dist\Pipeline.vst3
if /i "%1"=="install" (
  xcopy /e /i /y "dist\Pipeline.vst3" "C:\Program Files\Common Files\VST3\Pipeline.vst3" >nul && echo Installe dans C:\Program Files\Common Files\VST3
)
exit /b 0
:err
echo ECHEC de la compilation.
exit /b 1
