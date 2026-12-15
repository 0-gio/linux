/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#ifndef _VERSION_H_
#define _VERSION_H_

#define AVM_Urlader_MajorRev	AVM_URLADER_MAJOR_REV
#define AVM_Urlader_MinorRev	AVM_URLADER_MINOR_REV

/*
    Version 1.0     (04.03.2005)
- initial Version

    Version 1.1     (07.03.2005)
- PUSH -Flag wird gesetzt, wenn die Gegenstelle damit anfängt
- Flashfunktionen für INTEL hinzugefügt
- SDRAM auf CL2 eingestellt

    Version 1.2     (08.03.2005)
- Initialisierung Speicherbereiche CS0 + CS3

    Version 1.3     (09.03.2005)
- Fix FTP: Retr. Memory sendet Bestätigung, wenn alle Daten gesendet wurden
- Fix Queue: Dequeue_Buffer_Tail verringert die Queuesize
- tcp: snd.contain wird von den eingehenden ACKs der Gegenstelle verringert

    Version 1.4     (15.03.2005)
- flash: das CFI wird ausgelesen und die Flashparameter entsprechend eingestellt
- Fix tcp: retransmit des SYN- Packets mittels buffer->tcpExtraLen;
- flash: neues Flashtiming

    Version 1.5     (16.03.2005)
- Fix tcp: wenn beim empfangen des FINs ein Buffer in der send- queue ist, wurden
           die tcp-flags gelöscht -> es wurde kein FIN gesendet
- Fix ftp: der FTP- Server wird beim öffnen der Verbindung initialisiert - so kann die
           FTP- Datenverbindung besser abgebaut werden

    Version 1.6     (21.03.2005)
- die Configuration wird im Flash abgelegt (0x90000580) (1024 Bytes) und kann nicht mehr verändert werden
  auch nicht durch ein Urlader- Update
- es gibt Feature- Bit's, der Urlader zeigt sie beim SYST Befehl

    Version 1.7     (22.03.2005)
- ErrorCodes werden über die blinkende Info-Led ausgegeben
- schnelleres SDRAM Timing
- ExeAt() steht im Flash (0x90000980)
- der Code wird an die ursprüngliche Adresse im SDRAM geladen (0x94600700)
- das sichern der Defaultconfiguration kann unterdrückt werden
- bei Verwendung der Defaultconfiguration blinkt die INFO- Led mit Errorcode 1
- Fix tcp: Sockets werden nicht nur am DataHandler sondern auch an einer Socket_Id erkannt

    Version 1.8     (31.03.2005)
- Unterstützung der Fritz!Box SL mit 2MB Flash -> 2. Urlader-Version
    - Flashroutinen unterstützten den Macronix MX29LV160T/B
    - Defaultwerte für 4MB SDRAM (Pagesize 256 * 16Bit Worte)

    Version 1.9     (01.04.2005)
- Flashfunktionen für INTEL funktionieren jetzt auch (war mangels Hardware bisher nicht möglich)
- Fehlercodes sind bereinigt

    Version 1.10    (04.04.2005)
- Fix tcp: tcp_Poll() aufruf TIMER_TCP_TIMEWT wurde nicht ausgeführt

    Version 1.11    (06.04.2005)
- Urlader- Version wird ab 1000 gezählt und als Ziffer vom Makefile übergeben (bisher String)
- Urlader- Update geändert, es wird erst der gesamte Urlader über ftp gelesen und dann geflasht
- auslesen und schreiben der Konfiguration ist über ftp möglich (mtd2c mtd2d)
- Laden des Kernels kann über buffer erfolgen, Funktion aus ftp_ar7.c und shell.c in srloader.c
    zusammengefasst
- memory_map hinzugefügt, dient zum Test auf gültige Speicherbereiche bei "dm" und "cm" in shell.c 
- ftp: STOR und CHECK haben nur noch einen Parameter

    Version 1.12    (11.04.2005)
- Änderung Initialisierung TFFS_Name_Table - spart 3kB Code
- unveränderliche Environmentvariablen können nicht per setenv/unsetenv geändert werden

    Version 1.25    (15.04.2005)
- Einführung des Urlader-update um alte Urlader updaten zu können - Anpassungen Makefile, linker-script...
- svnversion stimmt nun mit der AVM_Urlader_MinorRev überein, AVM_Urlader_MinorRev ist nun ein String
    
    Version 1.33    (17.05.2005)
- Dekomprimierung des Kernels mit lzma - spart 150-160 kB 
- Urlader_Config_Version == 2 -> Feature_Bits und variable_Daten werden in der UrladerConfiguration gespeichert
- Unterstützung für OHIO- Chip (CPMAC + Takt- Erzeugung)
- fix: udp-Request mit neuer IP_Adresse, die Ip-Adresse wird nur übernommen, wenn keine Verbindung aktiv ist,
    die Ip-Adresse wird in allen Verbindungen aktualisiert
- fix: udp-Request der TIMER_START wird beim ersten beliebigen udp-Request neu gesetzt
- CPMAC- Funktionen können zur Laufzeit auf den CPMAC-B umgestellt werden (Feature_Bit 2 "use_cpmac_b")

    Version 1.44
- fix: Übergabe Kernelargumente - das erste argument stand in argv[0]

    Version 1.45
- auf Wunsch ohne MAC-Adressen in der Default- Konfiguration 

    Version 1.46
- auto_mdix verfügbar
- fix: timer_wait funktioniert nicht, wenn eint0=1 oder eint1=1 - geschieht nur wenn an Pins Hardware
  angeschlossen ist

    Version 1.47
- beim Verändern von "fixen" Environmentvariablen wird ein Fehler ausgegeben
- fix: es können keine mtd- Bereiche mit size = 0 geflasht werden (führte zum löschen des Urladers)
- fix: es wird nur noch Byte für Byte geflasht (der Buffer muss nicht mehr 16bit aligned sein)
- es wird vor dem flashen die Konfiguration überprüft
- keine Ausgabe "use CPMAC_A" bzw. "use CPMAC_B" mehr

    Version 1.48
- fix: FW- Update - Überbleibsel von Version 1.47

    Version 1.49
- fix: Powerdown bei alten AR7- Revisionen
    
    Version 1.50
- Vorbereitung Portierung auf ARM

    Version 1.54
- fix: tcp- retransmission verlorener Packete
- fix: nach dem neuschreiben der Flashbreiche mtd3 + mtd4 werden Environmentvariablen neu initialisiert
    (nach dem Schreiben der Codeclizenzen waren die Environmentvariablen nicht mehr konsistent)
- beim flashen werden '.' ausgegeben
- leere Flashbereiche werden nicht noch einmal gelöscht
    
    Version 1.55
- wenn die MAC-Adresse ungültig ist, wird die Default_MAC verwendet (bisher nur wenn maca nicht gesetzt ist,
    Relevanz ist seit Version 1.45 entstanden)

    Version 1.58
- auto_mdix wird über einen timer gelöst
- Powerdown entfernt, es gibt verschiedene Probleme mit ext. Interrupts und macht für die 7s bis zum Booten
    der Anlage keinen Sinn

    Version 1.70
- Anpassungen für ARM
- USB hinzugefügt
- sio_getc wird benutzt um serielle Eingabe zu überprüfen
- sio_getc ist analog ARM (wartet nicht mehr endlos sondern liefert (-1) wenn kein Zeichen vorhanden)
- Linkfile angepasst und vereinfacht
- exceptionhandler für Undef / Data_Abort / Prefetch_Abort

    Version 1.82
- Urladerconfiguration zum ARM- Projekt hinzugefügt
- Flashroutinen geändert, Erkennung eines Timeouts durch Auslesen des Flashstatus

    Version 1.85
- fix: Automdix- + AR7- Revisionsnummern

    Version 1.91
- falls die IP-Adresse ungültig ist wird die 192.168.178.1 angelegt und verwendet, selbst falls das TFFS ungültig ist
- falls keine maca- Adresse gefunden wird wird "00:04:0E:FF:FF:01" genutzt
- Strukturen arp, ip, tcp für ARM als packed deklariert
- tcp-Retransmittimer wird in tcp_Send gesetzt (vorher in cpmac_ar7.c)
- buffer->Parameter wird schon in eth_Send_Packet gesetzt (vorher in cpmac_ar7.c)

    Version 1.94
- Fehlermeldung von objdump beseitigt
- Config-image wird jetzt in bin-file kopiert
- Power-led leuchtet beim Start des Kernels
- ARM: Configuration (mtd) korrigiert (linkfile + urlader_config.c)
- ARM: reboot startet im flash (führt demnach auch neu geflashten Code aus)
- ARM: USB wird beim Reboot vom PC abgemeldet

    Version 1.95
- Meldung beim erzeugen eines neuen TFFS
- fix: "cm" shell- Befehl
- urlader_update erzeugt auch URLADER_FEATURE_BITs
- ARM: alle LEDs leuchten beim Starten des Urladers kurz auf (analog AR7)

    Version 1.96
- Speichertest hinzugefügt

    Version 1.97
- fix: Chip- Revision nach letzten Unterlagen TI

    Version 1.98
- fix: Linkfile COMMON Segment mit in .bss
- mem_test für die HW- Abteilung hinzugefügt

    Version 1.99
- fix: AP50 ohne mem_test
    
    Version 1.100
- Unterstützung OHIO auf 3070 (cpmac von int. PHY auf MII-Pins umschalten)
- ausgabe des Ports bei Fehler im Autodetecthandler
- fix: decompress_kernel für ARM (Adressmapping nur für AR7)
- Register für ARM-kernel gesetzt (r0 = 0, r1 = Machinetye == 660 (AVM_UBIK2))
- ARM-Urlader auf Adresse 0x10600000 laden, der Kernel wird an Adresse 0x10000000 geladen

    Version 1.101
- UBIK2 läuft mit eingeschaltetem Cache

    Version 1.102
- Unterstützung Mirrorbit- Flashs

    Version 1.104
- Fix: flashen der Urladerconfiguration, es wurde zuviel Flash reserviert und so
  Programspeicher überschrieben bzw. nicht geflasht (Fehler aus Version 1.102)

    Version 1.107
- Flash: auslesen das CFI überarbeitet
- Einführung eines Featurebits "FEATURE_BUFFER_WRITE", wird nur angezeigt wenn Writebuffer genutzt wird
- Anpassung der CPU-Frequenz für OHIO, die Frequenz wird fest auf 211.98... MHz gesetzt
- Erzeugen des TFFS im mtd3 und mtd4, falls kein TFFS vorhanden ist (bisher nur im mtd4)
- Ausgabe "[cpmac]<no link>" erscheint nur einmal, "[cpmac]<found link>" wenn ein Link erkannt wurde 
- Ausgabe "unsupported port" entfernt, führt nur zu Fragen und Verwirrungen
- Fix: schreiben auf den Flash verboten (cached und uncached Bereich, Startadresse des Flash)

    Version 1.108
- Ausgabe des Flashtyps

    Version 1.109
- Sonderbehandlung für MACRONIX 2MB Chips
- fix: auslesen Writebuffersize (wenn Writebuffersize == 0 wurde Writebuffer = 1 gesetzt) 

    Version 1.110
- sio_init wird mit der gewünschten Baudrate aufgerufen, die Systemfrequenz wird in Abhängigkeit der CPU (Sangam/OHIO)
    bestimmt, es wird auch synchron/asynchron berücksichtigt
- Fehler werden am Prompt ausgegeben - dadurch sind die Fehler immer zu sehen
- Coprozessor- Statusregister wird beim Starten gelöscht (bisher wurden nur einige Bits gelöscht)

    Version 1.111
- Coprozessor- Statusregister wird nicht beim Starten gelöscht (Box startet nach längerer Zeit ohne Spannung nicht)

    Version 1.112
- fix: AP_50

    Version 1.113
- fix: Default- MAC- Adressen
- setmac gibt es wieder mit Test auf Gültigkeit
- fix: Retransmit + Senden von großen Datenmengen (das 5. Datenpacket geht im CPMAC verloren)
- ftp: RETR Commando akzeptiert Speicherbegin + (End oder Länge) als Parameter oder auch mtdx
    so kann ein Speicherbereich ausgelesen werden
- Adressumsetzung von Cached in Uncached vereinfacht
- Versuch im EMIF langsamere Parameter für den Flash einzustellen abgeschafft
- keine unsichtbaren Kommandos mehr
- fix: kernel_args beim Starten des Kernels über den Timer (gocommand wurde mit argc=0 aufgerufen)
- ungülgige MAC-Adressen werden auf Defaultwerte gesetzt
- fix: Urlader update schlägt fehl, wenn die Länge des letzten TCP- Datenpacketes <= 12 ist
- nur beim PowerOnReset wird ein Speichertest durchgeführt (Möglichkeit Speicher nach reboot auszulesen)
- Urladerconfig: pointer auf variabelen Datenbereich mit (-1) vorinitialisiert

    Version 1.114
- fix: AP_50 undefine UNCACHED
- fix: AP_50 Refresh beim Starten des Kernels eingeschaltet
- fix: AP_50 dm - Überprüfung der Startadresse berichtigt
- neues Feature-Bit "FEATURE_PDEFAULT"
- URLADER_CONIFG_SIZE = 1020 Bytes lang
- am Ende des Configbereiches steht jetzt die Adresse auf eine Tabelle mit Adressen um vom Linux 
  auf die urlader_defaultconfig zuzugreifen
- die shell hat eine Cmd- History für den letzten Befehl
- Unterstützung variabler Configurationswerte
- erweiterter Speichertest für HW- Abteilung mit define TEST_URLADER

    Version 1.115
- fix: setzen Variabler Environmentwerte
    
    Version 1.116
- Unterstützung von VLAN- Packeten
- fix: Cmd- History letzer Befehl wird nur noch einmal kopiert
- fix: lesen der TCP-Header-Options (Stichwort: Endlosschleife)

    Version 1.117
- Speedport hat IP- Adresse 192.168.2.1
- Speedport: Binfile enthält keine Configuration
- fix: Prompt bei ungültiger Configuration

    Version 1.118
- Änderungen Makefile - Übergabe der Configparameter

    Version 1.119
- Hinweis im Makefile - Urladerupdate gegen Version 1.99 testen
- die Default-urladerconfiguration wird aus dem Makefile übernommen
- Ausgabe des Promptes nach booten
- 7140 und 7170 Binfile enthält keine Configuration
- die Config-datei *_config.image wird nicht mehr gelöscht - gültige Urlader-configdatei
    
    Version 1.120
- Konfiguration für Fritz.Box.Radio mit 8MB Flash

    Version 1.121
- Konfiguration für Fritz.Box.7130 mit 8MB Flash

    Version 1.122
- fix: Konfiguration wirklich mit 8MB für 7130
    
    Version 1.123
- fix: Pointer auf Defaulturladerconfig wurde beim Urladerupdate mit Mirrorbitflash und
    leerer Urladerconfig überschrieben
- Urladerupdate von ADAM2 auf EVA entfernt
- Urlader mit Kompiler für 2.6 Kernel übersetzungsfähig
- Speichertest für Testurlader angepasst

    Version 1.124
- keine Urladerkonfiguration für Fritz.Box.Radio 

    Version 1.125
- Unterstützung für DECT_W300V, DECT_W500V
- fix: beim starten des Kernels wird dessen Startadresse auf Gültigkeit überprüft
- Anpassungen Linker- und Makefile für neuen Compiler
- HWRevision gehört zum Variablen Environment, Anpassungen der Urladerconfiguration

    Version 1.126 1.127
- DebugPrintf entfernt
- Defines für Kernel- Flashupdate
- fix: Timer auf OHIO-Karten
- ausgabe des unbekannten Ports
    
    Version 1.128 1.129 1.130
- urlader-config mit MTD5 
- define um HWRevision ändern zu können, seit 1.125 war die HWRevision bei allen Urladern änderbar

    Version 1.131
- fix: UDP-Packete wurden doppelt in die free_queue gequeued
- variable Environmentvariablen werden neu gesetzt, wenn sie gesetzt sind aber keinen Wert haben
- starten des Kernels ist aufgeteilt in imageload & execute (zur Vereinfachung falls Kernel aus dem 
        RAM geladen wird)
- ftp STOR-Befehl mit 1 als auch 2 Parametern
- Programme werden erstmal in den RAM hinter den Urlader geladen und dann mit "imageloader" entpackt oder
    kopiert und anschließend ausgeführt

    Version 1.132
- alle Buffer in der arp-Queue werden bei einem Polldurchlauf behandelt
- defines für MTD_TFFS_3 & MTD_TFFS_4 eingeführt, bei MTD_COUNT=6 soll tffs in MTD3 & MTD4 liegen

    Version 1.133
- HWRevision kann bei allen Boxen geändert werden, bei denen WLAN-Cal durchgeführt wird

    Version 1.134
- arp überarbeitet - zufällige Einträge des ARP-Caches werden gelöscht, neu: ARP-Request 
- cpmac überarbeitet - Cacheproblem gelöst - nach dem Löschen des Flashs war die Box tot

    Version 1.135
- Enqueue_Buffer setzt buffer auf Cached (fix: für "no Buffer in free_Queue")

    Version 1.136
- Übersetzungsfehler für ARM

    Version 1.137
- Unterstützung Spansion-Flashs

    Version 1.138
- Abfrage nach SPANSION_L064A_MIRROR_UNIFORM_R67 entfernt (es gab Probleme beim flash_update, die Abfrage
  ist sowieso überflüssig)

    Version 1.139
- Unterstützung LED-Shift-register
- Serialnumber nicht mehr im Defaultbereich -> ist dann auch änderbar
- beim Löschen des Kernels mit mtd1+ wird "jffs_size" nicht gelöscht
    
    Version 1.140
- geänderte Flashroutine für den pingeligen Spansionflash

    Version 1.141
- konfigurierbare LED's
- keine Prüfung auf Änderung fixer Variablen (alle Variablen können geändert werden, werden ggf. restauriert)
- kernelimage und filesystem können ans Ende des RAM geschrieben und von dort aus gestartet werden
     
    Version 1.142
- setzen von temporären "kernel_args", um Kernel+Filesystem aus dem RAM starten zu können

    Version 1.143
- fix: laden des Kernels in den Ram für Profi-VoIP - RAM-Adresse wurde nicht gesetzt

    Version 1.144
- auf der Profi-VoIP wird der 2. OHIO im Reset gehalten bis der Kernel geladen wird
- fix: beim schreiben der Adresse für die urlader_config_tab am Ende der Default_configuration
     
    Version 1.145
- Übersetzung für den ARM

    Version 1.146
- Urlader startet aus seriellem EEPROM
- keine LED-Ansteuerung aus dem Assemblercode, leider muss im Zukunft bei Fehlern wieder mit dem Debugger
  gesucht werden, da es keine feste LED-Zuordnung mehr gibt

    Version 1.147
- vergessene Files eingecheckt

    Version 1.148
- Unterstützung OHIO mit 25MHz Quarz im syncronen/asyncronen Modus
- fix: starten des Urladers auf 2. CPU Profi-VoIP

    Version 1.149
- fix: Urlader Profi-VoIP startet nun auch den Kernel (Funktion "ExeAt" war in den nicht vorhandenen Flash gelinkt)
- Profi_VoIP: mtd_size von mtd0 und mtd1 auf 0 gesetzt
- Prog_B- Pin wird auf allen Anlagen mit Xilinx auf "low" gezogen, um Xilinx zu löschen
- auf Profi-VoIP wird in dem Kernel "CPU_NR=2" übergeben

    Version 1.150
- fix: schreibfehler  CONFIG_XILINX_RESET statt CONIFG_XILINX_RESET im Makefile

    Version 1.151
- FritzBox 5120 mit 4MB Flash, 5140 hinzugefügt

    Version 1.152
- FritzBox 3130 Konfiguration berichtigt

    Version 1.153
- fix: Timer auf nicht OHIO-basierten Anlagen wurde seit 1.148 falsch initialisiert.
  Initialwert wird aus GetCPU_Clock() berechnet, GetCPU_Clock() lieferte eine CPU-Frequenz von 25MHz statt 150MHz

    Version 1.154
- UART- Fifo vor dem Starten des Kernels ausgeschaltet (fix: >too much work for irq...<)
- Unterstützung DaVinci - noch ohne Caches
- include- Verzeichnis nach Prozessortypen getrennt - soll zur Übersichtlichkeit beitragen

    Version 1.160
- erste Version die auf dem Davinci bootet
- Profi-Voip EEprom mit WriteProtect über GPIO-11 gesteuert

    Version 1.161 1.162
- i2c mit 128 Byte Pagesize - da wir im Moment nur 512kBit EEPROMs beschreiben wollen
- i2c wirklich mit WriteProtect über GPIO-11 (letzte Version ist Fehlbedienung von svn zum Opfer gefallen)
- mdio-Pins werden nur eingeschaltet, wenn mdio auch im cpmac benutzt wird
- [Davinci] Kernel wird mit machinenumber 901 gestartet
- [Davinci] stackpointer wird initialisiert
- [Profi-Voip] geänderte Environmentvariablen für CPU2 (cpmac0 statt eth0)
- Unterstützung für Dualcolor-LED 7150
- entgültiger Fix Linkfile AR7 für Profi-VoIP/Debug (siehe Version 1.149)
- AR7: Zusammenfassung von init_dcache und init_icache
- AR7: nach copy_to_ram wird DCache geflusht, behebt Startprobleme Mini-Urlader
- Einführung eines Mini-Urladers

    Version 1.163
- aus dem Mini-Urlader ist ein pre-Urlader geworden
- urlader_config.c wird nur noch für EEPROM-Version der Profi-VoIP verwendet
- Erstellung einer boxabhängigen Datei {box}.config im Makefile
- urlader_config/make_default_config erstellt aus der {box}.config ein Config.bin
- Defaultkonfiguration ist ein 2. leerer Flashbereich, hierhin wird im Makefile die passende Config.bin copiert
- keine boxabhängigen Defines mehr, alles wird über Featurebits gesteuert

    Version 1.164
- der pre-Urlader hat keine Flashfunktionen mehr, die werden mit den {box}.production.rafi geladen
- {box}.production.rafi enthält die Flashfunktionen usw

kleine Gedächtnisstütze was liegt wo:
                                               |<- len ---------------------------------------->|                                                  
--------------------------------------------------------------------------------------------------------
|  pre      |  config  |  bss   |xxxxxxxxxxxxxx| flash & co | urlader |****|    |####|          | bss  |
--------------------------------------------------------------------------------------------------------
            ^                   ^              ^            ^         ^         ^               ^
            pconfig             end            0x94600700   |         config    defaultconfig   pDatabuffer
                                                            |                                   ^
                                                            urlader_start                       urlader_end

    Version 1.165
- Makefiles aufgeräumt
- pre_urlader: "inline" -> "static inline" in cpmac.c spart code

    Version 1.166
- Abschaffung von led_config.mak, leds werden in Abhängigkeit der HWRevision gesteuert
- keine boxabhängigen Defines mehr, Ausnahme: EEPROM-Version Profi-Voip, Davinci + UART-Davinci
- es wird nur noch 1 Urlader übersetzt, alle Versionen werden durch kopieren der Defaultconfig erzeugt
- Feature-Bits werden aus Defaultconfig und der Urladerconfig gemerged, nicht die untersten 4 Bits, die bleiben fest
- seit 1.163 ist die IP-Adresse in der Defaultconfig, Urlader mit Urladerconfig haben dann keine IP-Adresse mehr,
  es werden alle variablen Werte ebenfalls aus der Defaultconfig restauriert

    Version 1.168
- Version 1.167 - 1.168 mergen des Branches urlader_davinci mit trunk

    Version 1.169
- Makefile config: Basisadresse der Konfiguration wird dynamisch ermittelt - fix: für Davinci
- *_link_config.xn files entfernt - werden nicht mehr benötigt
- .gdbinit files ins svn
- Davinci: environment, kernelcommandline usw. wird beim Starten des Kernels in Register R2 übergeben, sieh
  kernel/Documentation/arm/Booting
- fix: MTD_COUNT wird fest auf 5 gesetzt, mtd5 wird nur eingerichtet, wenn urlader_config->mtd[5].start != 0 ist


    Version 1.170
- fix: "!" vergessen
    
    Version 1.171
- fix: make_default_config "-firmware_version" funktioniert jetzt auch

    Version 1.172
- Unterstützung ST-Flashs M29W640GH_GL - 2 Reset-Befehle um CFI-Mode zu verlassen
- define URLADER_CONFIG entfernt - wurde nur in tffs.c verwendet
- fix: TFFS_Init MTD_COUNT entfernt - kein Absturz bei fehlendem Tffs
- Dualcolor-LED murks abgeschafft

    Version 1.172
- wenn jffs2_size im Environment gesetzt und der Flashbereich leer ist, wird ein leeres jffs2-Filesystem angelegt

    Version 1.173
- jffs2_size wird in der Configuration angelegt

     Version 1.174
- jffs2_size wird in der Configuration angelegt

    Version 1.175
- Davinci: kernel_args werden gesetzt
- AR7:     kernel_args überarbeitet
- Flashfunktion zum Bufferwrite überarbeitet
- Flashtiming neu gesetzt
- Profi-VoIP-EEPROM: WriteProtect wird endgültig richtig gesetzt - Urladerupdate funktioniert mit EEPROM
    
    Version 1.176
- Profi-VoIP-EEPROM: fix kernel_args_tmp Fehler aus 1.175
    
    Version 1.177
- Profi-VoIP: CPU2 kann per VLYNQ gestartet werden

    Version 1.178
- fix: Linux-kernel flash-update.ko konnte nicht übersetzt werden

    Version 1.179
- fix: FEATURE_BIT_VYLNQ wird auch bei EEPROM gesetzt, ist so nicht beabsichtigt

    Version 1.180
- urlader für Davinci übersetzbar

    Version 1.181
- fix: wieder 2 Reset-Befehle um CFI-Mode bei ST- Flashs zu verlassen

    Version 1.182
- fix: EEPROM-Version Profi-VoIP Clock auf 211MHz, es war angedacht die CPU2 aus einem 25MHz Quarz zu versorgen
- Ausgabe Mips-taktfrequenz ist Abhängig von FEATURE_CPU_QUARZ25
- Profi-VoIP: Anpassung LEDs - alle am Schieberegister angeschlossenen LEDs werden angesteuert
- Unterstützung 5144 (kleine Profi-VoIP)

    Version 1.183
- fix: 7150 GetSystem_Clock lieferte falschen Wert da FEATURE_CPU_QUARZ25 auf alten Boxen nicht in der
  Defaultconfig enthalten ist, analog setzten der Clocks im Bootcode

    Version 1.184
- fix: "to much work for IRQ" im Kernel_26 
- Profi-VoIP: wenn CPU2 syncron läuft wird sie für einen 25MHz Quarz initialisiert
- pre-Urlader & Co sind in urlader.184.eva.production.tar.gz zusammengefasst

    Version 1.185 1.186
- EPHY-Testregister wird beschrieben, fix: für schlechte Verbindung am internen PHY
- keine Unterstützung für INTEL-Flashs mehr
- alle möglichen Quarzkonfigurationen werden unterstützt (auch syncronmode aus 125MHz Systemtakt)
- Makefile aus VERSION ist URLADER_VERSION geworden
- fix: Profi-VoIP 2. CPU versucht nicht mehr die erste zu starten

    Version 1.187 1.188
- fix: Clockeinstellung Sangam-CPUs (liefen nur mit 25 MHz)

    Version 1.189 1.190
- variable HWRevision muss make_default_config mit übergeben werden (war bisher im config-file), wenn die
    HWRevision unveränderlich ist, ist sie weiterhin im config-file

    Version 1.191 
- Davinci: Kernel_args werden richtig terminiert
- Davinci: MMU, DCache und ICache werden eingeschaltet
- Davinci: Watchdog-Reboot funktioniert
- Davinci: läuft mit 297MHz
- Davinci: Filesystem wird in den Ram geladen, Memsize wird entsprechened korrigiert
- Davinci: schnelleres Timing Flash
- Davinci: geändertes Memorylayout

    Version 1.192
- make_default_config mit TR69-Keys
- Davinci: Ansätze von i2c (mangels HW unvollendet)
- Davinci: Ansätze von einer LED-Steuerung (mangels HW unvollendet)
- set_config: per Default keine Debug-Ausgaben

    Version 1.193
- Tools: test_tffs und ram_test - fürs flash_update 
- Davinci: angepasste Banksize 

    Version 1.194 1.195
- Tools ram_test: DebugMeldung entfernt    

    Version 1.196 1.197
- Davinci: mit LED-Steuerung
- Davinci: Kernel_args hoffentlich letzte Version
- Davinci: PLL1 Multiplikator falsch eingestellt
- Tools ram_test: Makefile geändert, kann aus dem Kernel heraus übersetzt werden, ramtest.hex entfernt
- Tools ram_test: tmp_stack + heap aus Linkfile entfernt, memsize wird aus dem Tffs gelesen, 
    Basisadresse RAM aus Endadresse des Urladers berechnet, es werden maximal 10 Fehler in den Flash geschrieben
- Tools ram_test: Initialisierung UART entfällt (wir nur auf laufendem Kontext ausgeführt)
- Tools ram_test: wird ohne URLADER_VERSION übersetzt (vereinfacht Übersetzung im Kernel)

    Version 1.198
- Davinci: länge des Filesystems wird aus dem Superblock des Squashfs gelesen
- Fix: Zusammenbau der kernel_args
- Tools set_config: Gesprächigkeit weiter reduziert
- Makefile: Urladerversion wird aus "svnversion -c" ermittelt
- Flashtiming: 8ns setup, 96ns strobe, 8ns hold Time 
  (Spansion Flash hat Probleme mit alten Timing 56ns setup, 48ns strobe, 16ns hold)

    Version 1.203
- fix: pre_urlader 7170v1
    
    Version 1.203 - 1.264 im Branch Davinci

    Version 1.265
- Stacksize ist über das Makefile einstellbar
- set_config endgültig ohne DebugAusgabe
- angepasstes Flashtiming für Davinci

*/

#endif      /*--- #ifndef _VERSION_H_ ---*/
