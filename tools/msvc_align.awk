# Gives the decomp's globals the alignment MSVC gave them. Reads GCC's assembly, writes it back.
#
# The decomp's code relies on the PC program's memory layout: it writes a whole int through the address of a short, or
# reads the two bytes after one, because every MSVC global has at least a four-byte slot. GCC for ARM packs neighbouring
# shorts and chars, so the same code reached the next variable. In the PC program every global of up to 4 bytes is
# 4-aligned and every larger one 8-aligned (tools/bounds_check.py compares the distances with the "// GLOBAL:"
# addresses). GCC has no option for it, and an attribute would be needed on some 1,200 declarations.
$1 == ".type" && $3 == "%object" { name = $2; sub(/,$/, "", name); object[name] = 1 }
$1 == ".size" { name = $2; sub(/,$/, "", name); size[name] = $3 }
/^[A-Za-z_][A-Za-z0-9_.$]*:/ {
    name = $1
    sub(/:.*/, "", name)
    if (name in object) print "\t.balign " (size[name] > 4 ? 8 : 4)
}
{ print }
