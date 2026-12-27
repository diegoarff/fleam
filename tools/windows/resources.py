"""Writes the icon and the manifest of the Windows programs as a resource file, and with them the file DATA if there is one: python3 resources.py OUT.res [DATA]

The icon has the same shape as `logo` in window/src/look.blood: a rounded square with a bite out of its corner."""
import struct, sys, zlib

RED = (0xD9, 0x2F, 0x36)
SIZES = (16, 20, 24, 32, 40, 48, 64, 256)


def inside(x, y):
    """Whether a point of the square from 0 to 1 is part of the shape."""
    corner = 0.2
    dx = max(corner - x, x - (1 - corner), 0)
    dy = max(corner - y, y - (1 - corner), 0)
    return dx * dx + dy * dy <= corner * corner and (x - 1) ** 2 + y * y > 0.56**2


def rows(n):
    """The rows of an n by n picture, from the top, as blue, green, red and opacity."""
    fine = 4
    margin = 0 if n < 32 else n / 16
    side = n - 2 * margin
    for y in range(n):
        row = bytearray()
        for x in range(n):
            hits = 0
            for i in range(fine * fine):
                u = (x + (i % fine + 0.5) / fine - margin) / side
                v = (y + (i // fine + 0.5) / fine - margin) / side
                hits += 0 <= u <= 1 and 0 <= v <= 1 and inside(u, v)
            row += bytes((RED[2], RED[1], RED[0], hits * 255 // (fine * fine)))
        yield bytes(row)


def bitmap(n):
    head = struct.pack("<IiiHHIIiiII", 40, n, 2 * n, 1, 32, 0, 0, 0, 0, 0, 0)
    mask = bytes((n + 31) // 32 * 4 * n)
    return head + b"".join(reversed(list(rows(n)))) + mask


def png(n):
    def chunk(name, data):
        return struct.pack(">I", len(data)) + name + data + struct.pack(">I", zlib.crc32(name + data))

    lines = b""
    for row in rows(n):
        lines += b"\0" + b"".join(bytes((row[i + 2], row[i + 1], row[i], row[i + 3])) for i in range(0, len(row), 4))
    return b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", n, n, 8, 6, 0, 0, 0)) + chunk(b"IDAT", zlib.compress(lines, 9)) + chunk(b"IEND", b"")


def resource(kind, name, data):
    head = struct.pack("<IIHHHHIHHII", len(data), 32, 0xFFFF, kind, 0xFFFF, name, 0, 0x1010 if kind else 0, 0x409 if kind else 0, 0, 0)
    return head + data + bytes(-len(data) % 4)


# Windows 10 and 11, paths of any length, sharp letters on every display, and the rights of whoever starts it.
MANIFEST_XML = b"""<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">
  <trustInfo xmlns="urn:schemas-microsoft-com:asm.v3"><security><requestedPrivileges>
    <requestedExecutionLevel level="asInvoker" uiAccess="false"/>
  </requestedPrivileges></security></trustInfo>
  <compatibility xmlns="urn:schemas-microsoft-com:compatibility.v1"><application>
    <supportedOS Id="{8e0f7a12-bfb3-4fe8-b9a5-48fd50a15a9a}"/>
  </application></compatibility>
  <application xmlns="urn:schemas-microsoft-com:asm.v3"><windowsSettings>
    <dpiAwareness xmlns="http://schemas.microsoft.com/SMI/2016/WindowsSettings">PerMonitorV2</dpiAwareness>
    <longPathAware xmlns="http://schemas.microsoft.com/SMI/2016/WindowsSettings">true</longPathAware>
  </windowsSettings></application>
</assembly>
"""

ICON, DATA, GROUP, MANIFEST = 3, 10, 14, 24
out = resource(0, 0, b"")
group = struct.pack("<HHH", 0, 1, len(SIZES))
for i, n in enumerate(SIZES, 1):
    picture = png(n) if n == 256 else bitmap(n)
    out += resource(ICON, i, picture)
    group += struct.pack("<BBBBHHIH", n % 256, n % 256, 0, 0, 1, 32, len(picture), i)
out += resource(GROUP, 1, group)
out += resource(MANIFEST, 1, MANIFEST_XML)
if len(sys.argv) > 2:
    with open(sys.argv[2], "rb") as f:
        out += resource(DATA, 1, f.read())
with open(sys.argv[1], "wb") as f:
    f.write(out)
