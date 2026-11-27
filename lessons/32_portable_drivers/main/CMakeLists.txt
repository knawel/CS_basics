# The drivers are compiled from lessons/drivers, UNCHANGED from the Pico version.
set(DRV ../../drivers)
idf_component_register(
    SRCS "main.c" "i2c_bus_esp32.c"
         "${DRV}/eeprom_24lc256.c" "${DRV}/logstore.c" "${DRV}/ssd1306.c"
    INCLUDE_DIRS "." "${DRV}"
    REQUIRES driver esp_timer)
