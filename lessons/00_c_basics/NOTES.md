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

1. Because hello.c is a human code and hello is machine, which computer can read
2. When it is uint, it is not -5. According to wraparound rule, it will be 2^32-5 = 4 294 967 296. Fix: use int, not uint
3. int32_t is always 32 bites. Any type with int{}_t is garantied, also char is always 1 byte. But other types are not (int, long, etc). In embedded development it is important sometimes to have certain size of bits (like in data transwer protocols), so "_t" types are used.
4. There is no grarantied results for undefined behabviour. For x_positive_max int it might be x_positive_max +1 =(1-)*x_positive_max -1.
5. It is not clear. It should be int, so `sizeof xs[0]` should give 4, and `sizeof xs` should give size of the pointer, right?
