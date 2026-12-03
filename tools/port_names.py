#!/usr/bin/env python3 -I
"""Diaulos-only names for decomp symbols (tools/port_names.txt: `<decomp name> <Diaulos name>` per line).

The generators that read the decomp's link map (tools/lift/read_map.py, tools/gen_func_table.py,
tools/gen_fragment_entries.py) pass its lines through rename_lines(), so a function or data symbol renamed only in
Diaulos keeps its N64 address in the lifter's and the function table's entries. When the decomp itself adopts a name,
drop its line here."""
import pathlib, re

_path = pathlib.Path(__file__).resolve().parent / "port_names.txt"


def load():
    names = {}
    if _path.exists():
        for line in _path.read_text().splitlines():
            line = line.split("#", 1)[0].split()
            if len(line) == 2:
                names[line[0]] = line[1]
    return names


def rename_lines(lines):
    names = load()
    if not names:
        return lines
    pat = re.compile(r"\b(" + "|".join(map(re.escape, sorted(names, key=len, reverse=True))) + r")\b")
    return [pat.sub(lambda m: names[m.group(1)], l) for l in lines]
