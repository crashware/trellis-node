# @trellis/node

Node.js N-API binding for [libtrellis](../../libtrellis/) — the production C implementation of the Bloom Protocol.

Provides a thin TypeScript wrapper around the native C library, giving Node.js applications full access to the Bloom Protocol stack: post-quantum crypto, mesh networking, polymorphic traffic obfuscation, gardens (channels), and location-hidden services.

## Prerequisites

- Node.js >= 20
- npm
- libtrellis built (from the parent Trellis project)
- CMake >= 3.20 and a C/C++ compiler (for `cmake-js`)

## Build

```bash
npm install   # fetches deps + builds native addon via cmake-js
npm run build # native addon + TypeScript compilation
```

The native addon (`trellis.node`) is placed in `build/Release/`. TypeScript declarations and JS are compiled to `dist/`.

## Quick Example

```typescript
import { TrellisClient, TrellisIdentity, MorphEngine, DisguiseType } from '@trellis/node';

// Generate identity and start a client
const client = new TrellisClient({
  listenAddr: '0.0.0.0:9100',
  alias: 'alice',
});

await client.start();
console.log('Fingerprint:', client.identity.fingerprint);

// Join a garden and send a message
client.createGarden('lobby', 0 /* public */);
client.joinGarden('lobby');
client.sendMessage('lobby', 'Hello from the mesh!');

// Switch to HTTPS disguise
client.setDisguise(DisguiseType.Https);

await client.stop();
```

## API Overview

### Classes

| Class | Description |
|-------|-------------|
| `TrellisClient` | High-level SDK — start/stop, alias, gardens, messaging, routing, disguise |
| `TrellisIdentity` | Key pair management — generate, fingerprint, sign, verify |
| `TrellisHandshake` | Hybrid PQC + classical handshake (ML-KEM-1024 + X25519) |
| `MorphEngine` | Polymorphic traffic obfuscation — encode/decode with protocol disguises |
| `TrellisMesh` | Kademlia DHT, gossip (pollination), peer discovery |

### Crypto Functions

| Function | Description |
|----------|-------------|
| `shake256(input, outLen)` | SHAKE-256 extendable output hash |
| `hkdfShake256(ikm, salt, info, okmLen)` | HKDF key derivation with SHAKE-256 |
| `kmac256(key, data, custom, outLen)` | KMAC-256 message authentication |
| `aes256gcmEncrypt(key, nonce, plaintext, ad?)` | AES-256-GCM authenticated encryption |
| `aes256gcmDecrypt(key, nonce, ciphertext, tag, ad?)` | AES-256-GCM authenticated decryption |

### Protocol & Greenhouse

| Function | Description |
|----------|-------------|
| `serializeMessage(msg)` | Serialize a Bloom Protocol message to wire format |
| `deserializeMessage(buf)` | Deserialize a wire-format message |
| `createGarden(name, type)` | Create a garden descriptor |
| `bloomAddrFromFingerprint(fp)` | Generate a `bloom:<base32>` address |
| `bloomAddrParse(uri)` | Parse a `bloom:` URI back to a fingerprint |

### Exported Modules

All exports are re-exported from the top-level `@trellis/node` package:

- `lib/client.ts` — `TrellisClient`
- `lib/identity.ts` — `TrellisIdentity`, `TrellisHandshake`
- `lib/morph.ts` — `MorphEngine`
- `lib/mesh.ts` — `TrellisMesh`
- `lib/crypto.ts` — `shake256`, `hkdfShake256`, `kmac256`, `aes256gcmEncrypt`, `aes256gcmDecrypt`
- `lib/protocol.ts` — `serializeMessage`, `deserializeMessage`, `createGarden`
- `lib/greenhouse.ts` — `bloomAddrFromFingerprint`, `bloomAddrParse`
- `lib/transport.ts` — Transport-layer utilities
- `lib/types.ts` — TypeScript type definitions and enums

## Testing

```bash
npm run build   # must build before testing
npm test        # runs all test suites via node:test
```

| Test file | What's covered |
|-----------|----------------|
| `test/crypto.test.ts` | SHAKE-256, HKDF, KMAC, AES-256-GCM roundtrips |
| `test/morph.test.ts` | MorphEngine disguises (HTTPS, HTTP/2, DNS, WS, raw) + metamorphic mode |
| `test/protocol.test.ts` | Message serialize/deserialize, garden creation |
| `test/greenhouse.test.ts` | Bloom address generation and parsing |
| `test/client.test.ts` | Client lifecycle, alias, garden operations |
| `test/mesh.test.ts` | Mesh initialization and peer management |
| `test/handshake.test.ts` | Hybrid PQC + classical handshake |
| `test/identity.test.ts` | Key generation, sign/verify, fingerprinting |

## License

MIT — see [LICENSE](../../LICENSE).
