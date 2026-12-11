"""Read the linker GUID and age from a Release x64 DLL and its MSF 7 PDB."""

import struct

PDB_MAGIC = b"Microsoft C/C++ MSF 7.00\r\n\x1aDS\x00\x00\x00"
PE32_PLUS_MAGIC = 0x20B
PE_DEBUG_DIRECTORY = 6
CODEVIEW_DEBUG_TYPE = 2
DEBUG_DIRECTORY_ENTRY = struct.Struct("<12xII4xI")


def dll_pdb_identity(data: bytes) -> tuple[bytes, int]:
    """Read the RSDS record from the PE debug directory."""
    pe_offset, = struct.unpack_from("<I", data, 0x3C)
    if not data.startswith(b"MZ") or data[pe_offset:pe_offset + 4] != b"PE\0\0":
        raise ValueError("expected a PE image")

    section_count, optional_size = struct.unpack_from("<2xH12xH", data, pe_offset + 4)
    optional_offset = pe_offset + 24
    magic, = struct.unpack_from("<H", data, optional_offset)
    if magic != PE32_PLUS_MAGIC:
        raise ValueError("expected a PE32+ image")

    # In PE32+, NumberOfRvaAndSizes is at 108 and the data directories follow.
    directory_offset = 112 + PE_DEBUG_DIRECTORY * 8
    directory_count, = struct.unpack_from("<I", data, optional_offset + 108)
    if directory_count <= PE_DEBUG_DIRECTORY or optional_size < directory_offset + 8:
        raise ValueError("PE image has no debug directory")
    debug_rva, debug_size = struct.unpack_from("<II", data, optional_offset + directory_offset)

    section_table = optional_offset + optional_size
    for section in range(section_count):
        section_offset = section_table + section * 40
        section_rva, raw_size, raw_offset = struct.unpack_from("<12xIII", data, section_offset)
        relative_offset = debug_rva - section_rva
        if 0 <= relative_offset and relative_offset + debug_size <= raw_size:
            debug_offset = raw_offset + relative_offset
            break
    else:
        raise ValueError("PE debug directory is outside the image sections")

    for offset in range(debug_offset, debug_offset + debug_size, DEBUG_DIRECTORY_ENTRY.size):
        kind, record_size, record_offset = DEBUG_DIRECTORY_ENTRY.unpack_from(data, offset)
        if kind == CODEVIEW_DEBUG_TYPE and record_size >= 24 and data.startswith(b"RSDS", record_offset):
            return struct.unpack_from("<16sI", data, record_offset + 4)
    raise ValueError("PE image has no RSDS debug record")


def pdb_identity(data: bytes) -> tuple[bytes, int]:
    """Read the GUID and age from stream 1 of the PDB's MSF container."""
    if not data.startswith(PDB_MAGIC):
        raise ValueError("expected an MSF 7 PDB")
    superblock_fields = struct.Struct("<I4xII4x")
    block_size, block_count, directory_size = superblock_fields.unpack_from(data, len(PDB_MAGIC))
    if block_size not in (512, 1024, 2048, 4096) or block_size * block_count != len(data):
        raise ValueError("invalid PDB block layout")

    directory_blocks = (directory_size + block_size - 1) // block_size
    map_offset = len(PDB_MAGIC) + superblock_fields.size
    map_block_count = (directory_blocks * 4 + block_size - 1) // block_size
    if map_offset + map_block_count * 4 > block_size or directory_blocks > block_count:
        raise ValueError("invalid PDB stream directory map")
    # The MSVC 2010 linker can put the directory's block list on multiple pages.
    map_blocks = struct.unpack_from(f"<{map_block_count}I", data, map_offset)
    block_map = read_blocks(data, block_size, map_blocks)
    blocks = struct.unpack_from(f"<{directory_blocks}I", block_map)
    directory = read_blocks(data, block_size, blocks)[:directory_size]

    stream_count, stream_zero_size, info_size = struct.unpack_from("<III", directory)
    if not 2 <= stream_count <= (len(directory) - 4) // 4 or not 28 <= info_size <= len(data):
        raise ValueError("PDB is missing its info stream")
    stream_zero_blocks = 0 if stream_zero_size == 0xFFFFFFFF else (stream_zero_size + block_size - 1) // block_size
    info_block, = struct.unpack_from("<I", directory, 4 * (1 + stream_count + stream_zero_blocks))
    if info_block >= block_count:
        raise ValueError("invalid PDB info stream block")
    age, guid = struct.unpack_from("<I16s", data, info_block * block_size + 8)
    return guid, age


def read_blocks(data: bytes, block_size: int, blocks: tuple[int, ...]) -> bytes:
    if any(block >= len(data) // block_size for block in blocks):
        raise ValueError("invalid PDB stream directory block")
    return b"".join(data[block * block_size:(block + 1) * block_size] for block in blocks)
