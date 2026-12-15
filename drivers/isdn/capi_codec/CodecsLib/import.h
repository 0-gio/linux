/*
 * $Id: import.h,v 1.11 2005-07-22 16:52:28 calle Exp $
 *
 * $Log: import.h,v $
 * Revision 1.11  2005-07-22 16:52:28  calle
 * - Fuer Linux korrigiert.
 *
 * Revision 1.10  2005/02/09 16:39:29  calle
 * Define NOEXPORT. Usage:
 *    void somefunction(void) NOEXPORT;
 *    int dh_sip NOEXPORT = -1;
 *
 * Revision 1.9  2004/11/16 12:45:43  calle
 * Neue Automake/Autoconfversion.
 *
 * Revision 1.8  2004/11/08 16:51:40  calle
 * Aenderung an IMPORTVAR.
 *
 * Revision 1.7  2004/11/08 14:23:13  calle
 * Aenderungen fuer MIPS.
 *
 * Revision 1.6  2004/09/08 08:51:37  calle
 * C++ Komentare in C-Kommentare geaendert (Compilerwarnings).
 *
 * Revision 1.5  2004/07/06 12:24:14  calle
 * IMPORTVAR als extern "C" wenn C++.
 *
 * Revision 1.4  2001/12/04 17:38:58  calle
 * - Bei LINK_STATICALLY wurden die Macros nicht neu gesetzt.
 *
 * Revision 1.3  2001/11/08 12:32:58  calle
 * - USE_LIB_AS_C ist Vergangenheit.
 *
 * Revision 1.2  2000/11/20 15:12:28  udo
 * - Support zum Erzeugen der AVMCSOCK als statische Library
 *
 * Revision 1.1  1999/01/29 16:31:44  calle
 * Vergessene H-Files.
 *
 * Revision 1.2  1999/01/29 14:12:31  calle
 * Die utillib und conflib in avmcsock und lolalib aufgeteilt und
 * alle Projectfile angepasst. utillib.c exportiert jetzt __time().
 * Udo's tolle Funktion wird jetzt per #define statt time()
 * benutzt.
 *
 * Revision 1.1  1999/01/28 10:34:36  calle
 * utillib.def ueberfluessig gemacht.
 *
 */

#undef GLOBALVAR
#if defined(__cplusplus)
#define GLOBALVAR	extern "C"
#else
#define GLOBALVAR
#endif

#ifndef LINK_STATICALLY
#   ifdef WIN32
#      undef IMPORT
#      undef IMPORTVAR
#      undef EXPORT
#      undef EXPORTVAR
#      ifdef EXPORT_MODULE
#         define IMPORT __declspec(dllexport)
#         define IMPORTVAR	GLOBALVAR __declspec(dllexport)
#      else
#         define IMPORT extern __declspec(dllimport)
#         define IMPORTVAR 	GLOBALVAR __declspec(dllimport)
#      endif
#      define EXPORT __declspec(dllexport)
#   else
#      undef IMPORT
#      undef IMPORTVAR
#      undef EXPORT
#      undef EXPORTVAR
#   endif
#else
#   undef IMPORT
#   undef IMPORTVAR
#   undef EXPORT
#   undef EXPORTVAR
#endif

#ifndef IMPORT
#define IMPORT	extern
#endif

#ifndef EXPORT
#define EXPORT
#endif

#ifndef IMPORTVAR
#if defined(__cplusplus)
#define IMPORTVAR extern "C"
#else
#define IMPORTVAR IMPORT
#endif
#endif

#ifndef EXPORTVAR
#define EXPORTVAR GLOBALVAR EXPORT
#endif

#ifdef __GNUC__
#define NOEXPORT __attribute__((visibility("hidden")))
#else
#define NOEXPORT
#endif
