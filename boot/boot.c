typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
static volatile u8 *const uart=(void*)0x10000000;
static volatile unsigned initialized;
static void print(const char *s){while(*s){while(!(uart[5]&32)){} uart[0]=(u8)*s++;}}
static void finish(unsigned ok){*(volatile u32*)0x100000=ok?0x5555:0x13333;for(;;){}}
static u64 rot(u64 x,unsigned b){return (x<<b)|(x>>(64-b));}
#define ROUND do {v0+=v1;v1=rot(v1,13);v1^=v0;v0=rot(v0,32);v2+=v3;v3=rot(v3,16);v3^=v2;v0+=v3;v3=rot(v3,21);v3^=v0;v2+=v1;v1=rot(v1,17);v1^=v2;v2=rot(v2,32);}while(0)
static u64 mac(const u8 *p,unsigned n){
 u64 k0=0x0706050403020100ULL,k1=0x0f0e0d0c0b0a0908ULL;
 u64 v0=0x736f6d6570736575ULL^k0,v1=0x646f72616e646f6dULL^k1,v2=0x6c7967656e657261ULL^k0,v3=0x7465646279746573ULL^k1;
 unsigned i=0;while(n-i>=8){u64 m=0;for(unsigned j=0;j<8;j++)m|=(u64)p[i+j]<<(8*j);v3^=m;ROUND;ROUND;v0^=m;i+=8;}
 u64 m=(u64)n<<56;for(unsigned j=0;i+j<n;j++)m|=(u64)p[i+j]<<(8*j);
 v3^=m;ROUND;ROUND;v0^=m;v2^=255;ROUND;ROUND;ROUND;ROUND;return v0^v1^v2^v3;
}
#include "firmware.h"
void boot_main(void){
 print("BOOT: reset\n");
 if(initialized){print("FAIL: BSS\n");finish(0);}
 u8 vector[15];for(unsigned i=0;i<15;i++)vector[i]=i;
 if(mac(vector,15)!=0xa129ca6149be45e5ULL){print("FAIL: MAC selftest\n");finish(0);}
 if(mac((const u8*)firmware,sizeof firmware)!=expected_tag){print("BOOT: REJECT\n");finish(1);}
 print("BOOT: AUTHENTICATED\n");initialized=1;
 u32 result=((u32(*)(void))(unsigned long)firmware)();
 if(result!=42){print("FAIL: APP\n");finish(0);}
 print("APP: EXECUTED\n");finish(1);
}
