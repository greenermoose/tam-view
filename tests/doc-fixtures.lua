#!/usr/bin/env lua5.5
-- Generate compact PDF and Word (.docx / .doc) test fixtures in pure Lua 5.5
-- with no external libraries (uncompressed PDF streams and stored ZIP entries).

local dir = assert(arg[1], "usage: doc-fixtures.lua <output-dir>")

local function write_file(path, data)
    local f = assert(io.open(path, "wb"))
    assert(f:write(data))
    assert(f:close())
end

-- ---- Minimal ISO 32000-1 PDF writer (classic xref, uncompressed streams) --

local function build_pdf(content_stream, resources, extra_objects, binary)
    local parts = { binary and "%PDF-1.7\n%\226\227\207\211\n" or "%PDF-1.7\n" }
    local offsets = {}
    local pos = #parts[1]

    local function add_obj(id, body)
        offsets[id] = pos
        local chunk = ("%d 0 obj\n%s\nendobj\n"):format(id, body)
        parts[#parts + 1] = chunk
        pos = pos + #chunk
    end

    add_obj(1, "<< /Type /Catalog /Pages 2 0 R >>")
    add_obj(2, "<< /Type /Pages /Kids [3 0 R] /Count 1 >>")
    add_obj(3, ("<< /Type /Page /Parent 2 0 R /MediaBox [0 0 300 300] "
        .. "/Resources << %s >> /Contents 4 0 R >>"):format(resources))
    add_obj(4, ("<< /Length %d >>\nstream\n%s\nendstream"):format(
        #content_stream, content_stream))

    local next_id = 5
    for _, body in ipairs(extra_objects or {}) do
        add_obj(next_id, body)
        next_id = next_id + 1
    end

    local xref_pos = pos
    local count = next_id
    local xref = { ("xref\n0 %d\n0000000000 65535 f \n"):format(count) }
    for id = 1, count - 1 do
        xref[#xref + 1] = ("%010d 00000 n \n"):format(offsets[id])
    end
    xref[#xref + 1] = ("trailer\n<< /Size %d /Root 1 0 R >>\nstartxref\n%d\n%%%%EOF\n")
        :format(count, xref_pos)
    parts[#parts + 1] = table.concat(xref)
    return table.concat(parts)
end

-- 1. Valid PDF with two lines of text
write_file(dir .. "/sample.pdf", build_pdf(
    "BT /F1 12 Tf 1 0 0 1 20 200 Tm (Hello from PDF) Tj "
    .. "1 0 0 1 20 160 Tm (Second PDF line) Tj ET",
    "/Font << /F1 5 0 R >>",
    { "<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>" }
))

-- 2. Valid image-only PDF (no text operators)
local gray_pixels = string.char(255, 0, 32, 128)
write_file(dir .. "/image-only.pdf", build_pdf(
    "q 144 0 0 144 20 20 cm /I1 Do Q",
    "/XObject << /I1 5 0 R >>",
    {
        ("<< /Type /XObject /Subtype /Image /ColorSpace /DeviceGray "
            .. "/BitsPerComponent 8 /Width 2 /Height 2 /Length %d >>\n"
            .. "stream\n%s\nendstream"):format(#gray_pixels, gray_pixels)
    },
    true
))

-- 3. Damaged PDF (header only, truncated/corrupt body, no xref)
write_file(dir .. "/damaged.pdf", "%PDF-1.7\n1 0 obj\n<< /Broken\n")

-- ---- Pure-Lua stored (method 0) ZIP writer for OOXML .docx ----------------

local crc_table = {}
for i = 0, 255 do
    local c = i
    for _ = 1, 8 do
        if (c & 1) ~= 0 then
            c = 0xEDB88320 ~ (c >> 1)
        else
            c = c >> 1
        end
    end
    crc_table[i] = c
end

local function crc32(data)
    local c = 0xFFFFFFFF
    for i = 1, #data do
        c = crc_table[(c ~ data:byte(i)) & 0xFF] ~ (c >> 8)
    end
    return c ~ 0xFFFFFFFF
end

local function build_zip(entries)
    local body = {}
    local central = {}
    local offset = 0

    for _, entry in ipairs(entries) do
        local name = entry.name
        local data = entry.data
        local sum = crc32(data)
        local local_hdr = string.pack("<I4I2I2I2I2I2I4I4I4I2I2",
            0x04034b50, 20, 0, 0, 0, 0, sum, #data, #data, #name, 0)
        body[#body + 1] = local_hdr
        body[#body + 1] = name
        body[#body + 1] = data

        central[#central + 1] = string.pack("<I4I2I2I2I2I2I2I4I4I4I2I2I2I2I2I4I4",
            0x02014b50, 20, 20, 0, 0, 0, 0, sum, #data, #data,
            #name, 0, 0, 0, 0, 0, offset)
        central[#central + 1] = name
        offset = offset + #local_hdr + #name + #data
    end

    local cd = table.concat(central)
    local eocd = string.pack("<I4I2I2I2I2I4I4I2",
        0x06054b50, 0, 0, #entries, #entries, #cd, offset, 0)
    return table.concat(body) .. cd .. eocd
end

local content_types = [[<?xml version="1.0" encoding="UTF-8"?>
<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types">
  <Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/>
  <Default Extension="xml" ContentType="application/xml"/>
  <Override PartName="/word/document.xml" ContentType="application/vnd.openxmlformats-officedocument.wordprocessingml.document.main+xml"/>
</Types>
]]

local pkg_rels = [[<?xml version="1.0" encoding="UTF-8"?>
<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">
  <Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument" Target="word/document.xml"/>
</Relationships>
]]

local sample_doc_xml = [[<?xml version="1.0" encoding="UTF-8"?>
<w:document xmlns:w="http://schemas.openxmlformats.org/wordprocessingml/2006/main">
  <w:body>
    <w:p>
      <w:pPr><w:pStyle w:val="Heading1"/></w:pPr>
      <w:r><w:t>Word Heading</w:t></w:r>
    </w:p>
    <w:p>
      <w:r><w:t xml:space="preserve">Hello from </w:t></w:r>
      <w:r><w:rPr><w:b/></w:rPr><w:t>Word</w:t></w:r>
      <w:r><w:t xml:space="preserve"> document.</w:t></w:r>
    </w:p>
  </w:body>
</w:document>
]]

local empty_doc_xml = [[<?xml version="1.0" encoding="UTF-8"?>
<w:document xmlns:w="http://schemas.openxmlformats.org/wordprocessingml/2006/main">
  <w:body>
    <w:p/>
  </w:body>
</w:document>
]]

-- 4. Valid Word (.docx)
write_file(dir .. "/sample.docx", build_zip({
    { name = "[Content_Types].xml", data = content_types },
    { name = "_rels/.rels", data = pkg_rels },
    { name = "word/document.xml", data = sample_doc_xml },
}))

-- 5. Valid Word (.docx) with no extractable text
write_file(dir .. "/empty.docx", build_zip({
    { name = "[Content_Types].xml", data = content_types },
    { name = "_rels/.rels", data = pkg_rels },
    { name = "word/document.xml", data = empty_doc_xml },
}))

-- 6. Damaged Word (.docx)
write_file(dir .. "/damaged.docx", "not a zip archive at all\n")

-- 7. Legacy binary Word (.doc, OLE2/CFB header)
write_file(dir .. "/legacy.doc",
    string.char(0xd0, 0xcf, 0x11, 0xe0, 0xa1, 0xb1, 0x1a, 0xe1)
    .. string.rep("\0", 64))
