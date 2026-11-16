/*

 * socket-client.h
 *
 *  Created on: Nov 10, 2022
 *      Author: janoko
 */

#ifndef QUECTEL_EC25_SOCKET_CLIENT_H_
#define QUECTEL_EC25_SOCKET_CLIENT_H_

#include <quectel-ec25/conf.h>
#if QTEL_EN_FEATURE_SOCKET

#include <quectel-ec25.h>
#include <quectel-ec25/types.h>
#include <quectel-ec25/socket.h>

#define QTEL_SOCK_UDP    0
#define QTEL_SOCK_TCPIP  1

#ifndef QTEL_SOCK_RECV_POLL_MS
#define QTEL_SOCK_RECV_POLL_MS                 2000
#endif

/* QTEL_SockClient_SendData failure codes (other negative returns mean the
 * socket is not ready, nothing was sent). */
#define QTEL_SOCK_SEND_ERR_RETRY               (-1)
#define QTEL_SOCK_SEND_ERR_FATAL               (-2)

#define QTEL_SOCK_EVENT_ON_OPENING             0x01
#define QTEL_SOCK_EVENT_ON_OPENED              0x02
#define QTEL_SOCK_EVENT_ON_OPENING_ERROR       0x04
#define QTEL_SOCK_EVENT_ON_RECEIVED            0x08
#define QTEL_SOCK_EVENT_ON_CLOSING             0x10
#define QTEL_SOCK_EVENT_ON_CLOSED              0x20
#define QTEL_SOCK_EVENT_ON_RECV_DATA_AVAILABLE 0x40

typedef enum {
  QTEL_SOCK_STATE_CLOSE,
  QTEL_SOCK_STATE_OPENING,
  QTEL_SOCK_STATE_WAIT_PDP_ACTIVE,
  QTEL_SOCK_STATE_OPEN,
  QTEL_SOCK_STATE_CLOSING,
} QTEL_SocketClient_State_t;


typedef struct QTEL_SocketClient_t {
  struct QTEL_Socket_HandlerTypeDef *socketManager;
  QTEL_SocketClient_State_t state;

  uint8_t events;               // Events flag
  int8_t  linkNum;
  uint8_t type;                 // SIM_SOCK_UDP or SIM_SOCK_TCPIP

  // configuration
  struct {
    uint32_t timeout;
    uint32_t openingTimeout;
    uint32_t closingTimeout;
//    uint8_t  autoReconnect;
//    uint16_t reconnectingDelay;
  } config;

  // tick register for delay and timeout
  struct {
//    uint32_t reconnDelay;
    uint32_t opening;
    uint32_t connecting;
    uint32_t closing;
    uint32_t recvPoll;
  } tick;

  // server
  char     host[64];
  uint16_t port;
  uint8_t  isSSL;


  void *buffer;

  // listener
  struct {
    void (*onConnecting)(void);
    void (*onConnected)(void);
    void (*onConnectingError)(void);
    void (*onClosed)(void);
    void (*onReceived)(void *buffer);
  } listeners;
} QTEL_SocketClient_t;


// SOCKET
QTEL_Status_t QTEL_SockClient_Init(QTEL_SocketClient_t*, const char *host, uint16_t port, void *buffer);
QTEL_Status_t QTEL_SockClient_SetEvents(QTEL_SocketClient_t*, uint8_t events);
QTEL_Status_t QTEL_SockClient_CheckEvents(QTEL_SocketClient_t*);
QTEL_Status_t QTEL_SockClient_OnNetOpened(QTEL_SocketClient_t*);
QTEL_Status_t QTEL_SockClient_OnPoweredDown(QTEL_SocketClient_t*);
QTEL_Status_t QTEL_SockClient_Loop(QTEL_SocketClient_t*);
void          QTEL_SockClient_SetBuffer(QTEL_SocketClient_t*, void *buffer);
QTEL_Status_t QTEL_SockClient_Open(QTEL_SocketClient_t*, QTEL_HandlerTypeDef*, uint32_t timeout);
QTEL_Status_t QTEL_SockClient_Close(QTEL_SocketClient_t*, uint32_t timeout);
int           QTEL_SockClient_SendData(QTEL_SocketClient_t*, uint8_t *data, uint16_t length);


#endif /* QTEL_EN_FEATURE_SOCKET */
#endif /* QUECTEL_EC25_SOCKET_CLIENT_H_ */
