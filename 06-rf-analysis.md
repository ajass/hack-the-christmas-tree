# RF Protocol Analysis Workflow

## Principle

Receive-only first. Verify the protocol before attempting transmission.
The original remote is the primary source — we capture, characterize,
and reproduce its commands.

## Step 1: Frequency Verification

Do not assume 433.92 MHz until confirmed by measurement.

### What we know from FCC ID 2AISHYLM-M2

- FCC filing indicates 433.92 MHz
- Rule part: 15.231 (periodic operation, 403-470 MHz)
- Device type: LED Controller
- Manufacturer: Silver Beauty Electronic

### How to verify

1. Configure the CC1101 for 433.92 MHz, OOK/ASK modulation
2. Enter receive mode
3. Press buttons on the remote
4. Check if signal data is received

If no signal at 433.92 MHz:
- Try 315 MHz (common alternative)
- Check the CC1101 module's crystal oscillator markings for its rated frequency
- Verify the antenna matches the target band
- Consider using an SDR (if available) to scan the full sub-GHz range

## Step 2: Modulation Detection

The CC1101 supports multiple modulation schemes. Most cheap RF remotes
use OOK (On-Off Keying) or ASK (Amplitude Shift Keying).

### Test procedure

1. Set CC1101 to OOK modulation at the verified frequency
2. Enable receive mode with direct mode (raw data on GDO0)
3. Press remote buttons
4. Observe received data on serial monitor

If OOK produces no data:
- Try 2-FSK
- Try GFSK
- Check if the data rate is too fast/slow (adjust CC1101 data rate register)

## Step 3: Signal Capture

### Raw capture via GDO0 interrupt

Use GPIO4 (GDO0) as an interrupt pin to capture timing of signal
transitions:

```cpp
// Pseudocode for timing capture
volatile unsigned long lastChange = 0;
volatile bool captureBuffer[256];
volatile unsigned long timingBuffer[256];
volatile int captureIndex = 0;

void IRAM_ATTR gdo0ISR() {
    unsigned long now = micros();
    timingBuffer[captureIndex] = now - lastChange;
    captureBuffer[captureIndex] = digitalRead(4);
    lastChange = now;
    captureIndex++;
}
```

This captures the pulse-width timing needed to understand the encoding.

### What to look for

- **Preamble**: Is there a fixed startup pattern before the data?
- **Sync word**: Is there a distinctive bit pattern marking the start?
- **Bit encoding**: Are short pulses 0 and long pulses 1? Is it Manchester encoded?
- **Packet length**: How many bits per transmission?
- **Repeat**: Does the remote send the same command multiple times per press?

## Step 4: Protocol Characterization

### Compare button presses

1. Capture each button on the remote separately
2. Compare the captured data:
   - Which bits change between buttons?
   - Which bits stay fixed (device address)?
   - Is there a checksum or parity bit?
3. Determine the command mapping

### Common encoding schemes for 433 MHz remotes

| Scheme | Characteristics |
|--------|----------------|
| PT2262/PT2272 | Fixed 12-bit or 24-bit code, tri-state encoding |
| EV1527 | 24-bit fixed code, learning receiver |
| Manchester | Each bit has a transition in the middle |
| Custom PWM | Variable pulse widths encode 0 and 1 |

### Rolling code check

Press the same button 10+ times and compare captures:
- If every capture is identical → fixed code (good, replay will work)
- If captures differ each time → rolling code (replay will not work)

Cheap Christmas tree remotes almost always use fixed codes. But verify.

## Step 5: Command Mapping

Document every button on the remote:

| Button | Hex/ Binary Code | Function |
|--------|-----------------|----------|
| Power | TBD | Toggle power |
| Mode | TBD | Cycle lighting mode |
| Preset + | TBD | Next preset |
| Preset - | TBD | Previous preset |
| Brightness + | TBD | Increase brightness |
| Brightness - | TBD | Decrease brightness |
| (others) | TBD | ... |

Store this mapping in the firmware as a lookup table. This becomes
the command set the ESP32 reproduces.

## Step 6: Transmission Verification

Once the protocol is characterized:

1. Reproduce a captured command via CC1101 transmit
2. Verify the tree responds identically to the original remote
3. Test each command individually
4. Verify timing matches (some receivers are sensitive to pulse timing)

Only after all commands are verified should transmission become part
of the production firmware.

## Tools and References

- RadioLib CC1101 examples: https://github.com/jgromes/RadioLib/tree/master/examples/CC1101
- Flipper Zero community .sub files for FCC ID 2AISHYLM-M2 (reference only)
- RCSwitch library (Arduino) — decodes common 433 MHz protocols
- SmartRC-CC1101-Driver-Lib — alternative library with protocol examples

## RF Regulations (US)

- CC1101 at 433.92 MHz operates under FCC Part 15.231 (periodic operation)
  and Part 15.209 (general radiated emissions)
- Maximum transmission power is limited; the CC1101 with SMA antenna
  is designed to stay within these limits
- Transmissions must be periodic, not continuous — code enforces cooldowns
- We reproduce commands from an FCC-certified device within its authorized
  parameters
- This project is for personal use
