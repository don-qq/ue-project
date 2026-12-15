@echo off
"D:\UE_4.27\Engine\Binaries\DotNET\UnrealBuildTool.exe" -projectfiles -project="%~dp0Tank.uproject" -game -engine -progress
echo.
echo Build Success !
pause