"""Mutation tests for S-02. Run with python3 tools/test_verify_arceus_exclusion.py."""
import re
import unittest

import verify_arceus_exclusion as check


class ExclusionTests(unittest.TestCase):
    def test_family_switches(self):
        cfg = (check.ROOT / "include/config/species_enabled.h").read_text()
        check.check_config(cfg)
        for name in check.FAMILIES:
            with self.subTest(family=name):
                macro = "P_FAMILY_" + name.upper()
                enabled = re.sub(rf"({macro}\s+)FALSE", r"\1TRUE", cfg)
                with self.assertRaisesRegex(ValueError, macro):
                    check.check_config(enabled)

    def test_compiled_records(self):
        # Independent controls for every base and alternate form.
        stride = 264
        image = bytearray(1090 * stride)
        image[stride] = image[381 * stride] = 1
        check.check_records(image, 0, stride)
        for species in (480, 481, 482, 483, 484, 487, 493, 1069, 1070, 1071, *range(1073, 1090)):
            for field in (0, 60):
                with self.subTest(species=species, field=field):
                    pos = species * stride + field
                    image[pos] = 1
                    with self.assertRaisesRegex(ValueError, f"species {species}"):
                        check.check_records(image, 0, stride)
                    image[pos] = 0

    def test_text(self):
        def encode(word):
            return bytes(0xBB + ord(c) - 65 if c.isupper() else 0xD5 + ord(c) - 97 for c in word)

        control = encode("Pikachu")
        check.check_text(control)
        for name in check.FAMILIES:
            for word in (name, name.upper(), name.lower()):
                with self.subTest(word=word), self.assertRaisesRegex(ValueError, name):
                    check.check_text(control + encode(word))


if __name__ == "__main__":
    unittest.main()
