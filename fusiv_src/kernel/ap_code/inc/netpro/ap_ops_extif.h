/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation. 
 */
extern int apInitOperation(void *address, unsigned int numEntries);
extern apOps_t *apAddOperation(unsigned char type, apOps_t *apOps);
extern int apDelOperation(apOps_t *apOps);
extern int apUpdOperation(apOps_t *apOps, apOps_t *apNewOps);
extern void apAttachRFTOperation(unsigned short index, apFlowEntry_t *pFlow, apOps_t *apOps);
extern void apAttachIPv6RFTOperation(unsigned short index, apIpv6FlowEntry_t *pFlow, apOps_t *apOps);
extern void apAttachBFTOperation(unsigned short index, apNewBridgeEntry_t *pFlow, apOps_t *apOps,
							UCHAR egressApId,UCHAR egressIndex);
extern void apRemoveRFTOperation(unsigned short index, apFlowEntry_t *pFlow);
extern void apRemoveIPv6RFTOperation(unsigned short index, apIpv6FlowEntry_t *pFlow);
extern void apRemoveBFTOperation(unsigned short index, apNewBridgeEntry_t *pFlow);
extern void apRemoveAndDelIPv6RFTOperation(unsigned short index, apIpv6FlowEntry_t *pFlow);
extern void apRemoveAndDelRFTOperation(unsigned short index, apFlowEntry_t *pFlow);
extern void apInitMeshMCentry(apNewBridgeEntry_t * flowEntry,int optType );
extern void apAddMeshEgressList( UCHAR apId,apNewBridgeEntry_t * pBridgePtr,UCHAR EgressIndex);
