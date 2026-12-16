#ifndef _ACSRPC_H_
#define _ACSRPC_H_

/*---------------------------------------------------------------------------*\
    Das hier ist die Definition der (A)VM (CS)ock (R)emote (P)rocedure (C)alls

    Grundsätzlicher Aufbau:
    - Server/Client Architektur sowohl über TCP als auch Unix Streams
    - Der Nutzer dieser Schnittstelle definiert ein oder mehrere Interfaces
      die wiederum mehrere Funktionen/IDs haben können und die wiederum
      jeweils eine vom Nutzer fest definierte Parameterliste
    - Server und Client können mehrere Interfaces und Streams verwalten
    - Zwischen zwei Prozessen gibt es einen Stream über den mehrere Interface
      ausgehandelt werden können
    - Neben den Parameter muß der Nutzer auch die Richtung der "Funktionsaufrufe"
      definieren, was impliziet durch Makros in den Funktions-IDs kodiert wird.
    - Jeder "Funktionsaufruf" teilt sich auf jeder "Seite" in genau zwei Teile:
      Ein Sende- und ein Recv-Aufruf. Sprich:
      Je nachdem wer der Initiator ist wird erst ein Request gesendet und dann
      ein ACK empfangen oder man empfängt eine Request-Anfrage und sendet daraufhin
      die ACK-Antwort.
      Wer bei einer bestimmten Funktion keine ACK-Antwort braucht muß/kann dieses
      explizit bei der Parameterbeschreibung angeben.
    - Für die Recvs wird ein Array mit IDs und Callbacks übergeben auf die
      man reagieren will. Nicht angegebene IDs werden internen gehandhabt.
    - Es gibt auch "Special-Control-IDs" so daß man z.B. alle Fehlerfälle in einem
      eigenen Callback sowohl komplett abfangen kann als auch nur für die IDs bei
      denen kein eigener Callback gesetzt ist
      Weitere Special-Control-IDs gibt es einfach auf Nachfrage.
    - Bei einem Verbindungsverlust oder Timeouts werden alle zugehörigen offenen
      Anfrage mit Fehlercodes beantwortet. Der Nutzer brauch Handles und Co.
      also nicht unbedingt noch extra mit speichern.
    - Die Schnittstelle ist komplett asycnchron und braucht keine extra Threads,
      was deren Nutzung auf der anderen Seite aber auch etwas komplexer macht.
      Wer möchte kann sich gerne die Schnittstelle durch Einführung von eigenen Threads
      synchronisieren - wenn gewünscht kann ich dafür auch API-Funktionen einführen.
      Man muß aber dann aufpassen nicht in DeadLocks zu landen!

    Abhängigkeiten:
    - Die Lib basiert auf der CSock und erwartet das deren "Zustand" extern geregelt wird.
      Also das csock_init, -_exit und -_select außerhalb dieser Lib aufgerufen werden.
    - Ansonsten gelt noch die "üblichen Sachen" zur CSock:
        - beim Linker die pthread-Lib vor der CSock-Lib angeben
        - in Multithreading-Umgebungen dafür sorgen, daß die komplette Socket-Kommuinkation
          in einem einzigen Thread erfolgt
    - Die MXML-Lib wird zudem auch noch benötigt

\*---------------------------------------------------------------------------*/

#include "datastruct.h"
//#include <mxml.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#pragma pack(1)
typedef struct {
    uint32_t count;     // Keine Size, sondern die Anzahl der Elemente im Pointer!
    void    *ptr;
} rpc_array_t;
#pragma pack()

#define rpc_array_cast(array, type, pos)        (((type *)(array)->ptr)[pos])


/*---------------------------------------------------------------------------*\
    RPC spezifische typedefs

    Zur Info:
    char *params_req/params_ack Typen:
        v       Void = Es gibt keine Antwort (ist der einzige Param-Type in params_ack)
        1       Byte/Char
        2       Word
        4       DWord
        s       String (const char *)
        x       mxml-node *
        d       datastruct_t *
        D       datastruct_t
        L       Liste des folgenden Types (z.B.: L{s} = Liste von Strings, ist eine "lq_List" [Kein Pointer darauf!!])
        A       Array des folgenden Types (z.B.: A{s} = Ein rpc_array_t, der "ptr" ist dann ein char **)
        B       Byte-Array (effektivere kurzform für A{1})
        {}      SubStruct
    !!-- Wer noch andere Typen braucht einfach asap bei mir melden. --!!

    void *params:
        Ist ein Pointer auf eine "pragma(1)-struct" die so aufgebaut ist wie
        in der zugehörigen char *params definiert.

        Wer für C eine bessere Idee dazu hat gerne mitteilen. Mein Wunsch
        wäre ein Interface wie DistributedRuby zu haben was mit C,C++ leider
        nicht so richtig geht.
        Die Alternative wäre das jeder selber parsed und switch was ja gerade
        fehleranträchtig ist und deswegen vermieden werden sollte.

    Listen:
        Es gibt hier drei Möglichkeiten:
        Pointer-Arrays, einfach oder doppelt verkettete Listen
        Da die Pointer-Arrays seit deren Nutzung in den MiniD-Plugins bei mir
        einen recht negativen, umständlicchen und statischen Touch haben tendiere
        ich zu doppelt verketten Listen - Stelle aber den Punkt zur Diskusssion.
        Alternativ könnte man auch zwei Listen-Arten einführen:
        statisch und dynamisch
        (sprich Pointer-Arrays und doppelt verkettete Listen).
        Ich sehe momentan aber keinen Vorteil davon zwei Listen-Arten einzuführen.
\*---------------------------------------------------------------------------*/

typedef sinfo_t (*rpc_callback_t) (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle, sinfo_t status, void *params);
// sofern es sich um eine "request-id" handelt und der Rückgabewert == sv_pending ist kümmert sich der Nutzer um die
// Antwort ansonsten nutzt die Lib den Rückgabewert als Antwort-Status
// bei "ack-ids" wird der Rückgabewert ignoriert

#define rpc_id_cntl(id)             ((id) | 0x00000000)     // Control-IDs - werden von der API definiert
#define rpc_id_2srv(id)             ((id) | 0x10000000)     // Anfragen vom Client an den Server
#define rpc_id_2cln(id)             ((id) | 0x20000000)     // Anfragen/Events vom Server an den Client
//#define rpc_id_both(id)             ((id) | 0x30000000)     // Anfragen die in beide Richtungen laufen - wird das überhaupt gebraucht?

typedef struct {
    uint32_t       id;
    const char    *params_req;      // Format-Codierung des Request
    const char    *params_ack;      // Format-Codierung des zugehürigen ACKs
} rpc_idparams_t;

typedef struct {
    const char    *name;
    uint32_t       version;
} rpc_ifaceinfo_t;

typedef struct {
    uint32_t       id;
    rpc_callback_t callback;
} rpc_idcallback_t;


/*---------------------------------------------------------------------------*\
    Control-IDs
\*---------------------------------------------------------------------------*/

#define RPCID_CONTROL_ENDOFLIST         rpc_id_cntl (0x00)
#define RPCID_CONTROL_CLOSED            rpc_id_cntl (0x01)
#define RPCID_CONTROL_CONNECTED         rpc_id_cntl (0x02)
#define RPCID_CONTROL_AUTHENTICATED     rpc_id_cntl (0x03)
#define RPCID_CONTROL_EVERY_ERROR       rpc_id_cntl (0x10)  // Bei JEDEM(!) Fehler wird dieser Callback aufgerufen
#define RPCID_CONTROL_UNHAND_ERROR      rpc_id_cntl (0x20)  // Aufruf nur wenn Fehler und kein passender Callback
#define RPCID_CONTROL_UNHAND_ID         rpc_id_cntl (0x21)  // Aufruf nur wenn kein passender Callback vorhanden ist

/*---------------------------------------------------------------------------*\
    An- und Abmeldung von Interfaces und Verbindungen
\*---------------------------------------------------------------------------*/

IMPORT sinfo_t         rpc_addiface   (const rpc_ifaceinfo_t *iface_info, const rpc_idparams_t *iface_params,
                                       const hunion_t iface_handle, const rpc_idcallback_t *srv_callbacks);
IMPORT void            rpc_delifaces  (void);

// Infos dazu:
// - Der Callback beim rpc_listen ist optional und zudem etwas anders definiert, da er nur Close handhaben muß.
// - rpc_connect versucht bis zum rpc_close oder bis rpc_timeout "erreicht" ist immer wieder sich zu verbinden
// - Wenn srv_callbacks == 0 dann wird das iface wird nur zusammen mit rpc_connect genutzt
// - Wenn cln_callbacks == 0 dann werden die srv_callbacks aus rpc_addiface genommen

/*---------------------------------------------------------------------------*\
    Close
\*---------------------------------------------------------------------------*/

IMPORT void            rpc_close           (rpc_sockdata_t *rsock);
IMPORT void            rpc_close_all       (void);


/*---------------------------------------------------------------------------*\
    Abfrage der rsock- bzw. der Daten-Queue sowie Suche nach rsocks
\*---------------------------------------------------------------------------*/

IMPORT int             rpc_isempty         (void);                  // 1 == empty, 0 == none
IMPORT int             rpc_isidle          (rpc_sockdata_t *rsock); // 1 == idle, 0 == busy

IMPORT rpc_sockdata_t *rpc_find_iface      (const rpc_ifaceinfo_t *iface_info, rpc_sockdata_t *last_rsock);
// Suche einen aktiven rsock für ein bestimmtes interface
// last_rsock ist der letzte gefundenen (=> die Suche fängt mit last_rsock = 0 an)


/*---------------------------------------------------------------------------*\
    Informations-Abfrage sowie Callbacks ändern
\*---------------------------------------------------------------------------*/

IMPORT const char   *rpc_get_iface_name    (rpc_sockdata_t *rsock);
IMPORT uint32_t      rpc_get_iface_version (rpc_sockdata_t *rsock);
IMPORT hunion_t      rpc_get_iface_handle  (rpc_sockdata_t *rsock);
IMPORT hunion_t      rpc_get_user_handle   (rpc_sockdata_t *rsock);
IMPORT hunion_t     *rpc_user_handle       (rpc_sockdata_t *rsock);
IMPORT hunion_t     *rpc_iface_handle      (const rpc_ifaceinfo_t *iface_info);

IMPORT void          rpc_change_callback   (rpc_sockdata_t *rsock, uint32_t id, const rpc_callback_t callback);
IMPORT void          rpc_change_callbacks  (rpc_sockdata_t *rsock, const rpc_idcallback_t *callbacks);


/*---------------------------------------------------------------------------*\
    Sende-Routinen
    - Fehler beim Senden werden über den zugehörigen Callback mitgeteilt,
      so dass nur an einer Stelle eine Status-Prüfung notwendig ist
    - Bei rpc_send_ack_wrn* dürfen nur Warnungen (> i_Pending) als status übergeben werden
    - Bei rpc_send_ack_err darf status nur Fehlerwerte (< i_Okay) enthalten
    - Der ACK zu rpc_send_auth_pass kommt per RPCID_CONTROL_AUTHENTICATED
\*---------------------------------------------------------------------------*/

IMPORT void rpc_send_req       (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle, ...);
IMPORT void rpc_send_req_v     (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle, va_list args);
IMPORT void rpc_send_req_s     (rpc_sockdata_t *rsock, uint32_t id, hunion_t handle, void *params);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

IMPORT void rpc_send_ack       (rpc_sockdata_t *rsock, hunion_t handle, ...);
IMPORT void rpc_send_ack_v     (rpc_sockdata_t *rsock, hunion_t handle, va_list args);
IMPORT void rpc_send_ack_s     (rpc_sockdata_t *rsock, hunion_t handle, void *params);

IMPORT void rpc_send_ack_wrn   (rpc_sockdata_t *rsock, sinfo_t status, hunion_t handle, ...);
IMPORT void rpc_send_ack_wrn_v (rpc_sockdata_t *rsock, sinfo_t status, hunion_t handle, va_list args);
IMPORT void rpc_send_ack_wrn_s (rpc_sockdata_t *rsock, sinfo_t status, hunion_t handle, void *params);

IMPORT void rpc_send_ack_err   (rpc_sockdata_t *rsock, sinfo_t status, hunion_t handle);

/*---------------------------------------------------------------------------*\
    Timeout für rpc_send_req Aufrufe
    - 0 = Timeout deaktiviert (Default Einstellung)
    - Es wird eine Liste von Interface RPCIDs übergeben. Liste endet wie üblich mit RPCID_CONTROL_ENDOFLIST
    - Die Timeouts können jederzeit geändert werden, die Änderung hat aber nur auf darauf
      folgende rpc_send_req Aufrufe eine Auswirkung
    - Besonderheit:
      Für den RPCID_CONTROL_CONNECTED kann als einzigen Control-RPCID auch ein Timeout eingestellt
      werden und der gilt nachträglich für das gerade laufende Connect.
\*---------------------------------------------------------------------------*/

IMPORT void rpc_timeout        (rpc_sockdata_t *rsock, uint32_t secs, ...);


/*---------------------------------------------------------------------------*\
    Ein paar Structs für mögliche Grundtypen
\*---------------------------------------------------------------------------*/
#pragma pack(1)

struct rpcparam_byte {
    uint8_t byte;
};

struct rpcparam_sbyte {
    int8_t sbyte;
};

struct rpcparam_word {
    uint16_t word;
};

struct rpcparam_sword {
    int16_t sword;
};

struct rpcparam_dword {
    uint32_t dword;
};

struct rpcparam_sdword {
    int32_t sdword;
};

struct rpcparam_string {
    const char *string;
};

struct rpcparam_dwordstring {
    uint32_t    dword;
    const char *string;
};

struct rpcparam_array {
    rpc_array_t array;
};

struct rpcparam_list {
    lq_List list;
};

struct rpcparam_twodword {
    uint32_t    dword1;
    uint32_t    dword2;
};

struct rpcparam_threedwordarray {
    uint32_t    dword1;
    uint32_t    dword2;
    uint32_t    dword3;
    rpc_array_t array;
};

struct rpcparam_twodwordstring {
    uint32_t    dword1;
    uint32_t    dword2;
    const char *string;
};

struct rpcparam_twodwordtwostring {
    uint32_t    dword1;
    uint32_t    dword2;
    const char *string1;
    const char *string2;
};

struct rpcparam_twodwordthreestring {
    uint32_t    dword1;
    uint32_t    dword2;
    const char *string1;
    const char *string2;
    const char *string3;
};

#pragma pack()
/*---------------------------------------------------------------------------*\
    Wrapper um csock_select zur Code-Vereinfachung

    Ist ganz optional. Es kann auch jeder andere csock_select-Aufruf verwendet
    werden, aber es gibt auch eben welche die solche wie hier haben möchten.
\*---------------------------------------------------------------------------*/

IMPORT void    rpc_csock_select_connection_loop (void);    // Looped solange noch RPC-Server oder -Clients vorhanden sind
IMPORT void    rpc_csock_adjust_loop_count (int count);    // Hiermit läßt sich die connection_loop auch nutzen, wenn man
                                                           // neben RPC noch andere Socket-Arten nutzt. Beim Anlegen den
                                                           // Count erhöhen und beim Close wieder ernierdrigen.

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif
