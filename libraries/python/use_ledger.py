"""Python calling the hkl library `ledger` through ctypes, as it calls any library of C.

    python use_ledger.py <path of ledger.dll or libledger.so>

ctypes does not read headers: the types of ledger.h are written again below.
"""

import ctypes
import sys

FOOD, RENT, TRAVEL = 1, 2, 3
STATUS = {0: "ok", 1: "no such entry", 2: "not a category", 3: "not an amount"}


class Entry(ctypes.Structure):
    _fields_ = [("cents", ctypes.c_int64), ("category", ctypes.c_int32)]


Visit = ctypes.CFUNCTYPE(None, ctypes.POINTER(Entry), ctypes.c_void_p)

ledger_lib = ctypes.CDLL(sys.argv[1])
ledger_lib.ledger_new.restype = ctypes.c_void_p
ledger_lib.ledger_free.argtypes = [ctypes.c_void_p]
ledger_lib.ledger_add.argtypes = [ctypes.c_void_p, ctypes.POINTER(Entry)]
ledger_lib.ledger_add_text.argtypes = [ctypes.c_void_p, ctypes.c_char_p, ctypes.c_uint64]
ledger_lib.ledger_total.argtypes = [ctypes.c_void_p, ctypes.c_int32]
ledger_lib.ledger_total.restype = ctypes.c_int64
ledger_lib.ledger_average.argtypes = [ctypes.c_void_p]
ledger_lib.ledger_average.restype = ctypes.c_double
ledger_lib.ledger_summary.argtypes = [ctypes.c_void_p, ctypes.c_char_p, ctypes.c_uint64]
ledger_lib.ledger_summary.restype = ctypes.c_uint64
ledger_lib.ledger_each.argtypes = [ctypes.c_void_p, Visit, ctypes.c_void_p]

ledger = ledger_lib.ledger_new()
ledger_lib.ledger_add(ledger, ctypes.byref(Entry(4200, TRAVEL)))
for line in [b"food 3.20", b"food 4.80", b"snacks 2"]:
    status = ledger_lib.ledger_add_text(ledger, line, len(line))
    print(f"{line.decode()}: {STATUS[status]}")

print(f"food: {ledger_lib.ledger_total(ledger, FOOD)} cents, average {ledger_lib.ledger_average(ledger):.2f}")

buffer = ctypes.create_string_buffer(64)
ledger_lib.ledger_summary(ledger, buffer, len(buffer))
print(f"summary: {buffer.value.decode()}")


@Visit
def show(entry, context):
    print(f"  category {entry.contents.category}: {entry.contents.cents} cents")


ledger_lib.ledger_each(ledger, show, None)
ledger_lib.ledger_free(ledger)
