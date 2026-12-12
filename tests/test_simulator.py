import unittest
from simulator import translate
class Tests(unittest.TestCase):
    def test_cpu(self):
        self.assertEqual(translate("cpu",0x1234,"read"),{"ok":True,"physical":0x8234})
        self.assertFalse(translate("cpu",0x1000,"execute")["ok"])
        self.assertFalse(translate("cpu",0x2000,"read")["ok"])
    def test_dma(self):
        self.assertEqual(translate("dma1",0x1000,"write")["physical"],0xa000)
        self.assertEqual(translate("dma2",0x1000,"read")["physical"],0xb000)
        self.assertFalse(translate("dma2",0x1000,"write")["ok"])
    def test_invalid(self):
        with self.assertRaises(ValueError):translate("cpu",-1,"read")
