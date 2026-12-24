# I2S Codec

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Play the embedded canon.pcm sample or run the configured microphone echo path through an audio codec.

## Hardware Required

An ESP32-P4 board with a supported codec, a speaker or headphones, and a microphone for echo mode.

## How to Run

In the [ESP-IDF environment](../../../README.md), run these commands here for NANO or substitute your [board name](../../../docs/ESP32P4_REVISION_CONFIG.md). Select music or echo mode and adjust the volume and microphone gain in menuconfig.

```bash
python -m pip install esp-bmgr-assist==0.8.4
idf.py bmgr -b esp32_p4_nano
idf.py set-target esp32p4
idf.py menuconfig
idf.py build flash monitor
```

## Expected Result

The log reports successful I2S and ES8311 initialization, followed by playback or echo.

## Troubleshooting

For echo, disable **Use the standard board audio buses** to select I2C0 and I2S0, then select **echo**. Keep `canon.pcm` in the project.
