"""Regression: aligned PT_LOAD alone did not make the old ARM64 SO 16 KB compatible."""
import struct
import unittest

from elf_layout import arm64_page_layout


def shared_object(relro_size, rw_size, load_alignment=0x10000, relro_offset=0):
    # The tail of this writable mapping is BSS; use p_memsz, not p_filesz.
    va = 0x10000
    header = struct.pack("<16sHHIQQQIHHHHHH", b"\x7fELF\x02\x01\x01", 3, 183, 1,
                         0, 64, 0, 0, 64, 56, 2, 0, 0, 0)
    load = struct.pack("<II6Q", 1, 6, 0, va, va, 176, rw_size, load_alignment)
    relro_va = va + relro_offset
    relro = struct.pack("<II6Q", 0x6474e552, 4, relro_offset, relro_va, relro_va,
                        176 - relro_offset, relro_size, 1)
    return header + load + relro


class Arm64Pages(unittest.TestCase):
    def test_reject_relro_sharing_a_page_with_writable_bss(self):
        with self.assertRaisesRegex(ValueError, "GNU_RELRO"):
            arm64_page_layout(shared_object(0x2000, 0x2800))

    def test_relro_may_end_midpage_when_nothing_writable_follows(self):
        self.assertTrue(arm64_page_layout(shared_object(0x2000, 0x2000)))

    def test_reject_relro_sharing_first_page_with_writable_data(self):
        with self.assertRaisesRegex(ValueError, "GNU_RELRO"):
            arm64_page_layout(shared_object(0x3fc0, 0x4800, relro_offset=0x40))

    def test_16k_relro_boundary_with_writable_tail(self):
        self.assertEqual(arm64_page_layout(shared_object(0x4000, 0x4800))["relro_ends"], [0x14000])
        with self.assertRaisesRegex(ValueError, "PT_LOAD"):
            arm64_page_layout(shared_object(0x4000, 0x4800, 4096))
