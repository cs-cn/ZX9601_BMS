@echo off
:: 自动定位到脚本所在目录
cd /d "%~dp0"

:: 清理 Keil 生成文件
del /q ".\project\SC2016\Demo\Objects\*.o"
del /q ".\project\SC2016\Demo\Objects\*.crf"
del /q ".\project\SC2016\Demo\Objects\*.d"
del /q ".\project\SC2016\Demo\Objects\*.lnp"
del /q ".\project\SC2016\Demo\Objects\*.dep"
del /q ".\project\SC2016\Demo\Objects\*.axf"
del /q ".\project\SC2016\Demo\Objects\*.hex"

echo 清理完成！
pause
