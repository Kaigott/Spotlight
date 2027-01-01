#include "fixture.h"
void dmx_break(dmx_t *s) { s->collecting=true; s->next=0; }
void dmx_error(dmx_t *s) { s->collecting=false; }
void dmx_byte(dmx_t *s, uint8_t data, uint32_t ms) {
    if (!s->collecting) return;
    const uint16_t slot=s->next++;
    if (slot==0 && data!=0) { s->collecting=false; return; }
    if (slot==DMX_ADDRESS) s->coarse=data;
    if (slot==DMX_ADDRESS+1u) {
        s->level=(uint16_t)(((uint16_t)s->coarse<<8)|data);
        s->valid=true;
        s->last_ms=ms;
        s->collecting=false;
    }
}
void dmx_tick(dmx_t *s, uint32_t ms) {
    if ((uint32_t)(ms-s->last_ms)>=LOSS_MS) s->valid=false;
}
uint16_t command(const dmx_t *s, uint32_t ms, bool thermal_permit, uint16_t period) {
    if (!thermal_permit || !s->valid || (uint32_t)(ms-s->last_ms)>=LOSS_MS)
        return 0;
    // PWM mode 1, ARR=period-1. CCR=period is true continuous ON.
    return (uint16_t)(((uint32_t)s->level*period+32767u)/65535u);
}
bool fan_begin(uint8_t a, uint8_t local, uint8_t remote, read_reg rd, write_reg wr) {
    uint8_t v;
    if (!rd || !wr || (a!=FAN_COB && a!=FAN_BOOST) ||
        local==0 || remote==0 || local>125 || remote>125) return false;
    if (!rd(a,0x3d,&v) || v!=0x21 || !rd(a,0x3e,&v) || v!=0x49) return false;
    // Start from reset. Software duty, active low at IC, inverted at fan.
    // 25 kHz from PWM-MODE strap and reset frequency bits. Two tach pulses/rev.
    const uint8_t setup[][2]={
        {0x00,0x10},  // STOP monitoring while setting limits, FAN-FAULT enabled
        {0x04,0x98},  // required MODE, OVREN, preserve reserved bit 3
        {0x1b,local}, {0x1d,remote},
        {0x01,0x3f},  // leave supply on, TACH-MODE=1, TACH-EN=1, PWM-EN=1
        {0x22,0xff},  // request full speed for startup
        {0x00,0x11}   // START. Poll faults and tach in main loop
    };
    for (unsigned i=0;i<sizeof setup/sizeof setup[0];++i)
        if (!wr(a,setup[i][0],setup[i][1])) return false;
    for (unsigned i=1;i<sizeof setup/sizeof setup[0];++i) {
        if (setup[i][0]==0x22) continue; // actual duty can change during startup
        if (!rd(a,setup[i][0],&v) || v!=setup[i][1]) return false;
    }
    return true; // registers only, never use as thermal_permit by itself
}

#include <math.h>
bool ntc_celsius(uint16_t raw, float *temperature) {
    if (!temperature || raw<=16 || raw>=4079) return false;
    // At 25 C the probe equals the 10 k pull-up. R28..30 / R34 feed high-Z ADCs.
    float t=1.0f/(1.0f/298.15f+logf((float)raw/(4095.0f-raw))/3960.0f)-273.15f;
    if (!(t>=-40.0f && t<=125.0f)) return false;
    *temperature=t;
    return true;
}
bool aux_ntc_permit(bool enabled, bool fresh, uint16_t raw, float limit_C) {
    if (!enabled) return true;
    float temp;
    return fresh && limit_C > -40.0f && limit_C <= 125.0f
           && ntc_celsius(raw, &temp) && temp < limit_C;
}
uint32_t bus_mv(uint16_t raw, uint16_t vdda_mv) {
    if (raw>4095 || vdda_mv<3000 || vdda_mv>3600) return 0;
    return ((uint32_t)raw*vdda_mv*16u+2047u)/4095u;
}
bool dac_fast_bytes(uint16_t code, uint8_t data[2]) {
    if (code>4095 || !data) return false;
    data[0]=(uint8_t)(code>>8); // C1:C0=00, PD1:PD0=00, D11..D8
    data[1]=(uint8_t)code;      // D7..D0. No EEPROM write.
    return true;
}
light_plan light_request(const dmx_t *s, uint32_t ms, bool cooled, bool headroom,
                         uint32_t pack_mv, uint16_t trim, uint16_t period) {
    light_plan p={0,0,false};
    // Prototype policy. Reject an unqualified analog command instead of
    // restoring full peak current at the same duty when the supply rises.
    if (!s || !period || !cooled || !headroom || pack_mv<12000u || pack_mv>42000u ||
        trim>3600u || (pack_mv>=36000u && trim!=0u) ||
        !s->valid || (uint32_t)(ms-s->last_ms)>=LOSS_MS) return p;
    p.compare=command(s,ms,true,period);
    p.trim=trim;
    p.allowed=true;
    return p;
}

// Drive Rev H PB5 high for an accepted pair, including valid zero brightness.
bool dmx_status(const dmx_t *s, uint32_t ms) {
    return s && s->valid && (uint32_t)(ms - s->last_ms) < LOSS_MS;
}
