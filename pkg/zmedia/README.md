# zmedia

Pure-Blood, zero-FFI (`caps: []`) image, video, caption, and audio codec suite — including a clean-room ITU-T H.264 CAVLC encoder & decoder, ISO `fLaC`/`dfLa` lossless MP4 audio, RFC 9043 FFV1 v3 MKV, polyphonic music synthesizer, Standard MIDI (`.mid`) sequencer, and ITU-R BS.1770-4 broadcast loudness DSP.

## Install

```sh
blood pkg add github:aswin402/zstudio@v0.3.1 --path pkg/zmedia
```

Zero runtime capabilities (`caps: []`), zero FFmpeg, zero C/C++ FFI.

## Highlights

- **Pure-Blood ITU-T H.264 (AVC) Encoder & Decoder (`h264.blood`, `h264_dec.blood`, `mp4.blood`):** Constrained Baseline CAVLC encoder with inter-frame P-slices (`gop_size=24`, diamond motion estimation, `P_Skip`, 16-core GOP-parallel) + full clean-room Baseline decoder (`I_16x16`, all 9 `I_4x4` modes, `I_PCM`, `P_Skip`, quarter-pel 6-tap FIR MC) + `avc1`/`avcC` MP4 muxer/demuxer and raw Annex-B `.h264`.
- **Lossless Video, Layered PSD & Still Image Codecs (`psd.blood`, `png.blood`, `jpeg.blood`, `apng.blood`, `gif.blood`, `exr.blood`, `ffv1.blood`, `mkv.blood`, `decode_video.blood`):** Clean-room **Adobe Photoshop `.psd` v1 layered encoder & decoder** (PackBits RLE + all 27 blend keys + composite), PNG/APNG, Baseline DCT JPEG (enc/dec), GIF89a (enc/dec), linear HDR OpenEXR (enc/dec), and bit-exact RFC 9043 FFV1 v3-in-MKV (enc/dec).
- **Polyphonic Music Synthesizer & Standard MIDI Sequencer (`music.blood`):** 7 stereo patches (`SubBass`, `SuperSaw`, `ElectricPiano`, `WarmPad`, `Pluck`, `BellFm`, `Bass808`) with ADSR envelopes, 2-pole SVF filters, and stereo unison detune; compact score parser (`parse_score_notation`: chords, accidentals, dotted rhythms, rests, dynamics); and SMF Format 0/1 `.mid` parser & encoder (`parse_midi_smf`, `encode_midi_smf`).
- **SFX, Lossless Audio & Broadcast Mastering DSP (`audio.blood`, `flac.blood`, `sfx.blood`, `channel_strip.blood`, `captions.blood`):** WAV (PCM16/24/Float32), RFC 9639 FLAC (`CONSTANT`/`VERBATIM`/`FIXED` + Rice, standalone `.flac` & ISO `fLaC`/`dfLa` MP4 audio), 9-voice SFX/drum synth, **STFT Wiener spectral voice denoiser**, **soft-knee noise gate**, **LR4 split-band de-esser**, **sample-accurate constant-power gain/pan automation**, sidechain ducking, soft-knee compressor, 3-band EQ, reverb, brickwall limiter, Radix-2 FFT beat/spectrum analyzer, ITU-R BS.1770-4 LUFS & 4× True Peak (`dBTP`) metering, and `.srt`/`.vtt` captions + SMPTE timecode.

## Quickstart (Blood `0.0.24`)

```blood
import zmedia

pub fn synth_chord_wav() -> Vec<u8> fails { zmedia.Error } {
    let notes = zmedia.parse_score_notation("Am7:h Fmaj7:h Cmaj7:h", 120.0)?
    let buf = zmedia.render_poly_notes(notes.view_of(), .WarmPad, 48000, 0.55)
    let _report = zmedia.measure_loudness(buf)
    zmedia.encode_wav(buf, .Pcm16)?
}
```

## Verification

```sh
blood check pkg/zmedia && blood lint pkg/zmedia && blood test pkg/zmedia
```
