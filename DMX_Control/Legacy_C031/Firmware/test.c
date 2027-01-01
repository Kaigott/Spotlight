#include "fixture.h"
#include <assert.h>
#include <stdio.h>
static uint8_t regs[256]={[0x3d]=0x21,[0x3e]=0x49};
static bool rd(uint8_t a,uint8_t k,uint8_t *v){(void)a; *v=regs[k];return true;}
static bool wr(uint8_t a,uint8_t k,uint8_t v){(void)a;regs[k]=v;return true;}
static void prefix(dmx_t *s,uint8_t sc,uint8_t high,uint32_t ms){
    dmx_break(s);dmx_byte(s,sc,ms);
    for(unsigned i=1;i<DMX_ADDRESS;++i)dmx_byte(s,99,ms);
    dmx_byte(s,high,ms);
}
int main(void){
    dmx_t s={0};
    assert(!command(&s,0,true,65535));
    prefix(&s,0,0x12,4);assert(!s.valid);
    dmx_byte(&s,0x34,4);assert(command(&s,4,true,65535)==0x1234);
    prefix(&s,0xcc,7,8);dmx_byte(&s,21,8);assert(s.level==0x1234);
    prefix(&s,0,9,10);dmx_error(&s);dmx_byte(&s,8,11);assert(s.level==0x1234);
    assert(!command(&s,12,false,65535));assert(!command(&s,504,true,65535));
    prefix(&s,0,255,UINT32_MAX-5);dmx_byte(&s,255,UINT32_MAX-5);
    assert(command(&s,1,true,64000)==64000);
    dmx_tick(&s,500);assert(!s.valid);
    uint16_t prev=0;
    for(unsigned i=0;i<65536;++i){
        prefix(&s,0,i>>8,i);dmx_byte(&s,(uint8_t)i,i);
        assert(command(&s,i,true,65535)==i);
        uint16_t cur=command(&s,i,true,64000);assert(cur>=prev);prev=cur;
    }
    assert(fan_begin(FAN_COB,70,65,rd,wr));assert(regs[4]==0x98&&regs[0x1d]==65);
    assert(fan_begin(FAN_BOOST,72,68,rd,wr));assert(regs[0x1d]==68);
    regs[0x3d]=0;assert(!fan_begin(FAN_BOOST,70,65,rd,wr));
    uint8_t data[2]={0};
    for (unsigned i=0;i<4096;++i){
        assert(dac_fast_bytes(i,data));
        assert(data[0]<16 && (((unsigned)data[0]<<8)|data[1])==i);
    }
    assert(!dac_fast_bytes(4096,data));
    float t=0.0f;
    assert(ntc_celsius(2048,&t)&& t>24.9f && t<25.1f);
    assert(ntc_celsius(1024,&t)&& t>51.5f && t<52.5f);
    assert(!ntc_celsius(0,&t) && !ntc_celsius(4095,&t));
    assert(bus_mv(2048,3300)==26406 && bus_mv(4095,3300)==52800);
    assert(!light_request(&s,65535,true,false,24000,50,64000).allowed);
    assert(!light_request(&s,65535,false,true,24000,50,64000).allowed);
    assert(!light_request(&s,65535,true,true,36000,50,64000).allowed);
    assert(!light_request(&s,65535,true,true,42001,0,64000).allowed);
    assert(!light_request(&s,65535,true,true,0,0,64000).allowed);  // USB programming without a pack
    assert(!light_request(&s,65535,true,true,11999,0,64000).allowed);
    assert(!light_request(&s,65535,true,true,12000,3601,64000).allowed);
    assert(!light_request(&s,66035,true,true,12000,0,64000).allowed);
    light_plan p=light_request(&s,65535,true,true,42000,0,64000);
    assert(p.allowed && p.compare==64000 && p.trim==0);
    p=light_request(&s,65535,true,true,12000,3600,64000);
    assert(p.allowed && p.compare==64000 && p.trim==3600);
    assert(aux_ntc_permit(false,false,4095,45.0f));
    assert(aux_ntc_permit(true,true,2048,45.0f));
    assert(!aux_ntc_permit(true,false,2048,45.0f));
    assert(!aux_ntc_permit(true,true,1024,45.0f));
    assert(!aux_ntc_permit(true,true,4095,45.0f));
    assert(!aux_ntc_permit(true,true,0,45.0f));
    assert(!aux_ntc_permit(true,true,2048,126.0f));
    dmx_t status = {.valid=true, .last_ms=0xfffffff0u, .level=0};
    assert(dmx_status(&status,0u));
    assert(!dmx_status(&status,484u));
    status.valid=false;
    assert(!dmx_status(&status,0u));
    assert(!dmx_status(NULL,0u));
    printf("PB5 DMX status passed. ");
    printf("Start slot %u passed. All 65536 levels, timeout, wrap, rejects and mock AMC setup, ADC, 4096 DAC codes and light guards including zero battery, J11 enabled, disabled, stale, hot, open, short and invalid threshold.\n",DMX_ADDRESS);
}
