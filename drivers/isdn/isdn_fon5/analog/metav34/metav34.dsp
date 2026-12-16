# Microsoft Developer Studio Project File - Name="metav34" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** NICHT BEARBEITEN **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=metav34 - Win32 Debug
!MESSAGE Dies ist kein gültiges Makefile. Zum Erstellen dieses Projekts mit NMAKE
!MESSAGE verwenden Sie den Befehl "Makefile exportieren" und führen Sie den Befehl
!MESSAGE 
!MESSAGE NMAKE /f "metav34.mak".
!MESSAGE 
!MESSAGE Sie können beim Ausführen von NMAKE eine Konfiguration angeben
!MESSAGE durch Definieren des Makros CFG in der Befehlszeile. Zum Beispiel:
!MESSAGE 
!MESSAGE NMAKE /f "metav34.mak" CFG="metav34 - Win32 Debug"
!MESSAGE 
!MESSAGE Für die Konfiguration stehen zur Auswahl:
!MESSAGE 
!MESSAGE "metav34 - Win32 Release" (basierend auf  "Win32 (x86) Static Library")
!MESSAGE "metav34 - Win32 Debug" (basierend auf  "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""$/StackEnhancements/metav34", LGGAAAAA"
# PROP Scc_LocalPath "."
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "metav34 - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /YX /FD /c
# ADD CPP /nologo /G6 /Gz /W4 /Z7 /Oy /Gy /I "..\h" /I "..\h\capi" /I "..\h\wrap.msc" /I "..\fax" /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "C_PASSIV" /D "FAX" /D "MODEM" /D "DTMF" /D "DTMFTEST" /D "RD_V34" /D "RD_FRITZ" /D "TARGET_32BIT" /YX /Zel -cbstring /QIfdiv- /QIf /Oxs /c
# ADD BASE RSC /l 0x407 /d "NDEBUG"
# ADD RSC /l 0x407 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\lib\windows\rel\a1v34.lib"

!ELSEIF  "$(CFG)" == "metav34 - Win32 Debug"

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
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /YX /FD /GZ /c
# ADD CPP /nologo /G6 /Gz /W4 /Z7 /Oy /Gy /I "..\h" /I "..\h\capi" /I "..\h\wrap.msc" /I "..\fax" /D "C_PASSIV" /D "FAX" /D "MODEM" /D "DTMF" /D "DTMFTEST" /D "FDEBUG" /D "RD_V34" /D "RD_FRITZ" /D "TARGET_32BIT" /U "_DEBUG" /FR /Zel -cbstring /QIfdiv- /QIf /Oxs /c
# ADD BASE RSC /l 0x407 /d "_DEBUG"
# ADD RSC /l 0x407 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\lib\windows\dbg\a1V34.lib"

!ENDIF 

# Begin Target

# Name "metav34 - Win32 Release"
# Name "metav34 - Win32 Debug"
# Begin Group "Quellcodedateien"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\ALAW.C
DEP_CPP_ALAW_=\
	"..\H\GLOBALS.H"\
	"..\H\MODUTIL.H"\
	"..\H\VXX_TARG.H"\
	".\ALAW.H"\
	".\Vxx_Type.h"\
	
# End Source File
# Begin Source File

SOURCE=.\Cpu_spec.c
DEP_CPP_CPU_S=\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\CPU_SPEC.H"\
	
# End Source File
# Begin Source File

SOURCE=.\DftPc.c
DEP_CPP_DFTPC=\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\DftPc.h"\
	".\Fft.h"\
	".\SINE1024.H"\
	".\Vxx_Type.h"\
	
# End Source File
# Begin Source File

SOURCE=.\Ec.c
DEP_CPP_EC_C5=\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\ALAW.H"\
	".\CPU_SPEC.H"\
	".\Ec.h"\
	".\Vxx_Type.h"\
	
# End Source File
# Begin Source File

SOURCE=.\Fft.c
DEP_CPP_FFT_C=\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\Fft.h"\
	
# End Source File
# Begin Source File

SOURCE=.\hdlc_crc.c
DEP_CPP_HDLC_=\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\hdlc_crc.h"\
	
# End Source File
# Begin Source File

SOURCE=.\l_analys.c
DEP_CPP_L_ANA=\
	"..\H\FDEBUG.H"\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\CPU_SPEC.H"\
	".\l_analys.h"\
	".\Mtrace.h"\
	".\Mtrid.h"\
	".\V34_Base.h"\
	".\Vxx_Type.h"\
	
# End Source File
# Begin Source File

SOURCE=.\Scram.c
DEP_CPP_SCRAM=\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\Scram.h"\
	".\Vxx_Type.h"\
	
# End Source File
# Begin Source File

SOURCE=.\ShellMap.c
DEP_CPP_SHELL=\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\ShellMap.h"\
	
# End Source File
# Begin Source File

SOURCE=.\SINE1024.C
DEP_CPP_SINE1=\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\SINE1024.H"\
	
# End Source File
# Begin Source File

SOURCE=.\V3490rx.c
DEP_CPP_V3490=\
	"..\H\FDEBUG.H"\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\CPU_SPEC.H"\
	".\DftPc.h"\
	".\Ec.h"\
	".\hdlc_crc.h"\
	".\l_analys.h"\
	".\MtfStub.h"\
	".\Mtrace.h"\
	".\Mtrid.h"\
	".\Scram.h"\
	".\ShellMap.h"\
	".\SINE1024.H"\
	".\Tracer.h"\
	".\v3490.h"\
	".\v3490tx.h"\
	".\V34_Base.h"\
	".\V34_DEC.H"\
	".\V34_ENC.H"\
	".\v90dig.h"\
	".\vxx_code.h"\
	".\Vxx_Rx.h"\
	".\Vxx_RxSc.h"\
	".\Vxx_Tx.h"\
	".\Vxx_Type.h"\
	
NODEP_CPP_V3490=\
	".\v90dcdr.h"\
	
# End Source File
# Begin Source File

SOURCE=.\v3490tx.c
DEP_CPP_V3490T=\
	"..\H\FDEBUG.H"\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\CPU_SPEC.H"\
	".\DftPc.h"\
	".\dil_dscr.h"\
	".\Ec.h"\
	".\hdlc_crc.h"\
	".\l_analys.h"\
	".\MtfStub.h"\
	".\Mtrace.h"\
	".\Mtrid.h"\
	".\Scram.h"\
	".\ShellMap.h"\
	".\SINE1024.H"\
	".\Tracer.h"\
	".\v3490.h"\
	".\v3490tx.h"\
	".\V34_Base.h"\
	".\V34_DEC.H"\
	".\V34_ENC.H"\
	".\v90dig.h"\
	".\vxx_code.h"\
	".\Vxx_Rx.h"\
	".\Vxx_RxSc.h"\
	".\Vxx_Tx.h"\
	".\Vxx_Type.h"\
	
NODEP_CPP_V3490T=\
	".\v90dcdr.h"\
	
# End Source File
# Begin Source File

SOURCE=.\V34_Base.c
DEP_CPP_V34_B=\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\V34_Base.h"\
	".\Vxx_Type.h"\
	
# End Source File
# Begin Source File

SOURCE=.\V34_DEC.C
DEP_CPP_V34_D=\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\Scram.h"\
	".\ShellMap.h"\
	".\V34_DEC.H"\
	".\V34_ENC.H"\
	".\Vxx_Type.h"\
	
# End Source File
# Begin Source File

SOURCE=.\V34_ENC.C
DEP_CPP_V34_E=\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\Scram.h"\
	".\ShellMap.h"\
	".\T163264e.h"\
	".\V34_ENC.H"\
	".\Vxx_Type.h"\
	
# End Source File
# Begin Source File

SOURCE=.\v34_v8.c
DEP_CPP_V34_V=\
	"..\H\FDEBUG.H"\
	"..\H\GLOBALS.H"\
	"..\H\v34_v8.h"\
	"..\H\VXX_TARG.H"\
	".\ALAW.H"\
	".\CPU_SPEC.H"\
	".\DftPc.h"\
	".\Ec.h"\
	".\Mtrace.h"\
	".\Mtrid.h"\
	".\Scram.h"\
	".\ShellMap.h"\
	".\SINE1024.H"\
	".\Tracer.h"\
	".\v3490.h"\
	".\V34_Base.h"\
	".\V34_DEC.H"\
	".\V34_ENC.H"\
	".\v34hd.h"\
	".\v8.h"\
	".\v90dig.h"\
	".\vxx_code.h"\
	".\Vxx_Fdx.h"\
	".\Vxx_Rx.h"\
	".\Vxx_Tx.h"\
	".\Vxx_Type.h"\
	
# End Source File
# Begin Source File

SOURCE=.\v34hd.c
DEP_CPP_V34HD=\
	"..\H\FDEBUG.H"\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\CPU_SPEC.H"\
	".\DftPc.h"\
	".\hdlc_crc.h"\
	".\l_analys.h"\
	".\Mtrace.h"\
	".\Mtrid.h"\
	".\Scram.h"\
	".\ShellMap.h"\
	".\SINE1024.H"\
	".\Tracer.h"\
	".\V34_Base.h"\
	".\V34_DEC.H"\
	".\V34_ENC.H"\
	".\v34hd.h"\
	".\vxx_code.h"\
	".\Vxx_Rx.h"\
	".\Vxx_RxSc.h"\
	".\Vxx_Tx.h"\
	".\Vxx_Type.h"\
	
# End Source File
# Begin Source File

SOURCE=.\v8.c
DEP_CPP_V8_C1e=\
	"..\H\FDEBUG.H"\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\DftPc.h"\
	".\Mtrace.h"\
	".\Mtrid.h"\
	".\SINE1024.H"\
	".\Tracer.h"\
	".\v8.h"\
	".\vxx_code.h"\
	".\Vxx_Rx.h"\
	".\Vxx_Tx.h"\
	".\Vxx_Type.h"\
	
# End Source File
# Begin Source File

SOURCE=.\v90dig.c
DEP_CPP_V90DI=\
	"..\H\FDEBUG.H"\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\ALAW.H"\
	".\Mtrace.h"\
	".\Mtrid.h"\
	".\Scram.h"\
	".\Tracer.h"\
	".\v90dig.h"\
	".\v90encdb.h"\
	".\Vxx_Type.h"\
	
# End Source File
# Begin Source File

SOURCE=.\Vxx_Rx.c
DEP_CPP_VXX_R=\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\CPU_SPEC.H"\
	".\DftPc.h"\
	".\SINE1024.H"\
	".\Tracer.h"\
	".\Vxx_Rfir.h"\
	".\Vxx_Rnam.h"\
	".\Vxx_Rx.h"\
	".\Vxx_RxSc.h"\
	".\Vxx_Type.h"\
	
# End Source File
# Begin Source File

SOURCE=.\Vxx_RxSc.c
DEP_CPP_VXX_RX=\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\CPU_SPEC.H"\
	".\Vxx_Rdat.h"\
	".\Vxx_RxSc.h"\
	".\Vxx_Type.h"\
	
# End Source File
# Begin Source File

SOURCE=.\Vxx_Tx.c
DEP_CPP_VXX_T=\
	"..\H\FDEBUG.H"\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\CPU_SPEC.H"\
	".\Mtrace.h"\
	".\Mtrid.h"\
	".\SINE1024.H"\
	".\Tracer.h"\
	".\Vxx_Tdat.h"\
	".\Vxx_Tfir.h"\
	".\Vxx_Tx.h"\
	".\Vxx_TxSc.h"\
	".\Vxx_Type.h"\
	
# End Source File
# Begin Source File

SOURCE=.\Vxx_Type.c
DEP_CPP_VXX_TY=\
	"..\H\GLOBALS.H"\
	"..\H\VXX_TARG.H"\
	".\Vxx_Type.h"\
	
# End Source File
# End Group
# Begin Group "Header-Dateien"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\ALAW.H
# End Source File
# Begin Source File

SOURCE=.\cp_dscr.h
# End Source File
# Begin Source File

SOURCE=.\CPU_SPEC.H
# End Source File
# Begin Source File

SOURCE=.\DftPc.h
# End Source File
# Begin Source File

SOURCE=.\dil_dscr.h
# End Source File
# Begin Source File

SOURCE=.\Ec.h
# End Source File
# Begin Source File

SOURCE=..\H\FDEBUG.H
# End Source File
# Begin Source File

SOURCE=.\Fft.h
# End Source File
# Begin Source File

SOURCE=..\H\GLOBALS.H
# End Source File
# Begin Source File

SOURCE=.\hdlc_crc.h
# End Source File
# Begin Source File

SOURCE=.\l_analys.h
# End Source File
# Begin Source File

SOURCE=..\H\MODUTIL.H
# End Source File
# Begin Source File

SOURCE=.\MtfStub.h
# End Source File
# Begin Source File

SOURCE=.\Mtrace.h
# End Source File
# Begin Source File

SOURCE=.\Mtrid.h
# End Source File
# Begin Source File

SOURCE=.\Scram.h
# End Source File
# Begin Source File

SOURCE=.\ShellMap.h
# End Source File
# Begin Source File

SOURCE=.\SINE1024.H
# End Source File
# Begin Source File

SOURCE=.\T163264e.h
# End Source File
# Begin Source File

SOURCE=.\Tracer.h
# End Source File
# Begin Source File

SOURCE=.\v3490.h
# End Source File
# Begin Source File

SOURCE=.\v3490tx.h
# End Source File
# Begin Source File

SOURCE=.\V34_Base.h
# End Source File
# Begin Source File

SOURCE=.\V34_DEC.H
# End Source File
# Begin Source File

SOURCE=.\V34_ENC.H
# End Source File
# Begin Source File

SOURCE=..\H\v34_v8.h
# End Source File
# Begin Source File

SOURCE=.\v34hd.h
# End Source File
# Begin Source File

SOURCE=.\v8.h
# End Source File
# Begin Source File

SOURCE=.\v90dig.h
# End Source File
# Begin Source File

SOURCE=.\v90encdb.h
# End Source File
# Begin Source File

SOURCE=.\vxx_code.h
# End Source File
# Begin Source File

SOURCE=.\Vxx_Fdx.h
# End Source File
# Begin Source File

SOURCE=.\Vxx_Rdat.h
# End Source File
# Begin Source File

SOURCE=.\Vxx_Rfir.h
# End Source File
# Begin Source File

SOURCE=.\Vxx_Rnam.h
# End Source File
# Begin Source File

SOURCE=.\Vxx_Rx.h
# End Source File
# Begin Source File

SOURCE=.\Vxx_RxSc.h
# End Source File
# Begin Source File

SOURCE=..\H\VXX_TARG.H
# End Source File
# Begin Source File

SOURCE=.\Vxx_Tdat.h
# End Source File
# Begin Source File

SOURCE=.\Vxx_Tfir.h
# End Source File
# Begin Source File

SOURCE=.\vxx_tmod.h
# End Source File
# Begin Source File

SOURCE=.\Vxx_Tx.h
# End Source File
# Begin Source File

SOURCE=.\Vxx_TxSc.h
# End Source File
# Begin Source File

SOURCE=.\Vxx_Type.h
# End Source File
# Begin Source File

SOURCE=..\H\YuriHdx.h
# End Source File
# End Group
# End Target
# End Project
