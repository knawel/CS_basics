# 23 notes: I2C and EEPROM: data that survives a reboot

Short answers are fine: a line or two, bullets, a sketch.
⭐ = core. Delete the optional questions you skip, or leave them empty.

## Questions

1. Why does the scanner use a read rather than a write?
   - 

2. ⭐ Why are pull-ups needed at all? What sets the maximum bus speed: the resistor value or the wire length (capacitance)? Are the RP2350's internal ~50 kΩ pull-ups enough for 400 kHz?
   - 

3. Write the 8-bit address bytes on the wire for a 24LC256 at 0x50, for a write and for a read.
   - 

4. ⭐ Why must `ee_write` split at **page** boundaries rather than every 64 bytes from the start address?
   - 

5. ⭐ 1,000,000 write cycles per byte. Your logger appends one record every 2 s. How long until the first cell wears out? How does the circular log help? (This is "wear levelling".)
   - 

6. Why does the record store fields with explicit little-endian code instead of `memcpy(&rec, ...)`? Name two things that could differ between the Pico and the ESP32 (lesson 32).
   - 

7. ⭐ What failure does the CRC *not* protect against? (Think: an old but valid record.)
   -
