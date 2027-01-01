# Matched Complete/Lite benchmarks

These sketches have the same behavior and differ only in the remote class. No Serial output is used. Compile on the same board/core to compare firmware flash and global RAM. Stack usage is not measured.

| Board | Complete flash | Lite flash | Complete global RAM | Lite global RAM | RAM saved |
|---|---:|---:|---:|---:|---:|
| uno | 6,284 B | 4,812 B | 715 B | 405 B | 310 B |
| nano | 6,284 B | 4,812 B | 715 B | 405 B | 310 B |
| mega2560 | 7,844 B | 6,298 B | 727 B | 417 B | 310 B |
| pico | 59,012 B | 57,772 B | 10,128 B | 9,844 B | 284 B |
| pico2 | 55,872 B | 54,728 B | 10,896 B | 10,612 B | 284 B |
| rp2040_zero | 59,012 B | 57,780 B | 10,128 B | 9,844 B | 284 B |
| rp2350_zero | 55,880 B | 54,728 B | 10,896 B | 10,612 B | 284 B |

See [build report](../BUILD_RESULTS.txt).
