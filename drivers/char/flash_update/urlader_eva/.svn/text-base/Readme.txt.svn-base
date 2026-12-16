Urlader EVA Gebrauchsübersicht:

Produktionsfiles:
==================

urlader.[Versionsnummer].eva.pre                            rudimentärer Urlader für Boundary Scan
urlader.[Versionsnummer].eva.production.rafi                Urlader zum update des pre-Urladers
make_default_config.exe                                     Tool zur Erstellung einer Binären Konfiguration aus Textfile

boxspezifische Files:
=======================

urlader.Fritz_Box*.[Versionsnummer].config                  Textfile mit Urladerkonfiguration der entsprechenden Box
urlader.Fritz_Box*.[Versionsnummer].eva.new.update.rafi     Updatefile für ar7_manager (mit Default_config)

make_urlader_config
-------------------

    erstellt eine binaere Urlader- Configuration,
    die in den Flash geschrieben wird.
    Die binäre Configurationsdatei darf nicht laenger als 1020 Bytes sein!

    use: make_urlader_config -i config_file.in -o config_file.out [-options]
        -i                  - Inputfile - ist eine Textdatei
        -o                  - Outputfile

    optionale Parameter:
        -s                  - silent
    folgende Parameter können auch im config_file.in mit angegeben werden:
        -memory             - Basisadresse der Konifguration (default = 0x94600700)
        -maca               - MAC Adresse Format: xx:xx:xx:xx:xx:xx
        -macb               - MAC Adresse Format: xx:xx:xx:xx:xx:xx
        -macwlan            - MAC Adresse Format: xx:xx:xx:xx:xx:xx
        -macdsl             - MAC Adresse Format: xx:xx:xx:xx:xx:xx
        -usb_board_mac      - MAC Adresse Format: xx:xx:xx:xx:xx:xx
        -usb_rndis_mac      - MAC Adresse Format: xx:xx:xx:xx:xx:xx
        -bluetooth          - MAC Adresse Format: xx:xx:xx:xx:xx:xx
        -reserved           - MAC Adresse Format: xx:xx:xx:xx:xx:xx
        -firmware_version   - OEM der Fritzbox
        -hw_revision        - Hardware-Revision
        -tr69
        -big_endian         

Handhabung Produktion:
======================

1.  Erstellen einer Urladerkonfiguration mit make_default_config.exe
    make_default_config.exe -i urlader.Fritz_Box*.[Versionnummer].config -o config.Fritz_Box 
    
    - zusätzlich können Mac-Adressen und OEM (firmware_version) angegeben werden (siehe Parameterliste)
    - wenn in der Datei urlader.Fritz_Box*.[Versionnummer].config keine HWRevision enthalten ist,
      muß der Parameter -hw_revision mit übergeben werden. Das trifft auf alle Boxen zu auf denen Wlan_cal
      aufgerufen wird bzw. finalize aufgerufen wird
    - make_default_config.exe -help gibt eine kurze Übersicht aus

    ACHTUNG:    der Parameter -memory ist die Adresse, an der sich die Defaultkonfiguration zur Laufzeit
                des Urladers befindet. Hier ist bereits der richtige Wert per Default eingestellt!!!
                Der Parameter -memory muss also nicht mit angegeben werden. Man sollte ihn nur verwenden
                wenn man genau! weiss was man da macht!!!

2.  flashen des pre-Urladers und der binären Konfiguration (config.Fritz_Box aus Punkt 1)
    
    - die Konfiguration muss direkt nach dem pre-Urlader geflasht werden
      ------------------------------------------------------------------

    ---------------------------------------------------------
    | pre-Urlader                       | Konfiguration     |
    ---------------------------------------------------------
    ^                                   ^                   ^
    StartAdresse Flash                  Ende pre-Urlader    Ende pre-Urlader + 1020 Bytes
    0x90000000                          0x90000B60          0x900005FC

    ! die angegebenen Adressen sind Beispiele und können je nach Länge des pre-Urladers variieren !
    - im Beispiel ist pre-Urlader 2912 Bytes lang, die binäre Konfiguration ist immer 1020 Bytes lang -

3.  starten der Box und durchführen eines production-Urladerupdates mit ar7_manager
    
    ar7_manager -URaw urlader.[Versionsnummer].eva.production.rafi

4.  die Box sollte nun mit einem Urlader starten, der eine gültige Defaultkonfiguration hat. Wenn
    eine Konfiguration mit Mac-Adressen erstellt wurde, sollte der Urlader diese verwenden.


ACHTUNG: für die SpeedportW722 muss als Parameter -memory 0x81000000 übergeben werden + -big_endian gesetzt sein
