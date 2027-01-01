#ifndef FIXTURE_H
#define FIXTURE_H
#include <stdint.h>
#include <stdbool.h>
#ifndef DMX_ADDRESS
#define DMX_ADDRESS 1u
#endif
#if DMX_ADDRESS < 1 || DMX_ADDRESS > 511
#error "Two channels require a start address from 1 to 511"
#endif
#define LOSS_MS 500u
#define FAN_COB 0x18u
#define FAN_BOOST 0x19u
typedef struct {
    uint32_t last_ms;
    uint16_t next, level;
    uint8_t coarse;
    bool collecting, valid;
} dmx_t;
// Zero-initialize dmx_t. Serialize access from ISR and main, e.g. snapshot under IRQ mask.
void dmx_break(dmx_t *s); // call after qualifying break + mark, before start code
void dmx_error(dmx_t *s); // overrun, noise, framing error other than a qualified break
void dmx_byte(dmx_t *s, uint8_t data, uint32_t ms);
uint16_t command(const dmx_t *s, uint32_t ms, bool thermal_permit, uint16_t period);
// Call periodically even through a long dropout. Expires the stored frame.
bool dmx_status(const dmx_t *s, uint32_t ms);
void dmx_tick(dmx_t *s, uint32_t ms);
// Port these to your I2C driver. 7-bit addresses. Return true on success.
typedef bool (*read_reg)(uint8_t address, uint8_t reg, uint8_t *value);
typedef bool (*write_reg)(uint8_t address, uint8_t reg, uint8_t value);
bool fan_begin(uint8_t address, uint8_t local_cut_C, uint8_t remote_cut_C,
               read_reg read, write_reg write);

#define DAC_ADDR 0x60u
typedef struct { uint16_t compare, trim; bool allowed; } light_plan;
// Approximate B25/85 model. Reject rail faults and samples outside the qualified range.
bool ntc_celsius(uint16_t raw, float *temperature);
// Explicitly disable only when no probe is required on J11. Combine with the other checks.
bool aux_ntc_permit(bool enabled, bool fresh, uint16_t raw, float limit_C);
uint32_t bus_mv(uint16_t raw, uint16_t vdda_mv);
bool dac_fast_bytes(uint16_t code, uint8_t data[2]);
// A fixed trim scales the whole DMX fade. Verify the full current / voltage
// envelope in the lab before setting the headroom permission.
light_plan light_request(const dmx_t *s, uint32_t ms, bool cooled, bool headroom,
                         uint32_t pack_mv, uint16_t trim, uint16_t period);
#endif
