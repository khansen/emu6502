"""Verify the C++Builder project and compile selected routines without Windows."""
from pathlib import Path
import re


def check_form(path, instance, header, source):
    data = path.read_bytes()
    start = data.index(b"TPF0")
    if int.from_bytes(data[start-4:start], "little") != len(data) - start:
        raise ValueError(f"Invalid form length in {path}")
    cls = "T" + instance
    prefix = bytes([len(cls)]) + cls.encode() + bytes([len(instance)]) + instance.encode()
    if not data.startswith(prefix, start + 4):
        raise ValueError(f"Unexpected form class or instance in {path}")
    declarations = header.read_text(encoding="latin-1")
    definitions = source.read_text(encoding="latin-1")
    # Event bindings store a length-prefixed identifier following vaIdent.
    for event in re.finditer(rb"On[A-Z]\w+\x07", data):
        if data[event.start() - 1] != len(event.group()) - 1:
            continue  # Ignore suffixes of enum names such as fsStayOnTop.
        pos = event.end()
        name = data[pos+1:pos+1+data[pos]].decode("ascii")
        if not name or name + "(" not in declarations or f"{cls}::{name}(" not in definitions:
            raise ValueError(f"Missing {name} handler for {path}")


def check_project(project, *directories):
    # The Borland toolchain resolves filenames without regard to case.
    files = {p.name.lower(): p for folder in directories for p in Path(folder).iterdir() if p.is_file()}
    bpr = files[project.lower() + ".bpr"].read_text(encoding="latin-1").replace("\\\n", " ")
    fields = dict(re.findall(r"^(\w+) = (.*)$", bpr, re.M))
    main = files[project.lower() + ".cpp"].read_text(encoding="latin-1")
    resource = fields["RESFILES"].lower()
    if f'useres("{resource}")' not in main.lower() or not files[resource].stat().st_size:
        raise ValueError(f"Missing resource for {project}")
    forms = re.findall(r'USEFORM\("(\w+)\.cpp",\s*(\w+)\)', main, re.I)
    sources = [project.lower()]
    deps = ["$(resfiles)"]
    for stem, instance in forms:
        stem = stem.lower()
        sources.append(stem)
        deps.append(stem + ".dfm")
        check_form(files[stem + ".dfm"], instance, files[stem + ".h"], files[stem + ".cpp"])
    for name in re.findall(r'USEASM\("([^"]+)"\)', main, re.I):
        sources.append(files[name.lower()].stem.lower())
    if not forms or sorted(deps) != sorted(fields["RESDEPEN"].lower().split()):
        raise ValueError(f"Form dependencies disagree with USEFORM in {project}")
    if sorted(s + ".obj" for s in sources) != sorted(fields["OBJFILES"].lower().split()):
        raise ValueError(f"Source files disagree with OBJFILES in {project}")


def extract(filename, *names):
    """Use definitions with a generated separator after the closing brace, as in the original sources."""
    code = Path(filename).read_text(encoding="latin-1")
    parts = []
    for name in names:
        pattern = rf"^[\w *]+{re.escape(name)}\([^)]*\)\s*\{{.*?^\}}(?=\s*//---)"
        match = re.search(pattern, code, re.M | re.S)
        if not match:
            raise ValueError(f"Cannot locate {name} in {filename}")
        line = code.count("\n", 0, match.start()) + 1
        parts.append(f'#line {line} "{filename}"\n{match.group()}\n')
    return "".join(parts)


build = Path("build")
build.mkdir(exist_ok=True)
check_project("emu", ".")
check_project("emu", "variants/cpp")
cpp = Path("emu6502.cpp").read_text(encoding="latin-1")
globals_start = cpp.index("char *PRGpointer;")
methods = cpp[globals_start:cpp.index("// NES palette")]
methods += extract("emu6502.cpp", "LoadImage", "TMainForm::FormCreate", "TMainForm::Timer1Timer")
asm = Path("6502.asm").read_text(encoding="latin-1")
table, timing = asm.split("Opcodes ", 1)[1].split("OpCycles", 1)
targets = re.findall(r"\bdd\s+(\w+)", table)
cycles = re.findall(r"\d+", timing.split("\n\n", 1)[0])
labels = set(re.findall(r"^(\w+):", asm, re.M))
if len(targets) != 256 or len(cycles) != 256 or set(targets) - labels:
    raise ValueError("Incomplete 6502 opcode or timing table")
for opcode, label in {0: "BRK", 0x60: "RTS", 0xA9: "LDA_IMMEDIATE"}.items():
    if targets[opcode] != label:
        raise ValueError(f"Unexpected handler for {opcode:#04x}")
# An unsupported opcode must unwind the same stack as a normal scanline.
def instructions(block):
    return [" ".join(line.split(";", 1)[0].lower().split()) for line in block.splitlines()
            if line.split(";", 1)[0].strip()]


handler = instructions(asm.split("\nunused:", 1)[1].split("\nRTI:", 1)[0])
epilogue = instructions(asm.split("MACRO   CheckCounter", 1)[1].split("ENDM", 1)[0])
if handler != ["xor ebp,ebp", "checkcounter"] or epilogue[-5:] != [
        "pop ebx", "pop edi", "pop esi", "pop ebp", "ret"]:
    raise ValueError("Unsupported opcode does not use the normal scanline cleanup")
(build / "methods.inc").write_text(methods, encoding="utf-8")
