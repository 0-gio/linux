/*
 *
 * static_notifier.h
 * Description:
 * Initialization mechanism for drivers that execute its callbacks after a certain event.

  This file is provided under a dual BSD/GPLv2 license.  When using or
  redistributing this file, you may do so under either license.

  GPL LICENSE SUMMARY

  Copyright(c) 2018 Intel Corporation.

  This program is free software; you can redistribute it and/or modify
  it under the terms of version 2 of the GNU General Public License as
  published by the Free Software Foundation.

  This program is distributed in the hope that it will be useful, but
  WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
  General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program; if not, write to the Free Software
  Foundation, Inc., 51 Franklin St - Fifth Floor, Boston, MA 02110-1301 USA.
  The full GNU General Public License is included in this distribution
  in the file called LICENSE.GPL.


  Contact Information:
  Intel Corporation
  2200 Mission College Blvd.
  Santa Clara, CA  97052

  BSD LICENSE

  Copyright(c) 2018 Intel Corporation. All rights reserved.

  Redistribution and use in source and binary forms, with or without
  modification, are permitted provided that the following conditions
  are met:

    * Redistributions of source code must retain the above copyright
      notice, this list of conditions and the following disclaimer.

    * Redistributions in binary form must reproduce the above copyright
      notice, this list of conditions and the following disclaimer in
      the documentation and/or other materials provided with the
      distribution.

    * Neither the name of Intel Corporation nor the names of its
      contributors may be used to endorse or promote products derived
      from this software without specific prior written permission.

  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
  "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
  A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
  OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
  SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
  LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
  THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
  (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#ifndef _STATIC_NOTIFIER_H_
#define _STATIC_NOTIFIER_H_

#include <linux/compiler.h>

/*
 * Static notifier mechanism.
 *
 * Sometimes we need to call a list of functions after a certain event has happened.
 * This time we could use static notifier mechanism, if its important for us to have
 * these list at compilation time already.
 * We add functions to certain section and, then, then could execute them all in once.
 * The main difference from linux notifier chains (described in <linux/notifier.h>)
 * is that we add all callbacks to chain at the moment of linking.
 */


/* Pointer to a function that will execute after some event */
typedef int (*static_notifier_cb_t)(void);


/* Special section in code where we will store all pointers to the functions.
 * Extern __start_section, __stop_section variables that mark start/end of section.
 * These symbols created automatically by linker when we insert any element to the section - "section"
 */
#define POPULATE_SECTION_SYMBOLS(section)	extern static_notifier_cb_t \
						__PASTE(__start_, section)[], \
						__PASTE(__stop_, section)[]


/* Creates callback element(f) in section(s).
 * They all will be executed in static_notifier_call()
 */
#ifdef MODULE
# define STATIC_NOTIFIER_REGISTER(s,f)
#else
# define STATIC_NOTIFIER_REGISTER(s,f)		static static_notifier_cb_t \
						__UNIQUE_ID(__static_notifier_callback_##f) \
						__section(s) __used = (f)
#endif


/* Stub to create empty section if no callback is registered */
# define STATIC_NOTIFIER_REGISTER_STUB(s)	static static_notifier_cb_t \
						__UNIQUE_ID(__static_notifier_callback_STUB)[0] \
						__section(s) __used


# define static_notifier_call(s)		do { \
							static_notifier_cb_t *p; \
							STATIC_NOTIFIER_REGISTER_STUB(s); \
							POPULATE_SECTION_SYMBOLS(s); \
							for(p=__PASTE(__start_,s); p<__PASTE(__stop_,s); p++) \
								if(*p)(*p)(); \
						} while(0);

#endif /* ! _STATIC_NOTIFIER_H_ */

