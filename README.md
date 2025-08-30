# Edger

Edge detection in C.

## Compiling

- We're using `-march=haswell` for SIMD instructions. This can be disabled but it does lose some performance.
- We're also using `__attribute__((packed))` in `ppm_img.h`. Some version of this is supported on most modern compilers. If not supported, you'll have to read bytes and copy over to `ppm_color_t` manually to ensure alignment doesn't mess things up.

Compile using `make edger`. Build files are outputted to `out/`.

## Usage

```
edger <input.ppm> <output.ppm>
```

You can convert image files to `ppm` using ImageMagick.

## Performance

```
big.ppm: Netpbm image data, size = 7680 x 4320, rawbits, pixmap
```

`big.ppm` is a 99 mb file, roughly 33.1 million pixels.

We run the code 100 times and benchmark in `benchmark.sh` (NOTE: Needs gnu-time and bc)

```
Runs: 100
Average: .136800 s
Min:     0.12 s
Max:     0.16 s
```

CPU: Intel i7-11800H

SSD: Intel SSDPEKNU512GZ