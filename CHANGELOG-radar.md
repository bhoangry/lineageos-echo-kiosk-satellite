# Echo (2nd gen) changelog

All notable changes to the unofficial Echo (2nd gen) (`radar`, model XC56PY, 2017) image are documented here. It is the [Echo Dot (2nd gen)](CHANGELOG-biscuit.md) image with the radar's two speakers driven properly. Upstream does not support it: jxlarrea/lineageos-echo-kiosk-satellite closed issues #14 and #61.

## Unreleased

### Added
- **The image for the Echo (2nd gen).** It is the biscuit image (same MT8163 board, kernel and blobs) with the radar's speakers: the tweeter on HPL and the woofer on HPR. The audio HAL recognises a radar by `ro.product.device` or Amazon's device type `A7WXQPH584YP` and then no longer sets `Right Channel Only`, which silenced the tweeter. It plays (L+R)/2 on both speakers with Amazon's speaker voicing in six biquads (65 Hz +16 dB, 221 Hz -4.5 dB, 2.3 kHz -6 dB, 3.1 kHz +3.5 dB, 10.5 kHz -4.5 dB, high-pass 40 Hz) and 10 dB of headroom, which the amplifier gains give back: tweeter +13 dB, woofer +19 dB. `persist.biscuit.spk_gain_db` sets the tweeter gain (default 13 on a radar) and the woofer plays 6 dB above it. A biscuit image on a radar gets the same speaker path.
- The master volume starts at 75%. Set Kiosk Satellite's assistant volume to 70% and its music volume to 100%.
