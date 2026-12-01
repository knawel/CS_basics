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


Answers:

1. Because hello.c is a human code and hello is bite code, which computer can read
2. When it is uint, it is not -5,  but  big positive value
3. int32_t is always 32/8 = 4 bytes. Any type with _t is garantied, but normal types are not (int, long, etc)
4. Don't know
5. It is not clear. It should be int, so `sizeof xs[0]` should give 4, and `sizeof xs` should give size of the pointer, right?
