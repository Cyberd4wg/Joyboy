---
title: "Customizable Portable MP3 Player"
github: "https://github.com/Cyberd4wg/Joyboy"
description: "A portable mp3 player using an ESP32. This idea popped up as I grew tired of having to rely on subscription to enjoy music. It could serve as an alternative for me to listening music without ads or internet connection. "
created_at: "2026-11-17"
total_time: "26h"
---

# November 21, 2026: Picking The Component and learning KiCAD
<!-- fabricate:entry 3569 -->

Hello there!

This is my first journal entry (Hooray!! :D)
So, after a few days of learning how an ESP32 works, and what features I like to add. I have created a list of components which I am going to use in this project.

Components:
- ESP32
- OLED Display 0.96
- PCM5102A
- Micro SD Card Module
- Rotary Encoder Module
- Switch
- Li-po Battery 3,7V
- Charging Module

Apart from that I've been learning to use KiCAD, as this is my very first time using it. The next step is to make the schematics

![](https://fabricate.hackclub-assets.com/b71f4e7d1e8b84c0f166e72d2bdd4979fca2387da0defc957f7d1199fd1ae317/image-png/Screenshot%202026-11-21%20160211.png)

**Total time spent: 6h**

# November 22, 2026: Schematic and KiCAD work
<!-- fabricate:entry 3705 -->

I'm starting to get the hang of KiCAD
It is quite the hassle of figuring out which connects to which and looking at various datasheet at the same time. After considering for a while, I will probably ditch the rotary encoder and replace it with a D-Pad controller similar to a gameboy (with select and start, A,B). 

I decided on this modifications because it would help to upgrade it later to also be a handheld gameboy. Double Function :))))

![](https://fabricate.hackclub-assets.com/7715ee4070c171e24984a701a0b4ae7aed15eac32d38705ac7fb5f2d67da6f5a/image-png/image.png)

**Total time spent: 3h**

# November 23, 2026: SCHEMATIC DONEEEE!
<!-- fabricate:entry 3765 -->

The Schematic is done.
There are a couple of changes. First, the big change was swapping it from an ESP32-WROOM-32 to an ESP32-S3-WROOM-1. The reason behind this decision because I also want it to be able to handle playing some lightweight games, such as the arduboy games. 

The second change is swapping the media encoder with a D-Pad, Select, Start, A, and B button for the controls.

Next is tackling the firmware.

![](https://fabricate.hackclub-assets.com/01a0fbdf2473cbc229da9eff9a5c0883a8e9a3da5d403b61e0333bffe11e7a57/image-png/image.png)

**Total time spent: 5h**

# November 30, 2026: CODE IS DONEEE
<!-- fabricate:entry 4247 -->

I haven't been writing the journal since I have been busy at developing the firmware, and forgot to add new journal entry, but the good news is the code is done, there doesn't seem to be any problem for now. Hope there isn't any bug. 

also added some resistors to make a battery ADC on the schematics

I cannot try flashing it because I have zero component and equipment (lmao), but we'll hope for the best.
I am considering in building a PCB, but if not then I will probably continue making the case and ship this project for review.

![](https://fabricate.hackclub-assets.com/5a2ce13b194f21aea4e2b8ab25981a63631fd9763015b8d4c98d6778259e4087/image-png/image.png)

![](https://fabricate.hackclub-assets.com/c29a04642956a6288b16a1269570ed86a617aebf8311fe6dcab6ee18497b2dbe/image-png/image.png)

![](https://fabricate.hackclub-assets.com/d67869a13d8477ef0e0dc4ce562c7444eb6adbb61a2068c169e434149876a779/image-jpeg/Sketch.jpeg)

**Total time spent: 12h**
