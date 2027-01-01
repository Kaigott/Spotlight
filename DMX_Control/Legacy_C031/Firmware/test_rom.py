"""Host tests for the read-only ROM handshake. No device needed."""
import unittest
from rom_check import identify


class Protocol(unittest.TestCase):
    def exchange(self, reply):
        data = iter(bytes.fromhex(reply))
        self.sent = []
        return identify(self.sent.append, lambda n: bytes([x]) if n and (x := next(data, None)) is not None else b'')
    def test_pid(self):
        self.assertEqual(self.exchange('79 79 01 04 53 79'), 0x453)
        self.assertEqual(self.sent, [b'\x7f', b'\x02\xfd'])
    def test_unknown(self):
        self.assertEqual(self.exchange('79 79 01 04 52 79'), 0x452)
    def test_no_answer(self):
        with self.assertRaises(ValueError):
            self.exchange('')
        self.assertEqual(self.sent, [b'\x7f'])
    def test_bad_responses(self):
        for reply in ('1f','79 1f','79 79 00','79 79 01 04 53','79 79 01 04 53 1f'):
            with self.assertRaises(ValueError):
                self.exchange(reply)
            self.assertTrue(len(self.sent) <= 2)


if __name__=='__main__':
    unittest.main()
