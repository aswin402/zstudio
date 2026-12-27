# zmedia

Pure-Blood, zero-capability (`caps: []`) media codecs, container muxers, and audio DSP for ZStudio.

## Formats & Algorithms

- **PNG** (`encode_png`, `decode_png`): 8-bit RGBA PNG encoder/decoder with None/Sub/Up/Average/Paeth filters, IEEE CRC-32 validation, and zlib via `std.compress.deflate`.
- **APNG** (`encode_apng`): animated PNG with `acTL`, `fcTL`, `IDAT`, and `fdAT` chunks.
- **GIF89a** (`encode_gif`): median-cut 256-color quantizer, Floyd-Steinberg dithering, variable-width LZW compression, Graphic Control Extension, and `NETSCAPE2.0` looping.
- **OpenEXR** (`encode_exr`): linear half-float (`f16`) RGBA scanline writer with `None` and `Zip` (16-line zlib blocks with byte reorder + predictor) compression.
- **WAV** (`encode_wav`, `decode_wav`): RIFF/WAVE reader/writer supporting `Pcm16`, `Pcm24`, and `Float32`.
- **FLAC** (`encode_flac`, `decode_flac`): pure-Blood lossless `fLaC` encoder/decoder with `STREAMINFO`, UTF-8 frame numbers, verbatim/constant/fixed-LPC subframes, CRC-8 frame header checksum, and CRC-16 frame footer checksum.
- **FFV1** (`encode_ffv1_frame`): pure-Blood RFC 9043 v3 intra-frame encoder with range coding, reversible color transform (YCbCr/RCT) for RGB+alpha planes, MED prediction, and IEEE CRC-32 trailer.
- **Baseline JPEG** (`encode_jpeg`): RGB-to-YCbCr, 8x8 forward DCT, quality-scaled luminance/chrominance quantization, zigzag scan, Annex K Huffman coding, and `0xFF00` byte stuffing.
- **ISOBMFF MJPEG-in-MP4** (`encode_mp4_mjpeg`): self-contained `ftyp` + `mdat` + `moov` muxer with `jpeg` video track and optional `sowt` 16-bit PCM audio track.
- **Audio Mixer** (`mix_tracks`): deterministic stereo mixer with start offset, gain, constant-power pan, fade-in/fade-out, and linear resampling.
- **Beat Detection** (`detect_beats`): Radix-2 Cooley-Tukey FFT, Hann-windowed spectral flux onset envelope, adaptive peak picking, and autocorrelation BPM estimation.
- **Loudness & Clipping** (`measure_loudness`): ITU-R BS.1770-4 K-weighting two-stage biquad filter, 400 ms gated integrated LUFS, 4x oversampled true peak (dBTP), clipped sample count, and pop/click detection.
