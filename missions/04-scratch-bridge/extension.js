// ESP32 Christmas Tree Controller — Scratch Extension
//
// This extension adds blocks to Scratch/TurboWarp that control
// an ESP32's LED (and eventually the Christmas tree) over Wi-Fi.
//
// HOW TO USE:
// 1. Download TurboWarp Desktop from https://turbowarp.org/desktop
// 2. Open TurboWarp Desktop
// 3. Click "Add Extension" button (bottom of blocks palette)
// 4. Select "Custom Extension"
// 5. Choose "Load from file" and select this extension.js file
// 6. New "ESP32 Tree" blocks appear in the palette
// 7. Set the ESP32 IP address first, then use the on/off blocks
//
// The ESP32 must be running the web server from Mission 3
// (with CORS headers — use web-led-cors.ino from this folder).

class ESP32Tree {
  constructor() {
    this._ip = '192.168.1.100';
  }

  // Block: set ESP32 IP address to [IP]
  setIP(args) {
    this._ip = args.IP;
  }

  // Block: turn LED on
  turnLedOn() {
    return fetch('http://' + this._ip + '/led/on')
      .then(response => console.log('LED on: OK'))
      .catch(error => console.log('LED on error: ' + error));
  }

  // Block: turn LED off
  turnLedOff() {
    return fetch('http://' + this._ip + '/led/off')
      .then(response => console.log('LED off: OK'))
      .catch(error => console.log('LED off error: ' + error));
  }

  // Block: is LED on? (reporter — reads back from ESP32)
  // This is a stretch goal. Requires the ESP32 to report status.
  // For now, it returns the last known state.

  getInfo() {
    return {
      id: 'esp32tree',
      name: 'ESP32 Tree',
      color1: '#e74c3c',
      color2: '#c0392b',
      blockIconURI: null,
      blocks: [
        {
          opcode: 'setIP',
          blockType: Scratch.BlockType.COMMAND,
          text: 'set ESP32 IP address to [IP]',
          arguments: {
            IP: {
              type: Scratch.ArgumentType.STRING,
              defaultValue: '192.168.1.100'
            }
          }
        },
        {
          opcode: 'turnLedOn',
          blockType: Scratch.BlockType.COMMAND,
          text: 'turn LED on'
        },
        {
          opcode: 'turnLedOff',
          blockType: Scratch.BlockType.COMMAND,
          text: 'turn LED off'
        }
      ]
    };
  }
}

Scratch.extensions.register(new ESP32Tree());
