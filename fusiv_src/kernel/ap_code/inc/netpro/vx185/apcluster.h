/**
 * Copyright (C) 2007-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation. 
 *
 * File name    : apcluster.h                                                         	*
 * Author       : Ikanos Communications  [ jpattar@ikanos.com ]							*
 * Version      :                                                                       *
 * Date         : 08th Oct 2009                                                         *
 * Info			: This file contains cluster structure. This structure will have      	*
 *                pointer to allocated cluster from BM and the state of the cluster.    *
 */

/*_____________________________________Header Gaurd_____________________________________*/

#ifndef _APCLUSTER_H_
#define _APCLUSTER_H_

#define	RX_CLUSTER_BUSY  	2 	//Cluster is being used,  
#define	RX_CLUSTER_AVAILABLE  	1 	//BM as allocated a new cluster, ready to use
#define	RX_CLUSTER_REQUEST	0	//Done with cluster, request for new allocation



/*_________________________________struct apCluster_s__________________________________*/
typedef struct apCluster_s
{
	void		*cluster;	//SDRAM location
	unsigned char   state;          //States of apClusterState_e
}apCluster_t;

/*_____________________________________Header Gaurd_____________________________________*/
#endif	//_APCLUSTER_H_ end of header gaurd
