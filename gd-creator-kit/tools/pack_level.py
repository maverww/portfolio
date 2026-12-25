"""Pack a NEW Geometry Dash level from an exported blank template and objects.
No game access, no account save editing, no network. Python 3.10+.
Format reference: https://github.com/RibomX/GD-AI-bridge/blob/main/mcp/offline.js
"""
from __future__ import annotations

import argparse
import base64
import gzip
import math
from pathlib import Path
import xml.etree.ElementTree as ET

# Basic editor fields, excluding online IDs, completion information and stats.
KEEP = frozenset("kCEK k2 k4 k101 k13 k21 k80 k156 k50 k48 kI1 kI2 kI3 kI6".split())

def encode(text: str) -> str:
    return base64.urlsafe_b64encode(gzip.compress(text.encode("utf-8"), mtime=0)).decode("ascii")

def decode(text: str) -> str:
    value = text.strip()
    value += "=" * (-len(value) % 4)
    return gzip.decompress(base64.b64decode(value, altchars=b"-_", validate=True)).decode("utf-8")

def entries(node: ET.Element) -> dict[str, ET.Element]:
    children = list(node)
    if node.tag not in ("dict", "d") or len(children) % 2:
        raise ValueError("Expected a single plist dictionary")
    result = {}
    for key, value in zip(children[::2], children[1::2]):
        if key.tag not in ("key", "k") or not key.text or key.text in result:
            raise ValueError("Invalid or duplicate plist key")
        result[key.text] = value
    return result

def unpack_template(path: Path) -> tuple[dict[str, ET.Element], str]:
    text = path.read_text(encoding="utf-8-sig").strip()
    if path.suffix.lower() == ".gdlvl":
        text = decode(text)
    elif path.suffix.lower() != ".gmd":
        raise ValueError("Provide a blank exported .gdlvl or XML .gmd, not a savefile")
    root = ET.fromstring(text)
    if root.tag != "plist" or len(root) != 1:
        raise ValueError("Expected a standalone level plist")
    fields = entries(root[0])
    if "k4" not in fields or "k2" not in fields:
        raise ValueError("Template lacks level name or object data")
    inner = fields["k4"].text or ""
    if inner.startswith("H4sI"):
        inner = decode(inner)
    parts = inner.split(";")
    if not parts[0] or not parts[0].startswith("k"):
        raise ValueError("Blank template has no recognizable level settings header")
    if any(p.strip() for p in parts[1:]):
        raise ValueError("Template contains objects; export a fresh blank level")
    return fields, parts[0]

def validate_objects(text: str) -> list[str]:
    """Syntax only. Does not validate semantics, ID availability or collision."""
    text = text.strip()
    parts = text.split(";")
    if parts and not parts[-1].strip():
        parts.pop()
    result = []
    for i, part in enumerate(parts, 1):
        tokens = [x.strip() for x in part.strip().split(",")]
        if len(tokens) % 2 or not tokens or any(not t for t in tokens):
            raise ValueError(f"Object {i}: malformed key/value pairs")
        obj = {}
        for key, value in zip(tokens[::2], tokens[1::2]):
            if not key.isascii() or not key.isdigit() or int(key) <= 0 or str(int(key)) != key or key in obj:
                raise ValueError(f"Object {i}: invalid or duplicate property {key!r}")
            if any(c in value for c in ("\n", "\r", "\t")):
                raise ValueError(f"Object {i}: embedded control character")
            obj[key] = value
        if not {"1", "2", "3"} <= obj.keys():
            raise ValueError(f"Object {i}: ID, X and Y are required")
        if not obj["1"].isdigit() or int(obj["1"]) <= 0:
            raise ValueError(f"Object {i}: invalid object ID")
        for key in ("2", "3"):
            if not math.isfinite(float(obj[key])):
                raise ValueError(f"Object {i}: non-finite coordinate")
        result.append(",".join(tokens))
    if not result:
        raise ValueError("No objects supplied")
    return result

def build(template: Path, objects: Path, output: Path, name: str) -> int:
    if output.suffix.lower() != ".gdlvl":
        raise ValueError("Output must end in .gdlvl")
    if output.resolve() in (template.resolve(), objects.resolve()) or output.exists():
        raise ValueError("Choose a new output file; never overwrite source or an existing level")
    if not name.strip():
        raise ValueError("A new level name is required")
    fields, header = unpack_template(template)
    records = validate_objects(objects.read_text(encoding="utf-8-sig"))
    inner = header + ";" + ";".join(records) + ";"
    # Preserve the template's actual short/long tag spelling and allowed metadata.
    root = ET.Element("plist", {"version": "1.0", "gjver": "2.0"})
    dictionary = ET.SubElement(root, "dict")
    key_tag = "k" if fields["k2"].tag == "s" else "key"
    string_tag = "s" if key_tag == "k" else "string"
    for key, value in fields.items():
        if key not in KEEP:
            continue
        ET.SubElement(dictionary, key_tag).text = key
        if key in ("k2", "k4"):
            ET.SubElement(dictionary, string_tag).text = name if key == "k2" else encode(inner)
        else:
            dictionary.append(value)
    xml = ET.tostring(root, encoding="unicode", xml_declaration=True, short_empty_elements=True)
    packed = encode(xml)
    check_fields = entries(ET.fromstring(decode(packed))[0])
    if decode(check_fields["k4"].text or "") != inner or check_fields["k2"].text != name:
        raise ValueError("Export round-trip failed")
    # Exclusive create, never touch the template.
    with output.open("x", encoding="ascii") as handle:
        handle.write(packed)
    return len(records)

def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--template", required=True, type=Path)
    parser.add_argument("--objects", required=True, type=Path, help="Object records only (no settings header)")
    parser.add_argument("--output", required=True, type=Path)
    parser.add_argument("--name", required=True)
    args = parser.parse_args()
    try:
        count = build(args.template, args.objects, args.output, args.name)
    except (OSError, ValueError, ET.ParseError, EOFError) as exc:
        parser.exit(2, f"Export error: {exc}\n")
    print(f"Packed {count} objects into {args.output}. Syntax/round-trip only; import and playtest in GD.")

if __name__ == "__main__":
    main()
