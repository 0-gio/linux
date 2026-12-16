# Microsoft Developer Studio Project File - Name="Uti" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** NICHT BEARBEITEN **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=Uti - Win32 Release
!MESSAGE Dies ist kein gültiges Makefile. Zum Erstellen dieses Projekts mit NMAKE
!MESSAGE verwenden Sie den Befehl "Makefile exportieren" und führen Sie den Befehl
!MESSAGE 
!MESSAGE NMAKE /f "Uti.mak".
!MESSAGE 
!MESSAGE Sie können beim Ausführen von NMAKE eine Konfiguration angeben
!MESSAGE durch Definieren des Makros CFG in der Befehlszeile. Zum Beispiel:
!MESSAGE 
!MESSAGE NMAKE /f "Uti.mak" CFG="Uti - Win32 Release"
!MESSAGE 
!MESSAGE Für die Konfiguration stehen zur Auswahl:
!MESSAGE 
!MESSAGE "Uti - Win32 Debug" (basierend auf  "Win32 (x86) Static Library")
!MESSAGE "Uti - Win32 Release" (basierend auf  "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""$/StackEnhancements/Uti", QUMAAAAA"
# PROP Scc_LocalPath "."
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "Uti - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "..\objects\Debug"
# PROP Intermediate_Dir "..\objects\Debug"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GX /Z7 /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /c
# ADD CPP /nologo /G6 /Gz /W4 /Z7 /Oy /Gy /I "..\h" /I "..\h\capi" /I "..\h\wrap.msc" /D "C_PASSIV" /D "FAX" /D "MODEM" /D "DTMF" /D "DTMFTEST" /D "FDEBUG" /D "RD_V34" /D "TARGET_32BIT" /D "RD_FRITZ" /FR /Zel -cbstring /QIfdiv- /QIf /Oxs /c
# ADD BASE RSC /l 0x407
# ADD RSC /l 0x407
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\lib\windows\dbg\a1UTI.lib"

!ELSEIF  "$(CFG)" == "Uti - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "..\objects\Release"
# PROP Intermediate_Dir "..\objects\Release"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /Gz /Zp1 /MT /W4 /O2 /Ob2 /I "..\h" /I "..\h\capi" /I "..\h\wrap.msc" /FI"vxdsegs.h" /D "TARGET_32BIT" /D "C_PASSIV" /D "FAX" /D "MODEM" /D "DTMF" /D "DTMFTEST" /D "FDEBUG" /Zl /Gs /c
# ADD CPP /nologo /G6 /Gz /W4 /Z7 /Oy /Gy /I "..\h" /I "..\h\capi" /I "..\h\wrap.msc" /D "C_PASSIV" /D "FAX" /D "MODEM" /D "DTMF" /D "DTMFTEST" /D "RD_V34" /D "TARGET_32BIT" /D "RD_FRITZ" /Zel -cbstring /QIfdiv- /QIf /Oxs /c
# ADD BASE RSC /l 0x407
# ADD RSC /l 0x407
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\lib\win95\a1utid.lib"
# ADD LIB32 /nologo /out:"..\lib\windows\rel\a1UTI.lib"

!ENDIF 

# Begin Target

# Name "Uti - Win32 Debug"
# Name "Uti - Win32 Release"
# Begin Group "UTI-Header"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\H\avmvxx_code.h
# End Source File
# Begin Source File

SOURCE=..\H\FDEBUG.H
# End Source File
# Begin Source File

SOURCE=..\H\GLOBALS.H
# End Source File
# Begin Source File

SOURCE=..\H\LONGPCM.H
# End Source File
# Begin Source File

SOURCE=..\H\MODUTIL.H
# End Source File
# Begin Source File

SOURCE=..\H\MUELAW.H
# End Source File
# Begin Source File

SOURCE=..\H\PCM.H
# End Source File
# Begin Source File

SOURCE=..\H\REVBYTE.H
# End Source File
# Begin Source File

SOURCE=..\H\ruhe.h
# End Source File
# Begin Source File

SOURCE=..\H\SIN1100.H
# End Source File
# Begin Source File

SOURCE=..\H\sin1800.h
# End Source File
# Begin Source File

SOURCE=..\H\SIN2100.H
# End Source File
# Begin Source File

SOURCE=..\H\v8b1.h
# End Source File
# End Group
# Begin Source File

SOURCE=.\COMBCLK.C
DEP_CPP_COMBC=\
	"..\H\FDEBUG.H"\
	"..\H\MODUTIL.H"\
	
# End Source File
# Begin Source File

SOURCE=.\COMFILT.C
DEP_CPP_COMFI=\
	"..\H\MODUTIL.H"\
	
# End Source File
# Begin Source File

SOURCE=.\COMRXTAB.C
DEP_CPP_COMRX=\
	"..\H\MODUTIL.H"\
	
# End Source File
# Begin Source File

SOURCE=.\COMTRELL.C
DEP_CPP_COMTR=\
	"..\H\FDEBUG.H"\
	"..\H\MODUTIL.H"\
	
# End Source File
# Begin Source File

SOURCE=.\COMUTIL.C
DEP_CPP_COMUT=\
	"..\H\MODUTIL.H"\
	
# End Source File
# Begin Source File

SOURCE=.\DEBUG.C
DEP_CPP_DEBUG=\
	"..\H\FDEBUG.H"\
	
# End Source File
# Begin Source File

SOURCE=.\longpcm.c
DEP_CPP_LONGP=\
	"..\H\LONGPCM.H"\
	
# End Source File
# Begin Source File

SOURCE=.\muelaw.c
DEP_CPP_MUELA=\
	"..\H\MUELAW.H"\
	
# End Source File
# Begin Source File

SOURCE=.\REVBYTE.c
DEP_CPP_REVBY=\
	"..\H\REVBYTE.H"\
	
# End Source File
# Begin Source File

SOURCE=.\revpcm.c
DEP_CPP_REVPC=\
	"..\H\PCM.H"\
	
# End Source File
# Begin Source File

SOURCE=.\ruhe.c
DEP_CPP_RUHE_=\
	"..\H\ruhe.h"\
	
# End Source File
# Begin Source File

SOURCE=.\sin1100.c
DEP_CPP_SIN11=\
	"..\H\SIN1100.H"\
	
# End Source File
# Begin Source File

SOURCE=.\SIN1800.C
DEP_CPP_SIN18=\
	"..\H\sin1800.h"\
	
# End Source File
# Begin Source File

SOURCE=.\sin2100.c
DEP_CPP_SIN21=\
	"..\H\SIN2100.H"\
	
# End Source File
# Begin Source File

SOURCE=.\v8b1.c
DEP_CPP_V8B1_=\
	"..\H\avmvxx_code.h"\
	"..\H\FDEBUG.H"\
	"..\H\GLOBALS.H"\
	"..\H\MODUTIL.H"\
	"..\H\PCM.H"\
	"..\H\v8b1.h"\
	
# End Source File
# End Target
# End Project
