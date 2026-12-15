/****************************************************************************
*  Sourcefile: protrace.c
*
*  Copyright (C): AVM GmbH, Germany
*
*  Programmer: JBA  
*
*****************************************************************************
*  Description: Create a passive TCP socket and output DECT trace data 
*               via this socket
*
*****************************************************************************
*  History:
*  2008.06.02: Started
*
****************************************************************************/

#include "driver/os_src/rtxdef.h"
#include "driver/os_src/portdef.h"
#include "driver/os_src/projcfg.h"

// Kernel
#include "driver/os_src/kernel.h"
#include <linux/env.h>
#include <linux/zugriff.h>

// standard includes
#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/gfp.h>
#include <linux/slab.h>
#include <linux/env.h>

// specific includes
#include "driver/dect_src/ksocktypes.h"
// #include "driver/dect_src/ksockendian.h"
#include "driver/dect_src/ksocklist.h"
#include "driver/dect_src/ksocktcp.h"
#include "driver/dect_src/protrace.h"

#include "driver/os_src/dect_debug.h"

#define MAX_PROTRACE_INSTANCES                  8

#define PROTRACE_TCP_TX_PACKETS                 8
#define PROTRACE_TCP_TX_PACKET_BUFFER_SIZE      2048
#define PROTRACE_TCP_RX_PACKETS                 8
#define PROTRACE_TCP_RX_PACKET_BUFFER_SIZE      2048

struct TracePoolSet
{
    TCPAPPL ksockTcp;
};

struct KsockPacket
{
    DWORD  inUse;
    TCPPKT tcpControl;
    DWORD  bufferProcessIndex;
    DWORD  bufferSize;
    BYTE   *buffer;
};

struct KsockPacketPool
{
    DWORD              numberPackets;
    struct KsockPacket *packet;
    DWORD              cacheSize;
    DWORD              cacheFilling;
    BYTE               *cacheBuffer;
};

#define TRACE_CHANNEL_SET_UNASSIGNED    0xFFFF

#define TRACE_CHANNEL_STATE_IDLE        0
#define TRACE_CHANNEL_STATE_ESTABLISHED 1

struct TraceChannelSet
{
    WORD                   state;
    HANDLE                 hConn;
    struct KsockPacketPool txPool;
    struct KsockPacketPool rxPool;
};

struct TracePoolSet    tracePoolSet;
struct TraceChannelSet traceChannelSet[MAX_PROTRACE_INSTANCES];
TCPAPPLFUNCTABLE       ksockTcpEventHandler;
int                    protraceInitialized = 0;

DWORD KsockPacketPoolInit( struct KsockPacketPool *ksockPacketPool, DWORD numPackets, DWORD bufSize, DWORD cacSize)
{
    DWORD indexPacket;

    if ( ksockPacketPool && !ksockPacketPool->packet)
    {
        ksockPacketPool->packet = ( struct KsockPacket *)kmalloc( ( sizeof( struct KsockPacket) * numPackets) + ( bufSize * numPackets) + cacSize, GFP_ATOMIC);
        if ( ksockPacketPool->packet)
        {
            memset( ksockPacketPool->packet, 0, ( sizeof( struct KsockPacket) * numPackets) + ( bufSize * numPackets) + cacSize);
            ksockPacketPool->numberPackets = numPackets;
            for ( indexPacket = 0; indexPacket < numPackets; indexPacket++)
            {
                ksockPacketPool->packet[indexPacket].buffer     = ( ( BYTE *)ksockPacketPool->packet) + ( sizeof( struct KsockPacket) * numPackets) + ( bufSize * indexPacket);
                ksockPacketPool->packet[indexPacket].bufferSize = bufSize;
            }
            ksockPacketPool->cacheBuffer  = ( ( BYTE *)ksockPacketPool->packet) + ( sizeof( struct KsockPacket) * numPackets) + ( bufSize * indexPacket);
            ksockPacketPool->cacheSize    = cacSize;
            ksockPacketPool->cacheFilling = 0;
            return 0;
        }
        return 2;
    }
    return 1;
}

DWORD KsockPacketPoolDeinit( struct KsockPacketPool *ksockPacketPool)
{
    if ( ksockPacketPool && ksockPacketPool->packet)
    {
        ksockPacketPool->numberPackets = 0;
        Free( ksockPacketPool->packet);
        ksockPacketPool->packet = 0;
        return 0;
    }
    return 1;
}

DWORD KsockPacketPoolInUseCount( struct KsockPacketPool *ksockPacketPool)
{
    DWORD indexPacket;
    DWORD inUseCount;

    inUseCount = 0;
    if ( ksockPacketPool)
        for ( indexPacket = 0; indexPacket < ksockPacketPool->numberPackets; indexPacket++)
            if ( ksockPacketPool->packet[indexPacket].inUse)
                inUseCount++;
    return inUseCount;
}


struct KsockPacket *KsockPacketPoolAlloc( struct KsockPacketPool *ksockPacketPool, DWORD priority)
{
    DWORD indexPacket;

    if ( priority > 100)
        priority = 0;
    
    if ( ksockPacketPool && ksockPacketPool->packet && ( ( KsockPacketPoolInUseCount( ksockPacketPool) * 100) < ( ksockPacketPool->numberPackets * ( 100 - priority))))
        for ( indexPacket = 0; indexPacket < ksockPacketPool->numberPackets; indexPacket++)
            if ( !ksockPacketPool->packet[indexPacket].inUse)
            {
                ksockPacketPool->packet[indexPacket].inUse = 1;
                return &ksockPacketPool->packet[indexPacket];
            }
    
    DEB_PROTRACE( "PROTRACE TCP PKT alloc failed\n");
    return 0;
}

DWORD KsockPacketPoolFreeByControl( struct KsockPacketPool *ksockPacketPool, PTCPPKT tcpControl)
{
    DWORD indexPacket;

    if ( ksockPacketPool)
    {
        for ( indexPacket = 0; indexPacket < ksockPacketPool->numberPackets; indexPacket++)
            if ( ksockPacketPool->packet[indexPacket].inUse
              && ( &ksockPacketPool->packet[indexPacket].tcpControl == tcpControl))
            {
                ksockPacketPool->packet[indexPacket].inUse = 0;
                return 0; // OK, free
            }
        return 2; // packet not found
    }
    return 1; // invalid instance
}

DWORD KsockPacketPoolFreeAll( struct KsockPacketPool *ksockPacketPool)
{
    DWORD indexPacket;
    DWORD freeCount;

    freeCount = 0;
    if ( ksockPacketPool)
        for ( indexPacket = 0; indexPacket < ksockPacketPool->numberPackets; indexPacket++)
            if ( ksockPacketPool->packet[indexPacket].inUse)
            {
                ksockPacketPool->packet[indexPacket].inUse = 0;
                freeCount++;
            }
    return freeCount;
}

void KsockPacketPoolResetCache( struct KsockPacketPool *ksockPacketPool)
{
    if ( ksockPacketPool)
        ksockPacketPool->cacheFilling = 0;
}

DWORD KsockPacketPoolAddCache( struct KsockPacketPool *ksockPacketPool, BYTE *buffer, DWORD bufferLength)
{
    if ( ksockPacketPool)
    {
        if ( ( ksockPacketPool->cacheFilling + bufferLength) <= ksockPacketPool->cacheSize)
        {
            memcpy( &ksockPacketPool->cacheBuffer[ksockPacketPool->cacheFilling], buffer, bufferLength);
            ksockPacketPool->cacheFilling += bufferLength;
            return 0;
        }
        memcpy( &ksockPacketPool->cacheBuffer[ksockPacketPool->cacheFilling], buffer, ksockPacketPool->cacheSize - ksockPacketPool->cacheFilling);
        ksockPacketPool->cacheFilling = ksockPacketPool->cacheSize;
        return 2; // not enough space
    }
    return 1; // invalid instance
}

BYTE *KsockPacketPoolGetCache( struct KsockPacketPool *ksockPacketPool, DWORD *cacFilling)
{
    if ( ksockPacketPool)
    {
        if ( cacFilling)
            *cacFilling = ksockPacketPool->cacheFilling;
        return ksockPacketPool->cacheBuffer;
    }
    return 0;
}

DWORD KsockPacketPoolUsedCache( struct KsockPacketPool *ksockPacketPool, DWORD usedLength)
{
    if ( ksockPacketPool)
    {
        if ( ksockPacketPool->cacheFilling >= usedLength)
        {
            memcpy( ksockPacketPool->cacheBuffer, &ksockPacketPool->cacheBuffer[usedLength], ksockPacketPool->cacheFilling - usedLength);
            ksockPacketPool->cacheFilling -= usedLength;
            return 0;
        }
        ksockPacketPool->cacheFilling = 0;
        return 2; // invalid used length
    }
    return 1; // invalid instance
}

WORD PROTRACE_GetFreeTraceChannelSet( void)
{
    WORD indexTraceChannelSet;

    for (  indexTraceChannelSet = 0; indexTraceChannelSet < MAX_PROTRACE_INSTANCES; indexTraceChannelSet++)
        if ( traceChannelSet[indexTraceChannelSet].state == TRACE_CHANNEL_STATE_IDLE)
            return indexTraceChannelSet;
    return TRACE_CHANNEL_SET_UNASSIGNED;
}

WORD PROTRACE_TraceChannelSetsInUse( void)
{
    WORD indexTraceChannelSet;
    WORD traceChannelSetsInUse = 0;

    for (  indexTraceChannelSet = 0; indexTraceChannelSet < MAX_PROTRACE_INSTANCES; indexTraceChannelSet++)
        if ( traceChannelSet[indexTraceChannelSet].state != TRACE_CHANNEL_STATE_IDLE)
            traceChannelSetsInUse++;
    return traceChannelSetsInUse;
}

WORD PROTRACE_GetTraceChannelSetByHandle( HANDLE hConn)
{
    WORD indexTraceChannelSet;

    for (  indexTraceChannelSet = 0; indexTraceChannelSet < MAX_PROTRACE_INSTANCES; indexTraceChannelSet++)
        if ( ( traceChannelSet[indexTraceChannelSet].state == TRACE_CHANNEL_STATE_ESTABLISHED)
          && ( traceChannelSet[indexTraceChannelSet].hConn == hConn))
            return indexTraceChannelSet;
    return TRACE_CHANNEL_SET_UNASSIGNED;
}

DWORD PROTRACE_KsockTcpEventHandler( PTCPEVENTINFO ksockTcpEventInfo)
{
    WORD               indexTraceChannelSet;
    struct KsockPacket *rxPacket;
    BYTE               *scanBuffer;
    DWORD              scanIndex;
    DWORD              scanLength = 0;

    switch ( ksockTcpEventInfo->Code)
    {
        case TCPEVENT_OFFER	:
            DEB_PROTRACE( "PROTRACE TCP socket event offer: %lX\n", ( unsigned long)ksockTcpEventInfo->Conn);
            
            indexTraceChannelSet = PROTRACE_GetFreeTraceChannelSet();
            if ( indexTraceChannelSet != TRACE_CHANNEL_SET_UNASSIGNED)
            {
                DEB_PROTRACE( "PROTRACE TCP socket: %lX, assign to trace channel set %d\n", ( unsigned long)ksockTcpEventInfo->Conn, indexTraceChannelSet);
                
                traceChannelSet[indexTraceChannelSet].state = TRACE_CHANNEL_STATE_ESTABLISHED;
                traceChannelSet[indexTraceChannelSet].hConn = ksockTcpEventInfo->Conn;

                KsockTcpAccept( &tracePoolSet.ksockTcp,
                                ksockTcpEventInfo->Conn,
                                ksockTcpEventInfo->Data.Offer.RmtAddr,
                                ksockTcpEventInfo->Data.Offer.RmtPort,
                                ( void *)( DWORD)indexTraceChannelSet);
            }
            else
                KsockTcpDisconnect( &tracePoolSet.ksockTcp, ( PTCPCONN)ksockTcpEventInfo->Conn);
            break;

        case TCPEVENT_CONNECTED	:
            DEB_PROTRACE( "PROTRACE TCP socket event connected: %lX\n", ( unsigned long)ksockTcpEventInfo->Conn);

            indexTraceChannelSet = PROTRACE_GetTraceChannelSetByHandle( ksockTcpEventInfo->Conn);
            if ( indexTraceChannelSet != TRACE_CHANNEL_SET_UNASSIGNED)
            {
                DEB_PROTRACE( "PROTRACE TCP socket: %lX, trace channel set %d\n", ( unsigned long)ksockTcpEventInfo->Conn, indexTraceChannelSet);
                
                rxPacket = KsockPacketPoolAlloc( &traceChannelSet[indexTraceChannelSet].rxPool, 0);
                if ( rxPacket)
                {
                    KsockPacketPoolResetCache( &traceChannelSet[indexTraceChannelSet].rxPool);
                    rxPacket->tcpControl.Buf = rxPacket->buffer;
                    rxPacket->tcpControl.Len = rxPacket->bufferSize;
                    rxPacket->tcpControl.Ctx = ( void *)( DWORD)indexTraceChannelSet;
                    KsockTcpRcvPkt( &tracePoolSet.ksockTcp,
                                    traceChannelSet[indexTraceChannelSet].hConn,
                                    &rxPacket->tcpControl);

                    SendMailP1( FP_CCF_TASK, FP_MAC_FRAME_TRACE_DATA_REQ, 1);
                }
                else
                    KsockTcpDisconnect( &tracePoolSet.ksockTcp, ( PTCPCONN)traceChannelSet[indexTraceChannelSet].hConn);
            }
            break;

        case TCPEVENT_DISCONNECTED	:
            // DEB_PROTRACE( "PROTRACE TCP socket event disconnected: %lX\n", ( unsigned long)ksockTcpEventInfo->Conn);

            indexTraceChannelSet = PROTRACE_GetTraceChannelSetByHandle( ksockTcpEventInfo->Conn);
            if ( indexTraceChannelSet != TRACE_CHANNEL_SET_UNASSIGNED)
            {
                // DEB_PROTRACE( "PROTRACE TCP socket: %lX, trace channel set %d\n", ( unsigned long)ksockTcpEventInfo->Conn, indexTraceChannelSet);
                
                KsockPacketPoolFreeAll( &traceChannelSet[indexTraceChannelSet].txPool);
                KsockPacketPoolFreeAll( &traceChannelSet[indexTraceChannelSet].rxPool);
                traceChannelSet[indexTraceChannelSet].state = TRACE_CHANNEL_STATE_IDLE;
                    
                if ( !PROTRACE_TraceChannelSetsInUse())
                    SendMailP1( FP_CCF_TASK, FP_MAC_FRAME_TRACE_DATA_REQ, 0);
            }
            break;
        case TCPEVENT_SENDCOMP :
            // DEB_PROTRACE( "PROTRACE TCP socket event sendcomp: %X\n", ksockTcpEventInfo->Conn);
            
            indexTraceChannelSet = PROTRACE_GetTraceChannelSetByHandle( ksockTcpEventInfo->Conn);
            if ( indexTraceChannelSet != TRACE_CHANNEL_SET_UNASSIGNED)
            {
                // DEB_PROTRACE( "PROTRACE TCP socket: %X, trace channel set %d, control %lX\n", ksockTcpEventInfo->Conn, indexTraceChannelSet, ( ( PTCPEVENTINFO)ksockTcpEventInfo)->Data.SendComp.Pkt);
                
                KsockPacketPoolFreeByControl( &traceChannelSet[indexTraceChannelSet].txPool, ( ( PTCPEVENTINFO)ksockTcpEventInfo)->Data.SendComp.Pkt);
            }
            break;

        case TCPEVENT_RECVCOMP :
            DEB_PROTRACE( "PROTRACE TCP socket event recvcomp: %lX\n", ( unsigned long)ksockTcpEventInfo->Conn);

            indexTraceChannelSet = PROTRACE_GetTraceChannelSetByHandle( ksockTcpEventInfo->Conn);
            if ( indexTraceChannelSet != TRACE_CHANNEL_SET_UNASSIGNED)
            {
                // DEB_PROTRACE( "PROTRACE TCP socket: %lX, trace channel set %d\n", ( unsigned long)ksockTcpEventInfo->Conn, indexTraceChannelSet);
                
                if ( !ksockTcpEventInfo->Data.RecvComp.Status
                  && ksockTcpEventInfo->Data.RecvComp.Pkt->Len)
                {
                    KsockPacketPoolAddCache( &traceChannelSet[indexTraceChannelSet].rxPool,
                                             ( BYTE *)ksockTcpEventInfo->Data.RecvComp.Pkt->Buf,
                                             ksockTcpEventInfo->Data.RecvComp.Pkt->Len);
                    scanBuffer = KsockPacketPoolGetCache( &traceChannelSet[indexTraceChannelSet].rxPool, &scanLength);
                    scanIndex  = 0;
                    
                    DEB_PROTRACE( "PROTRACE TCP receive [%*B]\n", scanLength, scanBuffer);
                    
                    if ( ( scanLength >= sizeof( struct ProtraceFixedHeader))
                      && ( extract_le_unaligned_dword( &( ( struct ProtraceFixedHeader *)scanBuffer)->magicSignature) == PROTRACE_MAGIC_SIGNATURE)
                      && ( extract_le_unaligned_word( &( ( struct ProtraceFixedHeader *)scanBuffer)->version) == PROTRACE_VERSION_1)
                      && ( scanLength >= ( sizeof( struct ProtraceFixedHeader) + extract_le_unaligned_word( &( ( struct ProtraceFixedHeader *)scanBuffer)->totalLength)))
                      && ( extract_le_unaligned_word( &( ( struct ProtraceFixedHeader *)scanBuffer)->totalLength) >= sizeof( BYTE)))
                    { 
                        struct ProtraceFlexHeader *flexHeader = ( struct ProtraceFlexHeader *)( scanBuffer + sizeof( struct ProtraceFixedHeader));
                        
                        DEB_PROTRACE( "valid length, %d\n", flexHeader->flexHeaderLength);

                        if ( ( extract_le_unaligned_word( &( ( struct ProtraceFixedHeader *)scanBuffer)->totalLength) >= sizeof( struct ProtraceFlexHeader))
                          && ( flexHeader->flexHeaderLength >= ( sizeof( struct ProtraceFlexHeader) - sizeof( BYTE))))
                        {
                            DEB_PROTRACE( "valid command, %d,%d\n", extract_le_unaligned_word( &flexHeader->command), extract_le_unaligned_word( &flexHeader->subCommand));
                            
                            if ( extract_le_unaligned_word( &flexHeader->subCommand) == PROTRACE_SUB_COMMAND_REQ)
                            {
                                switch ( extract_le_unaligned_word( &flexHeader->command))
                                {
                                    case PROTRACE_COMMAND_MAC_TRACE_CONTROL :
                                        if ( ( extract_le_unaligned_word( &( ( struct ProtraceFixedHeader *)scanBuffer)->totalLength) >= ( sizeof( struct ProtraceFlexHeader) + sizeof( BYTE))))
                                        {
                                            uint8 *macTraceControlData = scanBuffer + sizeof( struct ProtraceFixedHeader) + sizeof( BYTE) + flexHeader->flexHeaderLength;

                                            if ( ( extract_le_unaligned_word( &( ( struct ProtraceFixedHeader *)scanBuffer)->totalLength) >= ( sizeof( struct ProtraceFlexHeader) + sizeof( BYTE) + macTraceControlData[0])))
                                            {
                                                DEB_PROTRACE( "valid trace control, %*B\n", macTraceControlData[0] + sizeof( BYTE), macTraceControlData);
                                                PROTRACE_TraceCommand_DECT_MAC_Control( macTraceControlData, macTraceControlData[0] + sizeof( BYTE));
                                            }
                                        }
                                        break;
                                }
                            }
                        }
                        scanIndex = sizeof( struct ProtraceFixedHeader) + extract_le_unaligned_word( &( ( struct ProtraceFixedHeader *)scanBuffer)->totalLength);
                    }
                    else
                        scanIndex = scanLength;

                    KsockPacketPoolUsedCache( &traceChannelSet[indexTraceChannelSet].rxPool, scanIndex);
                    
                    rxPacket = KsockPacketPoolAlloc( &traceChannelSet[indexTraceChannelSet].rxPool, 0);
                    if ( rxPacket)
                    {
                        rxPacket->tcpControl.Buf = rxPacket->buffer;
                        rxPacket->tcpControl.Len = rxPacket->bufferSize;
                        rxPacket->tcpControl.Ctx = ( void *)( DWORD)indexTraceChannelSet;
                        KsockTcpRcvPkt( &tracePoolSet.ksockTcp,
                                        traceChannelSet[indexTraceChannelSet].hConn,
                                        &rxPacket->tcpControl);
                    }
                }
                KsockPacketPoolFreeByControl( &traceChannelSet[indexTraceChannelSet].rxPool, ksockTcpEventInfo->Data.RecvComp.Pkt);
            }
            break;

        default :
            DEB_PROTRACE( "PROTRACE TCP socket event handler funktion: %lX\n", ksockTcpEventInfo->Code);
            break;
    }
    return 0;
}

void PROTRACE_TraceData_DECT_MAC_Frame( WORD endpointType, BYTE *macBuffer, WORD macBufferLength)
{
    WORD               indexTraceChannelSet;
    struct KsockPacket *txPacket;
    BYTE               *pBuffer;

    for (  indexTraceChannelSet = 0; indexTraceChannelSet < MAX_PROTRACE_INSTANCES; indexTraceChannelSet++)
        if ( traceChannelSet[indexTraceChannelSet].state == TRACE_CHANNEL_STATE_ESTABLISHED)
        {
            txPacket = KsockPacketPoolAlloc( &traceChannelSet[indexTraceChannelSet].txPool, 0);
            if ( txPacket)
            {
                txPacket->tcpControl.Buf = txPacket->buffer;
                txPacket->tcpControl.Ctx = ( void *)( DWORD)indexTraceChannelSet;
                txPacket->tcpControl.Len = 0;
                
                pBuffer = txPacket->tcpControl.Buf;
                set_le_unaligned_dword( &( ( struct ProtraceFixedHeader *)pBuffer)->magicSignature, PROTRACE_MAGIC_SIGNATURE);
                set_le_unaligned_word( &( ( struct ProtraceFixedHeader *)pBuffer)->version, PROTRACE_VERSION_1);
                set_le_unaligned_word( &( ( struct ProtraceFixedHeader *)pBuffer)->totalLength, sizeof( struct ProtraceFlexHeader) 
                                                                                              + sizeof( WORD) 
                                                                                              + macBufferLength);
                txPacket->tcpControl.Len += sizeof( struct ProtraceFixedHeader);
                
                pBuffer += sizeof( struct ProtraceFixedHeader);
                ( ( struct ProtraceFlexHeader *)pBuffer)->flexHeaderLength = sizeof( struct ProtraceFlexHeader) - 1;
                set_le_unaligned_word( &( ( struct ProtraceFlexHeader *)pBuffer)->endpointType, endpointType);
                set_le_unaligned_word( &( ( struct ProtraceFlexHeader *)pBuffer)->endpointSubType, PROTRACE_ENDPOINT_SUBTYPE_DEFAULT);
                set_le_unaligned_word( &( ( struct ProtraceFlexHeader *)pBuffer)->command, PROTRACE_COMMAND_TRACE_DATA_DECT_MAC_FRAME);
                set_le_unaligned_word( &( ( struct ProtraceFlexHeader *)pBuffer)->subCommand, PROTRACE_SUB_COMMAND_IND);
                set_le_unaligned_dword( &( ( struct ProtraceFlexHeader *)pBuffer)->commandFlags, 0);
                set_le_unaligned_dword( &( ( struct ProtraceFlexHeader *)pBuffer)->referenceNumber, 0);
                txPacket->tcpControl.Len += sizeof( struct ProtraceFlexHeader);
                
                pBuffer += sizeof( struct ProtraceFlexHeader);
                set_le_unaligned_word( pBuffer, macBufferLength);
                pBuffer += sizeof( WORD);
                memcpy( pBuffer, macBuffer, macBufferLength);
                txPacket->tcpControl.Len += ( sizeof( WORD) + macBufferLength);

                KsockTcpSndPkt( &tracePoolSet.ksockTcp,
                                traceChannelSet[indexTraceChannelSet].hConn,
                                &txPacket->tcpControl);
                
                // DEB_PROTRACE( "PROTRACE MAC TCP socket send %X, control %lX\n", traceChannelSet[indexTraceChannelSet].hConn, &txPacket->tcpControl);
            }
        }
}

void PROTRACE_TraceData_DECT_DLC_Frame( WORD endpointType, 
                                        BYTE direction, 
                                        BYTE partToActAs, 
                                        BYTE mcei, BYTE reserved, 
                                        BYTE *dlcBuffer, 
                                        WORD dlcBufferLength, 
                                        BYTE *pmidBuffer, 
                                        BYTE pmidBufferLength)
{
    WORD               indexTraceChannelSet;
    struct KsockPacket *txPacket;
    BYTE               *pBuffer;
                
    DEB_PROTRACE( "[%d]Data: %*B\n", direction, dlcBufferLength, dlcBuffer);

    for (  indexTraceChannelSet = 0; indexTraceChannelSet < MAX_PROTRACE_INSTANCES; indexTraceChannelSet++)
        if ( traceChannelSet[indexTraceChannelSet].state == TRACE_CHANNEL_STATE_ESTABLISHED)
        {
            txPacket = KsockPacketPoolAlloc( &traceChannelSet[indexTraceChannelSet].txPool, 0);
            if ( txPacket)
            {
                txPacket->tcpControl.Buf = txPacket->buffer;
                txPacket->tcpControl.Ctx = ( void *)( DWORD)indexTraceChannelSet;
                txPacket->tcpControl.Len = 0;
                
                pBuffer = txPacket->tcpControl.Buf;
                set_le_unaligned_dword( &( ( struct ProtraceFixedHeader *)pBuffer)->magicSignature, PROTRACE_MAGIC_SIGNATURE);
                set_le_unaligned_word( &( ( struct ProtraceFixedHeader *)pBuffer)->version, PROTRACE_VERSION_1);
                set_le_unaligned_word( &( ( struct ProtraceFixedHeader *)pBuffer)->totalLength, sizeof( struct ProtraceFlexHeader) 
                                                                                              + sizeof( struct Protrace_DECT_DLC_Header) 
                                                                                              + sizeof( WORD) 
                                                                                              + dlcBufferLength
                                                                                              + ( ( pmidBuffer && pmidBufferLength) ? ( sizeof( BYTE) + pmidBufferLength) : 0));
                txPacket->tcpControl.Len += sizeof( struct ProtraceFixedHeader);
                
                pBuffer += sizeof( struct ProtraceFixedHeader);
                ( ( struct ProtraceFlexHeader *)pBuffer)->flexHeaderLength = sizeof( struct ProtraceFlexHeader) - 1;
                set_le_unaligned_word( &( ( struct ProtraceFlexHeader *)pBuffer)->endpointType, endpointType);
                set_le_unaligned_word( &( ( struct ProtraceFlexHeader *)pBuffer)->endpointSubType, PROTRACE_ENDPOINT_SUBTYPE_DEFAULT);
                set_le_unaligned_word( &( ( struct ProtraceFlexHeader *)pBuffer)->command, PROTRACE_COMMAND_TRACE_DATA_DECT_DLC_FRAME);
                set_le_unaligned_word( &( ( struct ProtraceFlexHeader *)pBuffer)->subCommand, PROTRACE_SUB_COMMAND_IND);
                set_le_unaligned_dword( &( ( struct ProtraceFlexHeader *)pBuffer)->commandFlags, 0);
                set_le_unaligned_dword( &( ( struct ProtraceFlexHeader *)pBuffer)->referenceNumber, 0);
                txPacket->tcpControl.Len += sizeof( struct ProtraceFlexHeader);
                
                pBuffer += sizeof( struct ProtraceFlexHeader);
                ( ( struct Protrace_DECT_DLC_Header *)pBuffer)->dlcHeaderLength  = sizeof( struct Protrace_DECT_DLC_Header) - 1;
                ( ( struct Protrace_DECT_DLC_Header *)pBuffer)->direction        = direction;
                ( ( struct Protrace_DECT_DLC_Header *)pBuffer)->partToActAs      = partToActAs;
                ( ( struct Protrace_DECT_DLC_Header *)pBuffer)->mcei             = mcei;
                ( ( struct Protrace_DECT_DLC_Header *)pBuffer)->reserved         = reserved;
                txPacket->tcpControl.Len += sizeof( struct Protrace_DECT_DLC_Header);

                pBuffer += sizeof( struct Protrace_DECT_DLC_Header);
                set_le_unaligned_word( pBuffer, dlcBufferLength);
                pBuffer += sizeof( WORD);
                memcpy( pBuffer, dlcBuffer, dlcBufferLength);
                txPacket->tcpControl.Len += ( sizeof( WORD) + dlcBufferLength);

                if ( pmidBuffer && pmidBufferLength)
                {
                    pBuffer += dlcBufferLength;
                    pBuffer[0] = pmidBufferLength;
                    pBuffer += sizeof( BYTE);
                    memcpy( pBuffer, pmidBuffer, pmidBufferLength);
                    txPacket->tcpControl.Len += ( sizeof( BYTE) + pmidBufferLength);
                }

                KsockTcpSndPkt( &tracePoolSet.ksockTcp,
                                traceChannelSet[indexTraceChannelSet].hConn,
                                &txPacket->tcpControl);
                
                DEB_PROTRACE( "PROTRACE DLC TCP socket send %X, control %lX\n", traceChannelSet[indexTraceChannelSet].hConn, &txPacket->tcpControl);
            }
        }
}

int PROTRACE_Init( void)
{
    WORD  indexTraceChannelSet;
    ULONG addr = 0;
    char  *oem;

    if ( !protraceInitialized)
    {
        memset( &tracePoolSet, 0, sizeof( struct TracePoolSet));
        memset( traceChannelSet, 0, sizeof( struct TraceChannelSet) * MAX_PROTRACE_INSTANCES);

        for (  indexTraceChannelSet = 0; indexTraceChannelSet < MAX_PROTRACE_INSTANCES; indexTraceChannelSet++)
        {
            if ( KsockPacketPoolInit( &traceChannelSet[indexTraceChannelSet].txPool, 
                                      PROTRACE_TCP_TX_PACKETS, 
                                      PROTRACE_TCP_TX_PACKET_BUFFER_SIZE, 
                                      0))
            {
                PROTRACE_Deinit();
                return 1;
            }
            if ( KsockPacketPoolInit( &traceChannelSet[indexTraceChannelSet].rxPool, 
                                      PROTRACE_TCP_RX_PACKETS, 
                                      PROTRACE_TCP_RX_PACKET_BUFFER_SIZE, 
                                      PROTRACE_TCP_RX_PACKET_BUFFER_SIZE * 2))
            {   
                PROTRACE_Deinit();
                return 2;
            }
        }

        if ( ( oem = prom_getenv( "firmware_version"))
          && ( !strncmp( oem, "tcom", sizeof( "tcom") - 1) 
            || !strncmp( oem, "congstar", sizeof( "congstar") - 1))) 
            addr = htonl( 0x7F000001L); // bind socket to 127.0.0.1 only 

        ksockTcpEventHandler.EventHandler = ( TCPAPPL_EVENTHANDLER)PROTRACE_KsockTcpEventHandler;
        if ( KsockTcpInit( &tracePoolSet.ksockTcp,
                           MAX_PROTRACE_INSTANCES,
                           addr,
                           htons( 51111),
                           &ksockTcpEventHandler))
        {
            DEB_PROTRACE( "PROTRACE TCP socket failed\n");
            PROTRACE_Deinit();
            return 3; // TCP socket failed
        }
        protraceInitialized = 1;
        DEB_PROTRACE( "PROTRACE Init\n");
    }
    
    return 0; // OK, or allready initialized
}

void PROTRACE_Deinit( void)
{
    WORD indexTraceChannelSet;
    
    for (  indexTraceChannelSet = 0; indexTraceChannelSet < MAX_PROTRACE_INSTANCES; indexTraceChannelSet++)
    {
        KsockPacketPoolDeinit( &traceChannelSet[indexTraceChannelSet].rxPool);
        KsockPacketPoolDeinit( &traceChannelSet[indexTraceChannelSet].txPool);
    }

    if ( protraceInitialized)
    {
        KsockTcpDeinit( &tracePoolSet.ksockTcp);
        protraceInitialized = 0;
    }

    DEB_PROTRACE( "PROTRACE Deinit\n");
}
