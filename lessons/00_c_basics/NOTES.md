  1. It was wrong notation, '%d', should be %lu because of long unsigned value

  2. Here:
   | Expression | Python says | You predict C says | C actually says |
   |---|---|---|---|
   | `7 / 2` | `3` (with `//`) | 3 | 3|
   | `-7 / 2` | `-4` (with `//`) | -3 |-3 |
   | `-7 % 2` | `1` |1 | -1|
   | `uint8_t 250 + 10` | `260` | 4| 4|
   | `0u - 1` | `-1` | 2147483647 | 4294967295 |
   | `INT_MAX + 1` | 2147483648 | `-2147483647`| -2147483648 |
   | `'A' + 1` | `TypeError` | `B` | B |
   | `-1 < 1u` | `True` | `False` | false |
   | `(int)-3.99` | `-3` | -3 | -3|

