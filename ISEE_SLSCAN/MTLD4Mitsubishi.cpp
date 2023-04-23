#include "MTLD4Mitsubishi.h"

#define HTONL(n) (((((unsigned long)(n) & 0xFF)) << 24) |       \
                  ((((unsigned long)(n) & 0xFF00)) << 8) |      \
                  ((((unsigned long)(n) & 0xFF0000)) >> 8) |    \
                  ((((unsigned long)(n) & 0xFF000000)) >> 24))

#define NTOHL(n) (((((unsigned long)(n) & 0xFF)) << 24) |       \
                  ((((unsigned long)(n) & 0xFF00)) << 8) |      \
                  ((((unsigned long)(n) & 0xFF0000)) >> 8) |    \
                  ((((unsigned long)(n) & 0xFF000000)) >> 24))
//本机字节序和网络字节序的转化