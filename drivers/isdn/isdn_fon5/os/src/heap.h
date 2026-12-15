/*---------------------------------------------------------------------------*\
 * heap.h
 * Copyright (C) 2002, AVM GmbH. All rights reserved.
 * 
 * This Software is  free software. You can redistribute and/or
 * modify such free software under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 * 
 * The free software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * Lesser General Public License for more details.
 * 
 * You should have received a copy of the GNU Lesser General Public
 * License along with this Software; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA, or see
 * http://www.opensource.org/licenses/lgpl-license.html
 * 
 * Contact: AVM GmbH, Alt-Moabit 95, 10559 Berlin, Germany, email: info@avm.de
 */

#if !defined (__heap_h__)
#define __heap_h__

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct {
	
	unsigned	free_count;
	unsigned	free_size;
	unsigned	free_max;
	unsigned	free_min;

	unsigned	used_count;
	unsigned	used_size;
	unsigned	used_max;
	unsigned	used_min;
	unsigned	used_total;
	
	unsigned	mem_in_use;
	unsigned	free_error;
	unsigned	alloc_error;

} heap_info;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void * heap_init (void * base, unsigned size);
extern void heap_exit (void * heap);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void * heap_alloc (void * heap, unsigned size);
extern void heap_free (void * heap, void * mem);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#endif
