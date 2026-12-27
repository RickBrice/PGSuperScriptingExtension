REM - Builds Boost.Python as static libraries, Debug and Release, for the Python in PYTHONDIR
REM - PYTHONDIR is Python's folder, or its Lib\site-packages
setlocal
set PYROOT=%PYTHONDIR%
if not exist "%PYROOT%\python.exe" set PYROOT=%PYTHONDIR%\..\..
if not exist "%PYROOT%\python.exe" echo Python was not found. Check PYTHONDIR. & exit /b 1

cd /d "%BOOSTDIR%" || exit /b 1
if not exist b2.exe call .\bootstrap.bat --with-python="%PYROOT%\python.exe"
.\b2 --with-python link=static runtime-link=shared threading=multi address-model=64 variant=debug,release stage
endlocal
