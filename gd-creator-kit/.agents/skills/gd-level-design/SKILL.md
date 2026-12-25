---
name: gd-level-design
description: Plan, construct, export, iterate and review original editable Geometry Dash levels with documented object IDs and readable gameplay.
---

# Level design workflow

Use this skill for building or editing a level, including layout, deco, triggers, and difficulty iteration. Read AGENTS.md first.

## Brief and references
- Read the current brief or create one with level type, difficulty target, estimated length, gamemodes, art direction, performance budget, and song status.
- Consult references/creator-school.md for design principles and references/editor-reference.md for format, object identities and tool choices; use the local GD Docs table when needed.
- References inform design; do not reproduce identifiable gameplay or art from other creators.

## Layout
- Make a section table: section name, approximate time, speed, mode, size, gravity, intended inputs and difficulty.
- Use named reusable generation patterns where appropriate, but vary spacing, heights, rhythms and transitions intentionally. Think through actual player trajectory before placing hazards.
- Separate a gameplay path and solid/hazard geometry from cosmetic geometry. For wave, build corridor shapes around a feasible alternating up/down trajectory, including entrance/exit, changes in gravity/speed and normal/mini transitions.
- Treat geometric clearance as a first pass, not actual physics proof. Avoid guessing collision bounds from sprite dimensions. Reserve positions for later decor.
- Produce a local preview (SVG or PNG with section labels and a clearly marked approximate route); no copying GD artwork. This is diagnostic only, never a playable proof.
- Save source and independent generated level file. Ask for a real-game review; refine based on concrete percent/section/death position.

## Decoration
- Establish restrained palette, recognisable recurring motifs, custom block designs and spatial hierarchy. Use multiple complementary structure families instead of cloning one block throughout.
- Design background, gameplay layer, outline/accent and controlled foreground separately. Keep gameplay silhouettes unmistakable; don't let flashes obliterate spikes.
- Use groups and channels systematically, log their purpose and avoid conflicts. Check direction, target groups, easing, duration, trigger ordering, resets and leaving a section.
- For Nine Circles, read LEVEL_BRIEF.md: use geometry, contrast and controlled alternating wave patterns as an aesthetic, not identical layouts from existing NC levels.
- Use restrained glow, avoid dense stacks of transparent objects and unnecessary continuous shader passes. Offer a Low Detail variant only if requested; it must preserve all collisions and route.

## Exports and verification
- Preferred offline path: own generator produces numeric-key object string, `tools/pack_level.py` combines it with an empty exported template. If custom start/color/song settings are needed, set them in the template or explicitly implement verified header changes.
- G.js can generate a raw level string; gmdkit can write gmd files. Read their documented APIs and verify installed versions. Never run unknown external installation scripts. Do not silently fall back to fake formats.
- Validate object syntax, coordinates, ID references, group targets, structure boundaries, duplicate hazards, timing assumptions and output round trip. Run `python -m unittest discover -s tests -v`.
- Game test checklist: import into a new level; zoom/scroll in editor; run every section with StartPos or practice; check transitions in full start-to-finish run; inspect collision, visibility, song offset, FPS and difficulty. A genuine report names what was and wasn't tested.
- Apply patches in source, regenerate, provide a new version with a concise changelog. Do not self-verify for upload or auto-publish.
