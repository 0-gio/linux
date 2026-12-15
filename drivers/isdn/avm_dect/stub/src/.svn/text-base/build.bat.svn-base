@echo off
REM ######################### PARAMETER INITIALIZATION #####################
SET FIRSTLEVEL_SPEED=
SET FIRMWARE=



REM ######################### Parameter 1 "HARDWARE" #####################
if %1!==! goto missing_parameter
if %1==434 (
    SET HARDWARE=434
) else if %1==441 (
    SET HARDWARE=441
) else if %1==488 (
    SET HARDWARE=488
) else if %1==help (
    goto help_message
) else goto wrong_hardware

REM ######################### Parameter 2 "TARGET" #####################
if %2!==! (
    SET TARGET=all
    goto build
)
    if %2==clean (
        SET TARGET=clean
    ) else if %2==firstlevel (
        SET TARGET=firstlevel
    ) else if %2==dep (
        SET TARGET=dep.make
    ) else if %2==all (
        SET TARGET=all
    ) else if %2==info (
        SET TARGET=info
    ) else goto wrong_target

REM ######################### Parameter 3 "FIRMWARE" #####################
if %3!==! (
    goto build
) 
    if %3==std (
        SET FIRMWARE=
    ) else if %3==rep (
        SET FIRMWARE=rep
    ) else goto wrong_firmware

REM ######################### Parameter 4 "FIRSTLEVEL_MODE" #####################
if %4!==! (
    goto build
)
    if %4==slow (
        SET FIRSTLEVEL_SPEED=slow
    ) else goto wrong_firstlevel_mode


REM ######################### BUILD #####################
:build
cd common_src
if %TARGET%==all (
    if not exist depend.%HARDWARE% (
        ..\tools\make\make TARGET_HARDWARE=%HARDWARE% TARGET_FIRMWARE=%FIRMWARE% dep.make
    )
)
..\tools\make\make TARGET_HARDWARE=%HARDWARE% TARGET_FIRMWARE=%FIRMWARE% FIRSTLEVEL_MODE=%FIRSTLEVEL_SPEED% %TARGET%
if Errorlevel 1 (
    echo -------------------------------------------------------------------
    echo !!!!! Some Error happened !!!!!
    echo -------------------------------------------------------------------
)
cd ..

goto ende

REM ######################### ERROR PRINTS #####################
:missing_parameter
echo -------------------------------------------------------------------
echo !!!!! Missing Prarameter !!!!!
echo -------------------------------------------------------------------
echo.
goto help_message

:wrong_hardware
echo -------------------------------------------------------------------
echo !!! Wrong HARDWARE "%1" specified !!! 
echo -------------------------------------------------------------------
echo.
goto help_message

:wrong_target
echo -------------------------------------------------------------------
echo !!! Wrong OPTION "%2" specified !!! 
echo -------------------------------------------------------------------
echo.
goto help_message

:wrong_firmware
echo -------------------------------------------------------------------
echo !!! Wrong FIRMWARE "%3" specified !!!
echo -------------------------------------------------------------------
echo.
goto help_message

:wrong_firstlevel_mode
echo -------------------------------------------------------------------
echo !!! Wrong FIRSTLEVEL_SPEED "%4" specified !!!
echo -------------------------------------------------------------------
echo.
goto help_message

:help_message
echo. 
echo "build {434 | 441 | 488} [all | clean | dep | firstlevel] [std | rep] [slow]"
echo. 
echo Supported hardware: 
echo    - 434           - SC14434
echo    - 441           - SC14441
echo    - 488           - SC14488
echo Build optins: 
echo    - all           - build second level firmware and creates dependency file if not exist
echo    - clean         - remove all object files and dependency file for selected hardware
echo    - dep           - creates new dependency file for selected hardware (will be build automatically if not exist)
echo    - firstlevel    - creates first level firmware for selcted hardware
echo Firmware options:
echo    - std           - compile and link standard firmware
echo    - rep           - compile and link repeater code firmware
echo.
echo Firtslevel options:
echo    - slow          - build first level firmware with 115,2 kBaud
echo                      (if not set 230,04 kBaud is used)
echo.
echo If no option selected the second_level for selected hardware will be build automatically
echo. 
echo Example: 
echo    build 488                       - build second level SC14488 and creates dependency file if not exist
echo    build 441 clean                 - remove all object files and dependency file for SC14441
echo    build 441 dep                   - creates dependency list (depend.441) for object SC14441
echo    build 488 firstlevel            - build first_level firmware for SC14488
echo    build 488 all rep               - build second level firmware for SC14488 with repeater code
echo    build 441 firstlevel std slow   - build first level firmware for SC14441 with slow uart boot mode (115,2 kBaud)
goto ende


:ende
