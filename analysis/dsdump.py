# Helpers to read the initialized data segment (DGROUP, DS=0x1db6) of the unpacked HETZER.EXE.
import struct, sys, os
EXE = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'hetzer.000.exe')
_raw = open(EXE, 'rb').read()
DS = _raw[0x400 + 0xdb60:] + bytes(0x8000)   # BSS beyond file end reads as zero

def u8(o): return DS[o]
def s8(o): return struct.unpack_from('<b', DS, o)[0]
def u16(o): return struct.unpack_from('<H', DS, o)[0]
def s16(o): return struct.unpack_from('<h', DS, o)[0]
def s16s(o, n): return list(struct.unpack_from('<%dh' % n, DS, o))

def model(o):
    """Model header: u8 nverts, u8 nedges, u16 verts(ptr to nverts*(x,y,z) int16), u16 edges(ptr to nedges*(a,b) u8)."""
    nv, ne, pv, pe = struct.unpack_from('<BBHH', DS, o)
    verts = [tuple(s16s(pv + i * 6, 3)) for i in range(nv)]
    edges = [(DS[pe + i * 2], DS[pe + i * 2 + 1]) for i in range(ne)]
    return verts, edges, pv, pe
