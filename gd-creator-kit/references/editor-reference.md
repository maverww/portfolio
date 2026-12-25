# Offline editor technical reference

Target GD 2.2091. These are starting references, not an exhaustive 2.2091 compatibility database. Confirm new IDs and trigger-specific properties against actual game exports.

## Coordinates and format
- One large grid square = 30 GD units; cell centers 15, 45, 75... X right, Y up. Y=15 is the first row above normal ground.
- An object is a sequence of numeric property keys and values separated by commas; objects are separated by semicolons. Keys 1/2/3 are object ID, X, Y.
- Example: `1,1,2,15,3,15;` places a basic block. The inner level string begins with its settings header, then objects. Do not confuse object ID with property key.
- Key 6 rotation, 4/5 flips, 20 editor layer, 21/22 main/secondary color channel, 24 Z layer, 25 Z order, 32 scale, 57 group list (dot-separated). Trigger properties vary: 51 target group, 23 target color, 7–9 RGB, 10 duration, 28/29 movement, 62 spawn triggered, 63 spawn delay. Check per-trigger semantics.
- The upstream object-property table is available from [GD Docs](https://github.com/gd-programming/gd.docs). It can lag newer game versions.

## Common IDs (not an exhaustive catalog)
| Object | ID |
|---|---:|
| Standard block | 1 |
| Full spike | 8 |
| Small spike | 39 |
| Yellow pad | 35 |
| Pink pad | 140 |
| Blue gravity pad | 67 |
| Yellow orb | 36 |
| Pink orb | 141 |
| Blue gravity orb | 84 |
| Cube portal | 12 |
| Ship portal | 13 |
| Ball portal | 47 |
| UFO portal | 111 |
| Wave portal | 660 |
| Robot portal | 745 |
| Spider portal | 1331 |
| Swing portal | 1933 |
| Normal gravity / reverse gravity | 10 / 11 (confirm intended direction in editor) |
| Normal size / mini | 99 / 101 |
| Speed slow, normal, fast, faster, fastest | 200, 201, 202, 203, 1334 |
| Dual on / off | 286 / 287 |
| Start Position | 31 |
| Tintable decorative square | 211 |
| Color, Move, Pulse, Alpha | 899, 901, 1006, 1007 |
| Toggle, Spawn, Rotate | 1049, 1268, 1346 |
| Zoom camera, static camera, camera offset | 1913, 1914, 1916 |
| End trigger | 3600 |

Do not infer orb/pad identities from similar numbers or from arbitrary AI tutorials; mappings were cross-checked with G.js constants where present, GD AI Bridge reference, and GDBuilderAI 2.2081 object table. Sprite size does not define the collision hitbox. Trigger ID alone doesn't configure the trigger.

## Tool routes
- **Offline default:** generate an object string from verified IDs; pack with a blank 2.2091 template using tools/pack_level.py. Only standard Python is needed. It copies selected metadata and the settings header. This starter version does not preserve the custom Song ID (k45), and needs a template with k4. It will refuse a non-blank template. This is a structure-based exporter; live GD import remains unverified.
- **G.js:** https://github.com/g-js-api/G.js ; https://g-js-api.github.io/G.js/ ; npm package @g-js-api/g.js. The upstream export mode called levelstring provides the serialized level string. Read installed API documentation before using it. Do not write to the user's save file.
- **gmdkit:** https://github.com/UHDanke/gmdkit ; https://pypi.org/project/gmdkit/ ; Python package gmdkit. Level.from_file reads a level, Object.default creates an object, typed interfaces set position and scale, level.objects adds objects, level.to_file writes the result. Inspect actual version. Use a copy; unknown fields may be lost in round trips.
- **GD Docs:** https://github.com/gd-programming/gd.docs ; documented object keys, not a generator.
- **GD AI Bridge:** https://github.com/RibomX/GD-AI-bridge ; https://github.com/RibomX/GD-AI-bridge/blob/main/mcp/offline.js ; basis for format notes about native .gdlvl. Do not run its save-editing adapter in Cloud or assume localhost points to the user's game.
- **GDBuilderAI:** https://github.com/TalhaMudo/GDBuilderAI ; https://github.com/TalhaMudo/GDBuilderAI/blob/main/mcp/src/data/objects.json ; example object lookup with dimensions (2.2081, not exclusive authority for 2.2091). No game sprites or third-party code copied from it.
- **GDShare:** https://github.com/HJfod/GDShare ; import/export .gmd, check release compatibility with the actual installed Geode/GD.

## Native export
GD AI Bridge's format documents single level plist XML compressed with gzip and URL-safe base64, with the k4 field containing the separately compressed/base64 inner level string. No savefile XOR. The provided helper implements this format separately; it never touches CCLocalLevels.dat.

## Difficulty reference
https://demonlist.org/ is the target ranking (Global Demonlist, not Pointercrate or AREDL). Choose current nearby levels if access exists, record date and placement and use as difficulty references only. No official rating can be predicted from object count or coordinate spacing. 
