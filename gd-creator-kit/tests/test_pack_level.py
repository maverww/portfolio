"""Synthetic structure tests, not Geometry Dash playtesting."""
from pathlib import Path
import tempfile
import unittest
import xml.etree.ElementTree as ET

from tools.pack_level import build, decode, encode, entries, validate_objects

class ExportTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.objects = self.root / "objects.txt"
        self.objects.write_text("1,1,2,15,3,15;1,8,2,45,3,15;", encoding="utf-8")
        self.output = self.root / "result.gdlvl"

    def template(self, ext, populated=False):
        inner = "kA2,0;" + ("1,1,2,15,3,15;" if populated else "")
        xml = f'<plist version="1.0" gjver="2.0"><dict><k>k2</k><s>Blank</s><k>k4</k><s>{encode(inner)}</s><k>k1</k><i>123</i></dict></plist>'
        path = self.root / ("template" + ext)
        path.write_text(encode(xml) if ext == ".gdlvl" else xml, encoding="utf-8")
        return path

    def test_native_roundtrip_and_no_online_id(self):
        template = self.template(".gdlvl")
        original = template.read_bytes()
        self.assertEqual(build(template, self.objects, self.output, "New & original"), 2)
        fields = entries(ET.fromstring(decode(self.output.read_text()))[0])
        self.assertEqual(fields["k2"].text, "New & original")
        self.assertEqual(decode(fields["k4"].text), "kA2,0;1,1,2,15,3,15;1,8,2,45,3,15;")
        self.assertNotIn("k1", fields)
        self.assertEqual(template.read_bytes(), original)

    def test_xml_gmd(self):
        self.assertEqual(build(self.template(".gmd"), self.objects, self.output, "New"), 2)

    def test_refuse_nonblank_template(self):
        with self.assertRaises(ValueError):
            build(self.template(".gdlvl", populated=True), self.objects, self.output, "New")
        self.assertFalse(self.output.exists())

    def test_refuse_overwrite(self):
        self.output.write_text("original")
        with self.assertRaises(ValueError):
            build(self.template(".gdlvl"), self.objects, self.output, "New")
        self.assertEqual(self.output.read_text(), "original")

    def test_bad_objects(self):
        for text in ("", "1,8,2,15;", "1,8,2,nan,3,0;", "1,8,2,0,2,1,3,0;", "1,0,2,0,3,0;", "1,1,2,0,3,inf;"):
            with self.subTest(text=text), self.assertRaises(ValueError):
                validate_objects(text)

if __name__ == "__main__":
    unittest.main()
